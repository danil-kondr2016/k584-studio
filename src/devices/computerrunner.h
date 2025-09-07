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

#ifndef COMPUTERRUNNER_H
#define COMPUTERRUNNER_H

#include "computer.h"

#include <atomic>
#include <condition_variable>
#include <thread>

#include <sigc++/sigc++.h>

class ComputerRunner {
private:
    bool get_input();
protected:
    Computer *m_computer;
    std::mutex m_inputMutex;
    std::condition_variable m_waitInput;
    std::thread m_runner;
    std::atomic_bool m_isRunning;

public:
    ComputerRunner(Computer *computer)
    : m_computer(computer)
    {
    }

    sigc::signal<void(int)> invalidInstruction;
    sigc::signal<void()> executionTerminated;
    sigc::signal<void()> inputRequired;
    sigc::signal<void()> stateChanged;    

    void setAddress(int newAddress)
    {
        m_computer->setAddress(newAddress);
        stateChanged.emit();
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
        if (m_runner.joinable())
            m_runner.join();
    }

    void singleStep();
    void executeUntil(int address);
    void resetComputer();
    void terminateExecution();

    virtual ~ComputerRunner() {
        if (m_runner.joinable())
            m_runner.join();
    }
};

#endif
