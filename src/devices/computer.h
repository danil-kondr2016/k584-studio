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

#include "cpu.h"
#include "mpc.h"
#include "lm.h"
#include "bt.h"
#include "externalsystem.h"

#include "namedvalue.h"
#include "singlepin.h"

#include "readonlymemory.h"
#include "fullmicrocodeworddecoder.h"

#include <memory>
#include <optional>

class Computer
{
public:
    enum class ExecutionResult {
        Success, RequireInput, InvalidInstruction    
    };

private:
    std::optional<BaseValue> m_inputValue;

    std::shared_ptr<MicroprocessorUnit> m_CPU;
    std::shared_ptr<MicroprogramController> m_MPC;
    std::shared_ptr<LogicalMuxer> m_LM;
    std::shared_ptr<BusTransceiver> m_BT;
    std::shared_ptr<ExternalSystem> m_ES;

    std::shared_ptr<PinGroup> m_Input, m_Output, m_External, m_Address;
    std::shared_ptr<PinGroup> m_Control, m_ExternalCtl;
    std::unique_ptr<ReadOnlyMemory> m_ROM;
    std::unique_ptr<FullMicrocodeWordDecoder> m_Decoder;

    ExecutionResult executeBT(unsigned opcode, bool outputEnable, bool takeInput=true);
    bool takeDataFromMPC(unsigned opcode);
    ExecutionResult executeMPC(unsigned opcode);
    ExecutionResult executeCPU(unsigned opcode, bool carry);
    ExecutionResult executeLM(unsigned opcode);
    ExecutionResult executeES();

public:
    Computer();
    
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

    std::weak_ptr<ExternalSystem> externalSystem() const {
        return m_ES;
    }

    std::weak_ptr<PinGroup> inputBus() const {
        return m_Input;
    }

    std::weak_ptr<PinGroup> outputBus() const {
        return m_Output;
    }

    std::weak_ptr<PinGroup> externalBus() const {
        return m_External;
    }

    std::weak_ptr<PinGroup> addressBus() const {
        return m_Address;
    }

    std::vector<std::shared_ptr<NamedValue>> computerState() const {
        return {m_Input, m_Output, m_External, m_Address};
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
        return m_inputValue.has_value();
    }

    bool wantsInput() const {
        return m_ES->givesData();
    }
    
    ExecutionResult executeSingleInstruction();

public:
    void setAddress(int newAddress);
    void setInput(int inputValue);
    void cancelInput();

    void resetComputer();
};

#endif // COMPUTER_H
