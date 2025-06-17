#include "computer.h"

#include "mpccommand.h"
#include "btcommand.h"

Computer::Computer(QObject *parent)
    : QObject{parent}
    , m_ROM(new ReadOnlyMemory(this))
    , m_Decoder(new FullMicrocodeWordDecoder(this))
    , m_CPU(new MicroprocessorUnit)
    , m_MPC(new MicroprogramController)
    , m_LM(new LogicalMuxer)
    , m_BT(new BusTransceiver)
    , m_Input(new PinGroup("МВх", 16))
    , m_Output(new PinGroup("МВ", 16))
    , m_External(new PinGroup("ВнМ", 16))
    , m_Address(new PinGroup("МА", 10))
{
    m_Decoder->addFields(m_BT->microcodeDecoders());
    m_Decoder->addFields(m_CPU->microcodeDecoders());
    m_Decoder->addFields(m_LM->microcodeDecoders());
    m_Decoder->addFields(m_MPC->microcodeDecoders());
    cleanCode();
}

void Computer::setAddress(int newAddress)
{
    m_Address->setValue(newAddress);
    emit addressChanged(newAddress);
}

void Computer::setInput(int inputValue)
{
    m_External->setValue(inputValue);
    m_hasInput = true;
    m_waitInput.notify_all();
}

void Computer::cancelInput()
{
    m_waitInput.notify_all();
}

bool Computer::executeBT(unsigned opcode, bool takeInput)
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
        m_inputMutex.unlock();
        if (!m_hasInput)
            return false;
    }
    M1->setValue(m_Input->value());
    M2->setValue(m_Output->value());
    M3->setValue(m_External->value());
    MI->setValue(opcode);
    return m_BT->execute();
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

bool Computer::executeCPU(unsigned opcode, bool carry)
{
    m_CPU->input()->setValue(m_Input->value());
    m_CPU->MI()->setValue(opcode);
    m_CPU->carryInput()->setValue(carry);

    if (!m_CPU->execute())
        return false;

    m_Output->setValue(m_CPU->output()->value());
    return true;
}

bool Computer::executeLM(unsigned int opcode)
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
    return m_LM->execute();
}

bool Computer::executeMPC(unsigned int opcode)
{
    m_MPC->M0()->setValue(m_LM->M0()->value());
    m_MPC->M1()->setValue(m_LM->M1()->value());
    m_MPC->dataBus()->setValue(m_Input->value());
    m_MPC->MI()->setValue(opcode);

    if (!m_MPC->execute())
        return false;
    m_Address->setValue(m_MPC->addressBus()->value());

    return true;
}

bool Computer::execute()
{
    // Выполнять команды будем в отдельном потоке, как в X584-CP. Так
    // более удобно, не нужно думать о том, как обрабатывать события,
    // если программа вдруг зациклилась.
    m_hasInput = false;

    // Считывание микрокоманды
    int IP = address();
    quint64 codeWord = m_ROM->microcodeWord(IP);

    std::map<std::uint64_t, std::uint64_t> values = m_Decoder->decodeValues(codeWord);
    // Получаем:
    // 0 - МИ БМПП
    // 1 - МИ БМП
    // 2 - ВхПАЛУ
    // 3 - МИ МЛУ
    // 4 - МИ БМУ
    std::uint64_t bt_cmd_id = m_BT->command()->objectId();
    std::uint64_t mpc_cmd_id = m_MPC->command()->objectId();
    std::uint64_t cpu_cmd_id = m_CPU->command()->objectId();
    std::uint64_t cpu_ci_id = m_CPU->carryInputDecoder()->objectId();
    std::uint64_t lm_cmd_id = m_LM->command()->objectId();

    // 1. Исполняем команду для БМПП (мы так будем постоянно делать)
    // Если команда предполагает ввод из М3, то:
    //   1) посылаем сигнал о запросе ввода
    //   2) ждём, пока не придёт ответ, для этого используем мьютекс
    // Если потом нужно будет исполнять команды, которые предполагают
    // ввод из М3, ничего не блокируем, значение уже введено и хранится
    // в отдельной переменной

    if (!executeBT(values[bt_cmd_id]))
        return false;

    // Если команда для БМУ предполагает выдачу РКМ на шину данных,
    // то формируем команду ШД7-0 := РКМ, ПА [ША] или ШД15-8 := РКМ, ПА [ША]
    // После выполнения этой команды выполяем команду для БМПП
    if (takeDataFromMPC(values[mpc_cmd_id])) {
        executeBT(values[bt_cmd_id], false);
    }

    // 2. Исполняем команду для БМП (входы 1 и 2). Потом - БМПП
    if (!executeCPU(values[cpu_cmd_id], values[cpu_ci_id]))
        return false;
    executeBT(values[bt_cmd_id], false);

    // 3. Исполняем команду для МЛУ. БМП отдал значения своих выходов
    executeLM(values[lm_cmd_id]);

    // 4. Исполняем команду для БМУ. Потом - БМПП
    if (!executeMPC(values[mpc_cmd_id]))
        return false;
    executeBT(values[bt_cmd_id], false);

    // Адрес изменён
    // Если хотя бы одна из команд не исполняется, возвращаем false
    // Иначе возвращаем true
    emit instructionExecuted();
    emit addressChanged(address());
    return true;
}

void Computer::resetComputer()
{
    m_CPU->reset();
    m_BT->reset();
    m_MPC->reset();
    m_LM->reset();
    m_Input->reset();
    m_Output->reset();
    m_Address->reset();
    emit addressChanged(0);
}

void Computer::cleanInstruction(int address)
{
    m_ROM->setMicrocodeWord(address, m_Decoder->defaultValue());
    m_ROM->setComment(address, QString());
    m_ROM->setBreakpoint(address, false);
}

void Computer::cleanCode()
{
    for (int i = 0; i < N_INSTRUCTIONS; i++)
        cleanInstruction(i);
}
