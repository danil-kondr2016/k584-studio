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

/**
 * \brief Исполнитель для компьютера.
 */
class ComputerRunner {
private:
    /**
     * \brief Получить входное значение.
     */
    bool get_input();
protected:
    /**
     * \brief Компьютер.
     */
    Computer *m_computer;
    
    /**
     * \brief Мьютекс для ожидания ввода.
     */
    std::mutex m_inputMutex;
    
    /**
     * \brief Условная переменная о наличии ввода.
     */
    std::condition_variable m_waitInput;
    
    /**
     * \brief Поток-запускатель.
     *
     * \todo заменить std::thread на std::jthread
     */
    std::thread m_runner;
    
    /**
     * \brief Флаг выполнения.
     */
    std::atomic_bool m_isRunning;

public:
    /**
     * Конструктор исполнителя компьютера.
     *
     * \param computer компьютер
     */
    ComputerRunner(Computer *computer)
    : m_computer(computer)
    {
    }

    /**
     * \brief Сигнал "Неверная инструкция".
     */
    sigc::signal<void(int)> invalidInstruction;
    
    /**
     * \brief Сигнал "Исполнение завершено".
     */
    sigc::signal<void()> executionTerminated;
    
    /**
     * \brief Сигнал "Требуется ввод".
     */
    sigc::signal<void()> inputRequired;
    
    /**
     * \brief Сигнал "Состояние изменено".
     */
    sigc::signal<void()> stateChanged;    

    /**
     * \brief Установить адрес текущей микроинструкции.
     * \param newAddress новый адрес
     */
    void setAddress(int newAddress)
    {
        m_computer->setAddress(newAddress);
        stateChanged.emit();
    }

    /**
     * \brief Установить входное значение.
     * \param inputValue входное значение
     */
    void setInput(int inputValue)
    {
        m_computer->setInput(inputValue);
        m_waitInput.notify_all();
    }

    /**
     * \brief Убрать входное значение.
     */
    void cancelInput()
    {
        m_computer->cancelInput();
        m_waitInput.notify_all();
        if (m_runner.joinable())
            m_runner.join();
    }

    /**
     * \brief Выполнить текущую микроинструкцию.
     *
     * Исполнение микроинструкции происходит в параллельном потоке, за который
     * отвечает m_runner. 
     *
     * При исполнении текущей микроинструкции входное значение обнуляется,
     * если оно не требуется внешней системе.
     */
    void singleStep();
    
    /**
     * \brief Выполнить до заданного адреса.
     *
     * Исполнение микроинструкций происходит в параллельном потоке, за который
     * отвечает m_runner. 
     *
     * При исполнении каждой микроинструкции входное значение обнуляется,
     * если оно не требуется внешней системе.
     *
     * Если внешняя система потребовала ввода данных, поток m_runner
     * приостанавливается, пока пользователь не решит, нужно вводить данные
     * или нет.
     *
     * Исполнение останавливается, если:
     * \li текущий адрес достиг значения address;
     * \li выполнение достигло точки останова;
     * \li выполнение достигло неправильной инструкции;
     * \li ввод числа был отменён.
     * 
     * \param address конечный адрес или -1, 
     * если требуется бесконечное выполнение
     */
    void executeUntil(int address);
    
    /**
     * \brief Сбросить компьютер.
     */
    void resetComputer();
    
    /**
     * \brief Приостановить выполнение кода.
     */
    void terminateExecution();

    /**
     * Деструктор.
     */
    virtual ~ComputerRunner() {
        if (m_runner.joinable())
            m_runner.join();
    }
};

#endif
