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

#include "devices/computer.h"

#include <atomic>
#include <condition_variable>
#include <thread>

#include <QObject>

/** \addtogroup ui
 * @{
 */

/**
 * \brief Исполнитель для компьютера.
 */
class ComputerRunner: public QObject {
    Q_OBJECT
private:
    /**
     * \brief Получить входное значение.
     */
    bool get_input();
protected:
    /// Компьютер.
    Computer *m_computer;
    
    /// Мьютекс для ожидания ввода.
    std::mutex m_inputMutex;
    /// Условная переменная о наличии ввода.
    std::condition_variable m_waitInput;
    /**
     * \brief Поток-запускатель.
     *
     * \todo заменить std::thread на std::jthread
     */
    std::thread m_runner;
    
    /// Флаг выполнения.
    std::atomic_bool m_isRunning;

    /// Входное значение.
    std::optional<BaseValue> m_inputValue;

public:
    /**
     * Конструктор исполнителя компьютера.
     *
     * \param computer компьютер
     */
    ComputerRunner(Computer *computer, QObject *parent=nullptr)
    : QObject(parent)
    , m_computer(computer)
    {
    }


    /**
     * \brief Установить адрес текущей микроинструкции.
     * \param newAddress новый адрес
     */
    void setAddress(int newAddress)
    {
        m_computer->setAddress(newAddress);
        Q_EMIT stateChanged();
    }

    /**
     * \brief Установить входное значение.
     * \param inputValue входное значение
     */
    void setInput(int inputValue)
    {
        m_inputValue = inputValue;
        m_waitInput.notify_all();
    }

    /**
     * \brief Убрать входное значение.
     */
    void cancelInput()
    {
        m_inputValue.reset();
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
Q_SIGNALS:
    /**
     * \brief Сигнал "Неверная инструкция".
     * \param IP указатель инструкции
     */
    void invalidInstruction(int IP);
    /**
     * \brief Сигнал "Исполнение завершено".
     */
    void executionTerminated();
    /**
     * \brief Сигнал "Требуется ввод".
     */
    void inputRequired();
    /**
     * \brief Сигнал "Состояние изменено".
     */
    void stateChanged();
};

/** @} */

#endif
