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

#include "bt.h"

using ObjectID::Device_BT;
using ObjType = ObjectID::Type;

BusTransceiver::BusTransceiver()
    : Device(ObjectID::Create(Device_BT, ObjType::Device, 0))
    , m_R1(new Register("РР1", 16))
    , m_R2(new Register("РР2", 16))
    , m_M1(new PinGroup("М1", 16))
    , m_M2(new PinGroup("М2", 16))
    , m_M3(new PinGroup("М3", 16))
    , m_MI(new PinGroup("МИ", 8, 0x10))
    , m_OE(new SinglePin("РВ"))
    , m_DTM(new SinglePin("СД"))
    , m_DRA(new SinglePin("ППД"))
    , m_OEDecoder(new BooleanCommandDecoder(ObjectID::Device_BT_OE_Decoder, "РВ"))
    , m_CommandDecoder(new BTCommand(ObjectID::Create(Device_BT, ObjType::CommandFieldDecoder, 0)))
{

}

bool BusTransceiver::executeNanoinstruction(BTCommand::Nanoinstruction &instr)
{
    using BUS = BTCommand::Nanoinstruction::Bus;
    if (instr.source == BUS::NONE)
        return true;

    BaseValue value;
    // имитация работы внешней системы - в роли внешней системы
    // выступает пользователь, который вводит число
    if (instr.source == BUS::M3) {
        m_DTM->setValue(true);
    }

    switch (instr.source) {
    case BUS::M1: value = m_M1->value(); break;
    case BUS::M2: value = m_M2->value(); break;
    case BUS::M3: value = m_M3->value(); break;
    case BUS::R1: value = m_R1->value(); break;
    case BUS::R2: value = m_R2->value(); break;
    default: throw std::logic_error("invalid value of source");
    }

    if (instr.temp != BUS::NONE) {
        switch (instr.temp) {
        case BUS::R1: m_R1->setValue(value); break;
        case BUS::R2: m_R2->setValue(value); break;
        default: throw std::logic_error("invalid value of temp");
        }
    }

    // имитация работы внешней системы
    if (instr.dest == BUS::M3) {
        if (m_OE->value())
            m_DRA->setValue(true);
    }

    switch (instr.dest) {
    case BUS::M1: m_M1->setValue(value); break;
    case BUS::M2: m_M2->setValue(value); break;
    case BUS::M3: if (m_OE->value()) m_M3->setValue(value); break;
    case BUS::R1: m_R1->setValue(value); break;
    case BUS::R2: m_R2->setValue(value); break;
    default: throw std::logic_error("invalid value of destination");
    }

    return true;
}

bool BusTransceiver::execute()
{
    m_DTM->reset();
    m_DRA->reset();

    if (m_MI->value() == BTCommand::FORBIDDEN_OPCODE) {
        // Запрещена выдача команды М2 := М1, М1 := М2
        return false;
    }

    int m2, m1, opcode;

    opcode = m_MI->value();
    m1 = (opcode & 0xF);
    m2 = (opcode >> 4) & 0xF;

    executeNanoinstruction(BTCommand::lookup_table_1[m1]);
    executeNanoinstruction(BTCommand::lookup_table_2[m2]);

    return true;
}
