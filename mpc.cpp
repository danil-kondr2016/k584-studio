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

#include "mpc.h"
#include "mpccommand.h"

using ObjectID::Device_MPC;
using ObjType = ObjectID::Type;

MicroprogramController::MicroprogramController()
    : Device(ObjectID::Create(Device_MPC, ObjType::Device, 0))
    , m_RMA1(new Register("РАМК1", 10))
    , m_RMA2(new Register("РАМК2", 10))
    , m_RIL(new Register("РКМ", 8))
    , m_RIH(new Register("РКС", 8))
    , m_Data(new PinGroup("ШД"))
    , m_DataH(new PinGroup("ШД15-8", 8))
    , m_DataL(new PinGroup("ШД7-0", 8))
    , m_M0(new OutputFlag("M0"))
    , m_M1(new OutputFlag("M1"))
    , m_Address(new PinGroup("ША", 10))
    , m_MI(new PinGroup("MI", 14))
    , m_CommandDecoder(new MPCCommand(ObjectID::Create(Device_MPC, ObjType::CommandFieldDecoder, 0)))
{
    m_Data->addPin(m_DataH);
    m_Data->addPin(m_DataL);
}

bool MicroprogramController::execute()
{
    std::uint64_t command = m_MI->value();
    int F, A, R;

    F = (command >> 12) & 3;
    A = (command >> 2) & 0x3FF;
    R = command & 3;

    std::uint8_t ri_value;
    bool cmd_change = false;

    // Обработка команд ввода-вывода, необходимо для дальнейших решений
    switch (R) {
    case 0: // НОП
        break;
    case 1:
        m_RIH->setValue(m_DataH->value());
        m_RIL->setValue(m_DataL->value());
        break;
    case 2:
        m_Data->reset();
        m_DataL->setValue(m_RIL->value());
        break;
    case 3:
        m_Data->reset();
        m_DataH->setValue(m_RIL->value());
        break;
    }

    switch (F) {
    case 2: // режим Сч
        if (m_useRMA2)
            A = m_RMA2->value() & 0x3FF;
        else
            A = m_RMA1->value() & 0x3FF;
        break;
    case 1: // режим ПА
        break;
    case 0: // режим РКС
        ri_value = m_RIH->value();
        cmd_change = true;
        break;
    case 3: // режим РКМ
        ri_value = m_RIL->value();
        cmd_change = true;
        break;
    }

    if (cmd_change) {
        using NI = MPCCommand::Nanoinstruction;
        using OP = NI::Operation;
        int op = (A >> 3) & 31;
        NI instr = MPCCommand::lookup_table[op];

        int NewA = 0;
        int OldA = ((m_useRMA2) ? m_RMA2->value() : m_RMA1->value()) & 0x3FF;
        switch (instr.command) {
        case OP::ADM:
            NewA = (A & 0x300) | ((A & 0x3F) << 2) | (ri_value & 3);
            break;
        case OP::ADS:
            NewA = (A & 0x300) | ((A & 0x3F) << 2) | ((ri_value >> 2) & 3);
            break;
        case OP::ATR:
            NewA = (A & 0x300) | ((ri_value & 7) << 5) | (A & 0x1F);
            break;
        case OP::ATM:
            NewA = (A & 0x300) | ((ri_value & 0xF) << 4) | (A & 0xF);
            break;
        case OP::ATS:
            NewA = (A & 0x300) | (ri_value & 0xF0) | (A & 0xF);
            break;
        case OP::PT:
            NewA = (A & 0x300) | (OldA & 0xF0) | (A & 0xF);
            break;
        case OP::APS:
            NewA = (A & 0x300) | (ri_value & 0xF8) | (A & 7);
            break;
        case OP::OUT:
            m_useRMA2 = !m_useRMA2;
            OldA = ((m_useRMA2) ? m_RMA2->value() : m_RMA1->value()) & 0x3FF;
            NewA = OldA + (A & 7);
            break;
        case OP::PTR:
            NewA = (A & 0x300) | ((A & 7) << 5) | (OldA & 0x1F);
            break;
        case OP::AB:
            NewA = (A & 0x300) | ri_value;
            break;
        case OP::MPS:
            NewA = (A & 0x300);
            if ((ri_value & 0x80) == 0x00) {
                NewA |= 0x78 | (ri_value & 0x7);
            }
            else if ((ri_value & 0xC0) == 0x80) {
                NewA |= 0x80 | (ri_value & 0x3F);
            }
            else if ((ri_value & 0xF0) == 0xC0) {
                // 11000xxx -> 11000bbb
                // 11001xxx -> 11001bbb
                NewA |= ri_value;
            }
            else if ((ri_value & 0xF0) == 0xD0) {
                NewA |= 0x70 | (ri_value & 0x7);
            }
            else if ((ri_value & 0xF0) == 0xE0) {
                NewA |= 0x70 | (ri_value & 0x7);
            }
            else if ((ri_value & 0xF0) == 0xF0) {
                NewA |= 0x70 | (ri_value & 0x7);
            }
            break;
        case OP::IN:
            m_useRMA2 = !m_useRMA2;
            NewA = (A & 0x300) | 0x40 | (A & 0x7);
            break;
        default: return false;
        }

        A = NewA;
    }

    // Применение модификаторов
    switch (F) {
    case 2:
        if (m_M0->value())
            A--;
        else
            A++;
        break;
    default:
        if (m_M0->value() && !m_M1->value())
            A--;
        else if (!m_M0->value() && m_M1->value())
            A++, A++;
        else if (!m_M0->value() && !m_M1->value())
            A++;
        break;
    }

    if (m_useRMA2)
        m_RMA2->setValue(A);
    else
        m_RMA1->setValue(A);

    if (m_useRMA2) {
        m_Address->setValue(m_RMA2->value());
    }
    else {
        m_Address->setValue(m_RMA1->value());
    }

    return true;
}
