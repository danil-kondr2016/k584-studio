/*
 * Copyright (c) 2025, 2026 Danila A. Kondratenko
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

#include "computerrunner.h"

bool ComputerRunner::get_input()
{
    Q_EMIT inputRequired();
    std::unique_lock lock(m_inputMutex);
    m_waitInput.wait(lock);

    lock.unlock();
    return m_inputValue.has_value();
}

void ComputerRunner::singleStep()
{
    if (!m_computer->wantsInput())
        m_inputValue.reset();
    std::thread(
        [this] {
            bool end = false;
            while (!end) {
                auto result = m_computer->executeSingleInstruction(m_inputValue);
                switch (result) {
                case Computer::ExecutionResult::InvalidInstruction:
                    Q_EMIT invalidInstruction(m_computer->address());
                    [[fallthrough]];
                default:
                    end = true;
                    break;
                case Computer::ExecutionResult::RequireInput:
                    if (!get_input()) {
                        end = true;
                        break;
                    }
                    continue;
                }
            }

            Q_EMIT executionTerminated();
            Q_EMIT stateChanged();
        }
    ).detach();
}

void ComputerRunner::executeUntil(int address)
{
    using ExecResult = Computer::ExecutionResult;

    if (m_isRunning.load())
        return;

    if (m_runner.joinable()) {
        m_runner.request_stop();
        m_runner.join();
    }

    m_runner = std::jthread();
    m_runner = std::jthread([this, address] (std::stop_token stoken) {
        ExecResult result = ExecResult::Success;
        int previous_address = m_computer->address();
        int current_address = m_computer->address();

        do {
            if (stoken.stop_requested()) {
                m_isRunning.store(false);
                break;
            }
            else {
                if (!m_isRunning.load())
                    m_isRunning.store(true);
            }

            if (result != ExecResult::RequireInput)
                if (!m_computer->wantsInput())
                    m_inputValue.reset();

            result = m_computer->executeSingleInstruction(m_inputValue);
            if (result == ExecResult::InvalidInstruction) {
                Q_EMIT invalidInstruction(m_computer->address());
                break;
            }
            if (result == ExecResult::RequireInput) {
                if (!get_input()) 
                    break;
                continue;
            }

            previous_address = current_address;
            current_address = m_computer->address();
            if (result == ExecResult::Breakpoint)
                break;
            if (address == -2 && previous_address == (N_INSTRUCTIONS - 1) && current_address == 0)
                break;
        }
        while (m_computer->address() != address);

        Q_EMIT executionTerminated();
        Q_EMIT stateChanged();

        if (m_isRunning.load())
            m_isRunning.store(false);
    });
}

void ComputerRunner::terminateExecution()
{
    if (m_runner.joinable()) {
        m_runner.request_stop();
        m_runner.join();
    }

    Q_EMIT stateChanged();
}

void ComputerRunner::resetComputer()
{
    if (m_runner.joinable()) {
        m_runner.request_stop();
        m_runner.join();
    }

    m_computer->resetComputer();
    m_inputValue.reset();

    Q_EMIT stateChanged();
}
