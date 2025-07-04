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

#ifndef CPU_H
#define CPU_H

#include "singlepin.h"
#include "device.h"
#include "commanddecoder.h"
#include "cpucommand.h"

#include "objectid.h"

namespace ObjectID {
const int Device_CPU = 1;
}

class MicroprocessorUnit : public Device
{
private:
    // Registers
    std::array<std::shared_ptr<Register>, 8> m_registers;
    std::shared_ptr<Register> m_WR, m_XWR;
    short m_bufXWR, m_bufDA;

    // Command fields
    std::shared_ptr<PinGroup> m_MI;
    std::shared_ptr<SinglePin> m_CarryIn;

    // Input pins
    std::shared_ptr<SinglePin> m_P0, m_INVPCI, m_INC, m_PR;
    std::shared_ptr<PinGroup> m_DI;

    // Output pins
    std::shared_ptr<PinGroup> m_DO, m_DA, m_OutFlags;
    std::shared_ptr<SinglePin> m_CO3, m_CO2, m_CO1, m_CO0,
        m_INV_WRLFT, m_INV_WRRT, m_INV_XWRLFT, m_INV_XWRRT,
        m_XWR0, m_XWR3, m_A15, m_B15;

    // Command decoders
    std::shared_ptr<CommandDecoder> m_CommandDecoder, m_CarryInDecoder;

    void adc(CPUCommand::Nanoinstruction::Variable var,
             CPUCommand::Nanoinstruction::Argument arg1,
             CPUCommand::Nanoinstruction::Argument arg2,
             bool inverseArg1=false, bool inverseArg2=false);
    void logic_and(CPUCommand::Nanoinstruction::Variable var,
                   CPUCommand::Nanoinstruction::Argument arg1,
                   CPUCommand::Nanoinstruction::Argument arg2,
                   bool inverseArg1=false, bool inverseArg2=false);
    void logic_or(CPUCommand::Nanoinstruction::Variable var,
                  CPUCommand::Nanoinstruction::Argument arg1,
                  CPUCommand::Nanoinstruction::Argument arg2,
                  bool inverseArg1=false, bool inverseArg2=false);
    void logic_xor(CPUCommand::Nanoinstruction::Variable var,
                   CPUCommand::Nanoinstruction::Argument arg1,
                   CPUCommand::Nanoinstruction::Argument arg2,
                   bool inverseResult=false);

    void shift(CPUCommand::Nanoinstruction::Operation op,
               CPUCommand::Nanoinstruction::Variable var,
               bool old_sign=false);

    std::uint64_t getArgument(CPUCommand::Nanoinstruction::Argument arg)
    {
        using ARG = CPUCommand::Nanoinstruction::Argument;
        switch(arg) {
        case ARG::NONE:
            return 0;
        case ARG::RF0: return m_registers[0]->value(); break;
        case ARG::RF1: return m_registers[1]->value(); break;
        case ARG::RF2: return m_registers[2]->value(); break;
        case ARG::RF3: return m_registers[3]->value(); break;
        case ARG::RF4: return m_registers[4]->value(); break;
        case ARG::RF5: return m_registers[5]->value(); break;
        case ARG::RF6: return m_registers[6]->value(); break;
        case ARG::RF7: return m_registers[7]->value(); break;
        case ARG::WR:  return m_WR->value(); break;
        case ARG::XWR: return m_XWR->value(); break;
        case ARG::DI:  return m_DI->value(); break;
        }

        return 0;
    }

    void setOutput(CPUCommand::Nanoinstruction::Variable var, std::uint64_t value)
    {
        using VAR = CPUCommand::Nanoinstruction::Variable;
        switch (var) {
        case VAR::RF0: m_registers[0]->setValue(value); break;
        case VAR::RF1: m_registers[1]->setValue(value); break;
        case VAR::RF2: m_registers[2]->setValue(value); break;
        case VAR::RF3: m_registers[3]->setValue(value); break;
        case VAR::RF4: m_registers[4]->setValue(value); break;
        case VAR::RF5: m_registers[5]->setValue(value); break;
        case VAR::RF6: m_registers[6]->setValue(value); break;
        case VAR::RF7: m_registers[7]->setValue(value); break;
        case VAR::WR:  m_WR->setValue(value); break;
        case VAR::XWR: m_XWR->setValue(value); break;
        case VAR::DO:  m_DO->setValue(value); break;
        default:;
        }
    }
public:
    MicroprocessorUnit();

    virtual std::string name() const override
    {
        return "БМП";
    }

    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const override
    {
        return {m_DI, m_P0, m_INVPCI, m_INC, m_PR};
    }

    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const override
    {
        return {m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT,
                m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15,
                m_DO, m_DA};
    }

    virtual std::vector<std::shared_ptr<Register>> registers() const override
    {
        return {m_registers[0], m_registers[1], m_registers[2], m_registers[3],
                m_registers[4], m_registers[5], m_registers[6], m_registers[7],
                m_WR, m_XWR};
    }

    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const override
    {
        return {m_DI, m_DO, m_DA, m_MI,
                m_CarryIn, m_P0, m_INVPCI, m_INC, m_PR,
                m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT,
                m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15,
                m_registers[0], m_registers[1], m_registers[2], m_registers[3],
                m_registers[4], m_registers[5], m_registers[6], m_registers[7],
                m_WR, m_XWR};
    }

    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override
    {
        return {m_MI, m_CarryIn};
    }

    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override
    {
        return {m_CommandDecoder, m_CarryInDecoder};
    }

    virtual bool execute() override;
    virtual void reset() override
    {
        for (int i = 0; i < 8; i++) m_registers[i]->reset();
        m_WR->reset();
        m_XWR->reset();
        m_MI->reset();
        m_CarryIn->reset();
        m_P0->reset();
        m_INVPCI->reset();
        m_INC->reset();
        m_PR->reset();
        m_DI->reset();
        m_DO->reset();
        m_DA->reset();
        m_OutFlags->reset();
        m_bufXWR = m_bufDA = 0;
    }

    virtual std::shared_ptr<CommandDecoder> command() const override
    {
        return m_CommandDecoder;
    }

    std::shared_ptr<CommandDecoder> carryInputDecoder() const
    {
        return m_CarryInDecoder;
    }

    std::shared_ptr<PinGroup> input() const {
        return m_DI;
    }

    std::shared_ptr<PinGroup> output() const {
        return m_DO;
    }

    std::shared_ptr<PinGroup> MI() const {
        return m_MI;
    }

    std::shared_ptr<SinglePin> carryInput() const {
        return m_CarryIn;
    }
};

#endif // CPU_H
