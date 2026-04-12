/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#include "computer.h"

#include "devices/externalsystem.h"
#include "mpccommand.h"

#include "objectid.h"

using ObjType = ObjectID::Type;

Computer::Computer()
    : m_CPU(new MicroprocessorUnit)
    , m_MPC(new MicroprogramController)
    , m_LM(new LogicalMuxer)
    , m_BT(new BusTransceiver)
    , m_ES(new ExternalSystem)
    , m_Input(new PinGroup("МВх", 16))
    , m_Output(new PinGroup("МВ", 16))
    , m_External(new PinGroup("ВнМ", 16))
    , m_Address(new PinGroup("МА", 10))
    , m_Control(new PinGroup("МВ2", 8))
    , m_ExternalCtl(new PinGroup("ВнМ2", 8))
    , m_ROM(new ReadOnlyMemory)
    , m_Decoder(new FullMicrocodeWordDecoder)
{
    std::shared_ptr<BooleanCommandDecoder> signal_outack(
        new BooleanCommandDecoder(ObjectID::Create(0, ObjType::CommandFieldDecoder, 4), "РВ"));

    m_Decoder->addFields(m_ES->microcodeDecoders());
    m_Decoder->addFields(m_BT->microcodeDecoders());
    m_Decoder->addFields(m_CPU->microcodeDecoders());
    m_Decoder->addFields(m_LM->microcodeDecoders());
    m_Decoder->addFields(m_MPC->microcodeDecoders());
}

void Computer::setAddress(int newAddress)
{
    m_Address->setValue(newAddress);
}

Computer::ExecutionResult Computer::executeBT(unsigned opcode, bool outputEnable)
{
    std::shared_ptr<PinGroup> M1, M2, M3, MI, M2X, M3X;
    std::shared_ptr<SinglePin> OE;
    M1 = m_BT->M1();
    M2 = m_BT->M2();
    M3 = m_BT->M3();
    M2X = m_BT->M2X();
    M3X = m_BT->M3X();
    MI = m_BT->MI();
    OE = m_BT->outputEnable();

    M1->setValue(m_Input->value());
    M2->setValue(m_Output->value());
    M3->setValue(m_External->value());
    M2X->setValue(m_Control->value());
    M3X->setValue(m_ExternalCtl->value());
    MI->setValue(opcode);
    OE->setValue(outputEnable);
    if (!m_BT->execute()) {
        return ExecutionResult::InvalidInstruction;
    }
    m_Input->setValue(M1->value());
    m_Output->setValue(M2->value());
    m_External->setValue(M3->value());
    m_Control->setValue(M2X->value());
    m_ExternalCtl->setValue(M3X->value());

    return ExecutionResult::Success;
}

bool Computer::takeDataFromMPC(unsigned int opcode)
{
    int R = opcode & MPCCommand::R_FIELD_MASK;
    if (R == 2 || R == 3) {
        m_MPC->M0()->setValue(true);
        m_MPC->M1()->setValue(true);

        opcode &= MPCCommand::R_FIELD_MASK;
        opcode |= (address() & MPCCommand::A_FIELD_MASK) << MPCCommand::A_FIELD_SHIFT;
        opcode |= 1 << MPCCommand::F_FIELD_SHIFT;

        m_MPC->MI()->setValue(opcode);
        m_MPC->execute();
        m_Input->setValue(m_MPC->dataBus()->value());

        return true;
    }

    return false;
}

Computer::ExecutionResult Computer::executeCPU(unsigned opcode, bool carry)
{
    m_CPU->input()->setValue(m_Input->value());
    m_CPU->MI()->setValue(opcode);
    m_CPU->carryInput()->setValue(carry);

    if (!m_CPU->execute()) {
        return ExecutionResult::InvalidInstruction;
    }

    m_Output->setValue(m_CPU->output()->value());
    return ExecutionResult::Success;
}

Computer::ExecutionResult Computer::executeLM(unsigned int opcode)
{
    std::vector<std::shared_ptr<SinglePin>> outputFlags;
    std::vector<std::shared_ptr<SinglePin>> inputs;

    outputFlags = m_CPU->outputs();
    inputs = m_LM->inputs();

    for (int i = 0; i < 12; i++) {
        inputs[i]->setValue(outputFlags[i]->value());
    }

    inputs[12]->setValue(m_ES->dataStrobe()->value());
    inputs[13]->setValue(m_ES->dataTransmissionAcknowledgement()->value());

    m_LM->MI()->setValue(opcode);
    if (!m_LM->execute()) {
        return ExecutionResult::InvalidInstruction;
    }

    return ExecutionResult::Success;
}

Computer::ExecutionResult Computer::executeMPC(unsigned int opcode)
{
    m_MPC->M0()->setValue(m_LM->M0()->value());
    m_MPC->M1()->setValue(m_LM->M1()->value());
    m_MPC->dataBus()->setValue(m_Input->value());
    m_MPC->MI()->setValue(opcode);

    if (!m_MPC->execute()) {
        return ExecutionResult::InvalidInstruction;
    }
    m_Address->setValue(m_MPC->addressBus()->value());

    return ExecutionResult::Success;
}

Computer::ExecutionResult Computer::executeES()
{
    BaseValue value = m_ExternalCtl->value();
    std::shared_ptr<SinglePin> RD, TX, DRA;

    RD = m_ES->ready();
    TX = m_ES->dataTransmission();
    DRA = m_ES->dataReceivingAcknowledgement();

    RD->setValue((value & 1) != 0);
    TX->setValue((value & 2) != 0);
    DRA->setValue((value & 4) != 0);

    if (TX->value())
        m_ES->setData();

    m_ES->execute();
    m_BT->dataStrobe()->setValue(m_ES->dataStrobe()->value());
    m_BT->dataTransmissionAcknowledgement()->setValue(m_ES->dataTransmissionAcknowledgement()->value());
    if (m_ES->givesData() && !m_ES->hasInput())
        return ExecutionResult::RequireInput;

    return ExecutionResult::Success;
}

Computer::ExecutionResult Computer::executeSingleInstruction(const std::optional<BaseValue> &inputValue)
{
    // Выполнять команды будем в отдельном потоке, как в X584-CP. Так
    // более удобно, не нужно думать о том, как обрабатывать события,
    // если программа вдруг зациклилась.

    // Получение адреса из БМУ. Пользователь, когда изменяет состояние
    // РАМК1 или РАМК2, хочет, чтобы изменился текущий адрес.
    int IP = m_MPC->currentRMA()->value();
    m_Address->setValue(IP);

    // Считывание микрокоманды
    CodeWord codeWord = m_ROM->microcodeWord(IP);

    std::map<ObjectID::ObjectID, CodeWord> values = m_Decoder->decodeValues(codeWord);
    ObjectID::ObjectID bt_cmd_id = m_BT->command()->objectId();
    ObjectID::ObjectID mpc_cmd_id = m_MPC->command()->objectId();
    ObjectID::ObjectID cpu_cmd_id = m_CPU->command()->objectId();
    ObjectID::ObjectID cpu_ci_id = m_CPU->carryInputDecoder()->objectId();
    ObjectID::ObjectID lm_cmd_id = m_LM->command()->objectId();

    m_Input->reset();
    m_Output->reset();
    m_Control->reset();
    if (inputValue) {
        m_External->setValue(*inputValue);
    }
    else {
        m_External->reset();
    }
    m_ExternalCtl->reset();

    // 0. Берём сигналы ГТ, ПД, ППД и загружаем их во внешнюю систему
    BaseValue signals = 0;
    signals |= (values[ObjectID::Device_External_Ready_Decoder]) ? 1 : 0;
    signals |= (values[ObjectID::Device_External_TX_Decoder])    ? 2 : 0;
    signals |= (values[ObjectID::Device_External_DRA_Decoder])   ? 4 : 0;
    m_Control->setValue(signals);

    // 1. Исполняем команду для БМПП (мы так будем постоянно делать)
    // Если команда предполагает ввод из М3, то:
    //   1) посылаем сигнал о запросе ввода
    //   2) ждём, пока не придёт ответ, для этого используем мьютекс
    // Если потом нужно будет исполнять команды, которые предполагают
    // ввод из М3, ничего не блокируем, значение уже введено и хранится
    // в отдельной переменной

    auto bt_result = executeBT(values[bt_cmd_id], values[ObjectID::Device_BT_OE_Decoder]);
    if (bt_result != ExecutionResult::Success) {
        return bt_result;
    }

    // Выполняем команды внешней системы
    auto es_result = executeES();
    if (es_result != ExecutionResult::Success) {
        if ((es_result == ExecutionResult::RequireInput && !inputValue) || es_result != ExecutionResult::RequireInput)
            return es_result;
        else if (es_result == ExecutionResult::RequireInput && inputValue)
            m_ES->setData();
    }

    // Если команда для БМУ предполагает выдачу РКМ на шину данных,
    // то формируем команду ШД7-0 := РКМ, ПА [ША] или ШД15-8 := РКМ, ПА [ША]
    // После выполнения этой команды выполяем команду для БМПП
    if (takeDataFromMPC(values[mpc_cmd_id])) {
        executeBT(values[bt_cmd_id], values[ObjectID::Device_BT_OE_Decoder]);
    }

    // 2. Исполняем команду для БМП (входы 1 и 2). Потом - БМПП
    auto cpu_result = executeCPU(values[cpu_cmd_id], values[cpu_ci_id]);
    if (cpu_result != ExecutionResult::Success) {
        return cpu_result;
    }
    executeBT(values[bt_cmd_id], values[ObjectID::Device_BT_OE_Decoder]);

    // 3. Исполняем команду для МЛУ. БМП отдал значения своих выходов
    auto lm_result = executeLM(values[lm_cmd_id]);
    if (lm_result != ExecutionResult::Success) {
        return lm_result;
    }

    // 4. Исполняем команду для БМУ. Потом - БМПП
    auto mpc_result = executeMPC(values[mpc_cmd_id]);
    if (mpc_result != ExecutionResult::Success) {
        return mpc_result;
    }
    executeBT(values[bt_cmd_id], values[ObjectID::Device_BT_OE_Decoder]);

    if (m_ROM->breakpoint(address()))
        return ExecutionResult::Breakpoint;
    return ExecutionResult::Success;
}

void Computer::resetComputer()
{
    m_CPU->reset();
    m_BT->reset();
    m_MPC->reset();
    m_LM->reset();
    m_ES->reset();
    m_Input->reset();
    m_Output->reset();
    m_Address->reset();
    m_External->reset();
    m_Control->reset();
    m_ExternalCtl->reset();
}
