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

#include "mpccommand.h"
#include "btcommand.h"

#include "objectid.h"

#include "data/qtiodevice.h"

using ObjType = ObjectID::Type;

#include <QCborValue>
#include <QCborMap>
#include <QCborArray>
#include <QCborStreamReader>
#include <QCborStreamWriter>
#include <QFile>

#include <stdexcept>

Computer::Computer(QObject *parent)
    : QObject{parent}
    , m_CPU(new MicroprocessorUnit)
    , m_MPC(new MicroprogramController)
    , m_LM(new LogicalMuxer)
    , m_BT(new BusTransceiver)
    , m_Input(new PinGroup("МВх", 16))
    , m_Output(new PinGroup("МВ", 16))
    , m_External(new PinGroup("ВнМ", 16))
    , m_Address(new PinGroup("МА", 10))
    , m_ROM(new ReadOnlyMemory)
    , m_Decoder(new FullMicrocodeWordDecoder)
    , m_DataAdapter(new K584DataAdapter(m_ROM.get(), m_Decoder.get()))
{
    std::shared_ptr<BooleanCommandDecoder> signal_ready(
        new BooleanCommandDecoder(ObjectID::Create(0, ObjType::CommandFieldDecoder, 1), "ГТ"));
    std::shared_ptr<BooleanCommandDecoder> signal_dtx(
        new BooleanCommandDecoder(ObjectID::Create(0, ObjType::CommandFieldDecoder, 2), "ПД"));
    std::shared_ptr<BooleanCommandDecoder> signal_dra(
        new BooleanCommandDecoder(ObjectID::Create(0, ObjType::CommandFieldDecoder, 3), "ППД"));
    std::shared_ptr<BooleanCommandDecoder> signal_outack(
        new BooleanCommandDecoder(ObjectID::Create(0, ObjType::CommandFieldDecoder, 4), "РВ"));

    m_Decoder->addField(signal_ready);
    m_Decoder->addField(signal_dtx);
    m_Decoder->addField(signal_dra);
    m_Decoder->addField(signal_outack);

    m_Decoder->addFields(m_BT->microcodeDecoders());
    m_Decoder->addFields(m_CPU->microcodeDecoders());
    m_Decoder->addFields(m_LM->microcodeDecoders());
    m_Decoder->addFields(m_MPC->microcodeDecoders());
    cleanCode();
}

void Computer::setAddress(int newAddress)
{
    m_Address->setValue(newAddress);
    emit stateChanged();
}

void Computer::setInput(int inputValue)
{
    m_inputValue = inputValue;
    m_hasInput = true;
    m_waitInput.notify_all();
}

void Computer::cancelInput()
{
    m_waitInput.notify_all();
}

Computer::ExecutionResult Computer::executeBT(unsigned opcode, bool takeInput)
{
    std::shared_ptr<PinGroup> M1, M2, M3, MI;
    M1 = m_BT->M1();
    M2 = m_BT->M2();
    M3 = m_BT->M3();
    MI = m_BT->MI();

    if (takeInput && BTCommand::requiresInput(opcode)) {
        emit inputRequired();
        m_inputMutex.lock();
        m_waitInput.wait(&m_inputMutex);
        if (!m_hasInput) {
            m_inputMutex.unlock();
            return ExecutionResult::RequireInput;
        }
        m_inputMutex.unlock();
    }
    if (m_hasInput) {
        m_External->setValue(m_inputValue);
    }
    M1->setValue(m_Input->value());
    M2->setValue(m_Output->value());
    M3->setValue(m_External->value());
    MI->setValue(opcode);
    if (!m_BT->execute()) {
        emit invalidInstruction(address());
        return ExecutionResult::InvalidInstruction;
    }
    m_Input->setValue(M1->value());
    m_Output->setValue(M2->value());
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
        emit invalidInstruction(address());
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

    inputs[12]->setValue(m_BT->dataTransmissionMaintenance()->value());
    inputs[13]->setValue(m_BT->dataReceivingAcknowledgement()->value());

    m_LM->MI()->setValue(opcode);
    if (!m_LM->execute()) {
        emit invalidInstruction(address());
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
        emit invalidInstruction(address());
        return ExecutionResult::InvalidInstruction;
    }
    m_Address->setValue(m_MPC->addressBus()->value());

    return ExecutionResult::Success;
}

Computer::ExecutionResult Computer::executeSingleInstruction()
{
    // Выполнять команды будем в отдельном потоке, как в X584-CP. Так
    // более удобно, не нужно думать о том, как обрабатывать события,
    // если программа вдруг зациклилась.
    m_hasInput = false;
    m_inputValue = 0;

    // Получение адреса из БМУ. Пользователь, когда изменяет состояние
    // РАМК1 или РАМК2, хочет, чтобы изменился текущий адрес.
    int IP = m_MPC->currentRMA()->value();
    m_Address->setValue(IP);

    // Считывание микрокоманды
    CodeWord codeWord = m_ROM->microcodeWord(IP);

    std::map<ObjectID::ObjectID, CodeWord> values = m_Decoder->decodeValues(codeWord);
    // Получаем:
    // 0 - МИ БМПП
    // 1 - МИ БМП
    // 2 - ВхПАЛУ
    // 3 - МИ МЛУ
    // 4 - МИ БМУ
    ObjectID::ObjectID bt_cmd_id = m_BT->command()->objectId();
    ObjectID::ObjectID mpc_cmd_id = m_MPC->command()->objectId();
    ObjectID::ObjectID cpu_cmd_id = m_CPU->command()->objectId();
    ObjectID::ObjectID cpu_ci_id = m_CPU->carryInputDecoder()->objectId();
    ObjectID::ObjectID lm_cmd_id = m_LM->command()->objectId();

    // 1. Исполняем команду для БМПП (мы так будем постоянно делать)
    // Если команда предполагает ввод из М3, то:
    //   1) посылаем сигнал о запросе ввода
    //   2) ждём, пока не придёт ответ, для этого используем мьютекс
    // Если потом нужно будет исполнять команды, которые предполагают
    // ввод из М3, ничего не блокируем, значение уже введено и хранится
    // в отдельной переменной

    auto bt_result = executeBT(values[bt_cmd_id]);
    if (bt_result != ExecutionResult::Success) {
        return bt_result;
    }

    // Если команда для БМУ предполагает выдачу РКМ на шину данных,
    // то формируем команду ШД7-0 := РКМ, ПА [ША] или ШД15-8 := РКМ, ПА [ША]
    // После выполнения этой команды выполяем команду для БМПП
    if (takeDataFromMPC(values[mpc_cmd_id])) {
        executeBT(values[bt_cmd_id], false);
    }

    // 2. Исполняем команду для БМП (входы 1 и 2). Потом - БМПП
    auto cpu_result = executeCPU(values[cpu_cmd_id], values[cpu_ci_id]);
    if (cpu_result != ExecutionResult::Success) {
        return cpu_result;
    }
    executeBT(values[bt_cmd_id], false);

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
    executeBT(values[bt_cmd_id], false);

    // Адрес изменён
    // Если хотя бы одна из команд не исполняется, возвращаем false
    // Иначе возвращаем true
    return ExecutionResult::Success;
}

void Computer::singleStep()
{
    QThreadPool::globalInstance()->start([this] {
        executeSingleInstruction();
        emit executionTerminated();
        emit stateChanged();
    });
}

void Computer::executeUntil(int address)
{
    if (m_watcher.isRunning())
        return;

    QFuture<ExecutionResult> future = QtConcurrent::run([this, address] {
        ExecutionResult result = ExecutionResult::Success;
        do {
            if (m_watcher.isCanceled())
                break;

            result = executeSingleInstruction();
            if (result != ExecutionResult::Success)
                break;

            if (m_ROM->breakpoint(this->address())) {
                break;
            }
        }
        while (this->address() != address);

        emit executionTerminated();
        emit stateChanged();
        return result;
    });
    m_watcher.setFuture(future);
}

void Computer::resetComputer()
{
    m_watcher.cancel();
    m_watcher.waitForFinished();

    m_CPU->reset();
    m_BT->reset();
    m_MPC->reset();
    m_LM->reset();
    m_Input->reset();
    m_Output->reset();
    m_Address->reset();
    m_hasInput = false;
    m_inputValue = 0;

    emit executionTerminated();
    emit stateChanged();
}

void Computer::cleanInstruction(int address)
{
    m_ROM->setMicrocodeWord(address, m_Decoder->defaultValue());
    m_ROM->setComment(address, "");
    m_ROM->setBreakpoint(address, false);
    emit stateChanged();
}

void Computer::cleanCode()
{
    resetComputer();
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_ROM->setMicrocodeWord(i, m_Decoder->defaultValue());
        m_ROM->setComment(i, "");
        m_ROM->setBreakpoint(i, false);
    }
    emit stateChanged();
    emit codeLoaded();
    emit fileLoaded("");
}

void Computer::terminateExecution()
{
    m_watcher.cancel();
    m_watcher.waitForFinished();

    emit executionTerminated();
    emit stateChanged();
}

void Computer::loadFile(QString path)
{
    resetComputer();

    QFile file(path);
    if (!file.exists()) {
        throw std::runtime_error("file is not exists");
    }

    if (!file.open(QIODeviceBase::ReadOnly))
        throw std::runtime_error("failed to open file to read");

    QtIODeviceImpl device(&file);
    m_DataAdapter->loadData(&device);

    emit stateChanged();
    emit codeLoaded();
    emit fileLoaded(path);
}

void Computer::saveIntoFile(QString path)
{
    QSaveFile file(path);
    if (!file.open(QIODeviceBase::WriteOnly))
        throw std::runtime_error("failed to open file to write");

    QtIODeviceImpl device(&file);
    m_DataAdapter->saveData(&device);
    file.commit();

    emit codeLoaded();
    emit fileLoaded(path);
}
