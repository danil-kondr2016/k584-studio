#include "computerrunner.h"

void ComputerRunner::singleStep()
{
    m_computer->cancelInput();
    std::thread(
        [this] {
            bool end = false;
            while (!end) {
                auto result = m_computer->executeSingleInstruction();
                switch (result) {
                case Computer::ExecutionResult::InvalidInstruction:
                    onInvalidInstruction(m_computer->address());
                default:
                    end = true;
                    break;
                case Computer::ExecutionResult::RequireInput:
                    onInputRequired();
                    std::unique_lock lock(m_inputMutex);
                    m_waitInput.wait(lock);
                    lock.unlock();
                    if (!m_computer->hasInput()) {
                        end = true;
                        break;
                    }
                    continue;
                }
            }
            onExecutionTerminated();
            onStateChanged();
        }
    ).detach();
}

void ComputerRunner::executeUntil(int address)
{
    using ExecResult = Computer::ExecutionResult;
    if (m_runner.joinable())
        return;

    m_isRunning.store(true);

    m_runner = std::thread();
    m_runner = std::thread([this, address] {
        ExecResult result = ExecResult::Success;
        do {
            if (!m_isRunning.load())
                break;

            m_computer->cancelInput();
            result = m_computer->executeSingleInstruction();
            if (result == ExecResult::InvalidInstruction) {
                onInvalidInstruction(m_computer->address());
                break;
            }
            if (result == ExecResult::RequireInput) {
                onInputRequired();
                std::unique_lock lock(m_inputMutex);
                m_waitInput.wait(lock);
                lock.unlock();
                if (!m_computer->hasInput())
                    break;
                continue;
            }

            if (m_computer->rom()->breakpoint(m_computer->address()))
                break;
        }
        while (m_computer->address() != address);

        m_isRunning = false;
        onExecutionTerminated();
        onStateChanged();
    });
}

void ComputerRunner::terminateExecution()
{
    m_isRunning.store(false);
    if (m_runner.joinable())
        m_runner.join();
    onStateChanged();
}

void ComputerRunner::resetComputer()
{
    terminateExecution();
    if (m_runner.joinable())
        m_runner.join();

    m_computer->resetComputer();
    onStateChanged();
}
