#ifndef COMPUTERRUNNER_H
#define COMPUTERRUNNER_H

#include "computer.h"

#include <condition_variable>
#include <thread>

class ComputerRunner {
protected:
    Computer *m_computer;
    std::mutex m_inputMutex;
    std::condition_variable m_waitInput;
    std::thread m_runner;
    std::atomic_bool m_isRunning;

    virtual void onInvalidInstruction(int address) = 0;
    virtual void onExecutionTerminated() = 0;
    virtual void onInputRequired() = 0;
    virtual void onStateChanged() = 0;
public:
    ComputerRunner(Computer *computer)
    : m_computer(computer)
    {
    }

    void setAddress(int newAddress)
    {
        m_computer->setAddress(newAddress);
        onStateChanged();
    }

    void setInput(int inputValue)
    {
        m_computer->setInput(inputValue);
        m_waitInput.notify_all();
    }

    void cancelInput()
    {
        m_computer->cancelInput();
        m_waitInput.notify_all();
    }

    void singleStep();
    void executeUntil(int address);
    void resetComputer();
    void terminateExecution();
    
    virtual ~ComputerRunner() = default;
};

#endif
