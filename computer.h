#ifndef COMPUTER_H
#define COMPUTER_H

#include <QObject>
#include <QMutex>
#include <QWaitCondition>

#include "cpu.h"
#include "mpc.h"
#include "lm.h"
#include "bt.h"

#include "namedvalue.h"
#include "singlepin.h"

#include "readonlymemory.h"
#include "fullmicrocodeworddecoder.h"

class Computer : public QObject
{
    Q_OBJECT

    QMutex m_inputMutex;
    QWaitCondition m_waitInput;
    bool m_hasInput;
    std::uint64_t m_inputValue;

    bool m_terminated;

    std::shared_ptr<MicroprocessorUnit> m_CPU;
    std::shared_ptr<MicroprogramController> m_MPC;
    std::shared_ptr<LogicalMuxer> m_LM;
    std::shared_ptr<BusTransceiver> m_BT;

    std::shared_ptr<PinGroup> m_Input, m_Output, m_External, m_Address;
    ReadOnlyMemory *m_ROM;
    FullMicrocodeWordDecoder *m_Decoder;

    bool executeBT(unsigned opcode, bool takeInput=true);
    bool takeDataFromMPC(unsigned opcode);
    bool executeMPC(unsigned opcode);
    bool executeCPU(unsigned opcode, bool carry);
    bool executeLM(unsigned opcode);
public:
    enum class ExecutionState {
        Success,
        Break,
        InvalidInstruction
    };
private:
    ExecutionState m_state;
public:
    explicit Computer(QObject *parent = nullptr);

    ExecutionState state() const {
        return m_state;
    }

    std::weak_ptr<MicroprocessorUnit> processor() const {
        return m_CPU;
    }

    std::weak_ptr<MicroprogramController> microprogramController() const {
        return m_MPC;
    }

    std::weak_ptr<LogicalMuxer> logicalMuxer() const {
        return m_LM;
    }

    std::weak_ptr<BusTransceiver> busTransceiver() const {
        return m_BT;
    }

    std::weak_ptr<PinGroup> inputBus() const {
        return m_Input;
    }

    std::weak_ptr<PinGroup> outputBus() const {
        return m_Output;
    }

    std::weak_ptr<PinGroup> addressBus() const {
        return m_Address;
    }

    std::vector<std::shared_ptr<NamedValue>> computerState() const {
        return {m_Input, m_Output, m_Address};
    }

    ReadOnlyMemory *rom() const {
        return m_ROM;
    }

    FullMicrocodeWordDecoder *commandDecoder() const {
        return m_Decoder;
    }

    int address() const {
        return m_Address->value();
    }
signals:
    void invalidInstruction(int address);
    void instructionExecuted();
    void executionTerminated();
    void addressChanged(int oldAddress, int newAddress);
    void inputRequired();
    void romUpdated();
    void computerReset();
public slots:
    void setAddress(int newAddress);
    void setInput(int inputValue);
    void cancelInput();
    bool executeSingleInstruction();
    bool executeUntil(int address);
    void resetComputer();
    void cleanInstruction(int address);
    void cleanCode();
    void terminateExecution();
};

#endif // COMPUTER_H
