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

#include "lm.h"
#include "lmcommand.h"

using ObjectID::Device_LM;
using ObjType = ObjectID::Type;

LogicalMuxer::LogicalMuxer()
    : Device(ObjectID::Create(Device_LM, ObjType::Device, 0))
    , m_CO3(new OutputFlag("ПАЛУ3"))
    , m_CO2(new OutputFlag("ПАЛУ2"))
    , m_CO1(new OutputFlag("ПАЛУ1"))
    , m_CO0(new OutputFlag("ПАЛУ0"))
    , m_INV_WRLFT(new OutputFlag("!СДЛ1", true))
    , m_INV_WRRT(new OutputFlag("!СДП1", true))
    , m_INV_XWRLFT(new OutputFlag("!СДЛ2", true))
    , m_INV_XWRRT(new OutputFlag("!СДП2", true))
    , m_XWR0(new OutputFlag("РРР0"))
    , m_XWR3(new OutputFlag("РРР3"))
    , m_A15(new OutputFlag("A15"))
    , m_B15(new OutputFlag("B15"))
    , m_DT(new OutputFlag("СД"))
    , m_DR(new OutputFlag("ППД"))
    , m_M0(new OutputFlag("M0"))
    , m_M1(new OutputFlag("M1"))
    , m_MI(new PinGroup("МИ", 10))
    , m_CommandDecoder(new LMCommand(ObjectID::Create(Device_LM, ObjType::CommandFieldDecoder, 0)))
{

}

/*
 * TODO: рассмотреть вопрос, связанный с командами.
 * Нужно выдавать напрямую значения или пропускать через инвертор?
 */
bool LogicalMuxer::value(int channelCode, bool *ok) const
{
    if (ok) *ok = true;

    switch (channelCode) {
    case LMCommand::Zero:      return false;
    case LMCommand::One:       return true;
    case LMCommand::InvCO3:    return !m_CO3->value();
    case LMCommand::InvCO2:    return !m_CO2->value();
    case LMCommand::InvCO1:    return !m_CO1->value();
    case LMCommand::InvCO0:    return !m_CO0->value();
    case LMCommand::InvWRLFT:  return m_INV_WRLFT->value();
    case LMCommand::InvWRRT:   return m_INV_WRRT->value();
    case LMCommand::InvXWRLFT: return m_INV_XWRLFT->value();
    case LMCommand::InvXWRRT:  return m_INV_XWRRT->value();
    case LMCommand::InvXWR0:   return !m_XWR0->value();
    case LMCommand::InvXWR3:   return !m_XWR3->value();
    case LMCommand::InvA15:    return !m_A15->value();
    case LMCommand::InvB15:    return !m_B15->value();
    case LMCommand::InvDTM:    return !m_DT->value();
    case LMCommand::InvDRA:    return !m_DR->value();
    default:                   if (ok) *ok = false; return false;
    }
}

bool LogicalMuxer::execute()
{
    std::uint64_t opcode = m_MI->value();
    int m0 = (opcode >> 5) & 0x1F;
    int m1 = (opcode) & 0x1F;

    bool ok;
    m_M0->setValue(value(m0, &ok));
    if (!ok)
        return false;

    m_M1->setValue(value(m1, &ok));
    return ok;
}
