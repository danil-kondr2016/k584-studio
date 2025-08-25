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

#ifndef COMPUTER_H
#define COMPUTER_H

#include <QObject>
#include <QMutex>
#include <QWaitCondition>
#include <QSet>

#include "cpu.h"
#include "mpc.h"
#include "lm.h"
#include "bt.h"

#include "namedvalue.h"
#include "singlepin.h"

#include "readonlymemory.h"
#include "fullmicrocodeworddecoder.h"
#include "data/k584dataadapter.h"

#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <memory>

class Computer : public QObject
{
    Q_OBJECT

public:
    enum class ExecutionResult {
        Success, RequireInput, InvalidInstruction    
    };

private:
    QMutex m_inputMutex;
    QWaitCondition m_waitInput;
    bool m_hasInput;
    BaseValue m_inputValue;

    QFutureWatcher<ExecutionResult> m_watcher;

    std::shared_ptr<MicroprocessorUnit> m_CPU;
    std::shared_ptr<MicroprogramController> m_MPC;
    std::shared_ptr<LogicalMuxer> m_LM;
    std::shared_ptr<BusTransceiver> m_BT;

    std::shared_ptr<PinGroup> m_Input, m_Output, m_External, m_Address;
    std::unique_ptr<ReadOnlyMemory> m_ROM;
    std::unique_ptr<FullMicrocodeWordDecoder> m_Decoder;
    std::unique_ptr<K584DataAdapter> m_DataAdapter;

    ExecutionResult executeBT(unsigned opcode, bool takeInput=true);
    bool takeDataFromMPC(unsigned opcode);
    ExecutionResult executeMPC(unsigned opcode);
    ExecutionResult executeCPU(unsigned opcode, bool carry);
    ExecutionResult executeLM(unsigned opcode);

public:
    explicit Computer(QObject *parent = nullptr);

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
        return m_ROM.get();
    }

    FullMicrocodeWordDecoder *commandDecoder() const {
        return m_Decoder.get();
    }

    int address() const {
        return m_Address->value();
    }

    bool hasInput() const {
        return m_hasInput;
    }

    ExecutionResult executeSingleInstruction();

signals:
    void invalidInstruction(int address);
    void executionTerminated();
    void inputRequired();
    void stateChanged();

    void codeLoaded();
    void fileLoaded(QString file);
public slots:
    void setAddress(int newAddress);
    void setInput(int inputValue);
    void cancelInput();

    void singleStep();
    void executeUntil(int address);
    void resetComputer();

    void cleanInstruction(int address);
    void cleanCode();
    void terminateExecution();

    void loadFile(QString path);
    void saveIntoFile(QString path);
};

#endif // COMPUTER_H
