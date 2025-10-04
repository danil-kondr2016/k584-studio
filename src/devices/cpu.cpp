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

#include "cpu.h"

using ObjectID::Device_CPU;
using ObjType = ObjectID::Type;

MicroprocessorUnit::MicroprocessorUnit()
    : Device(ObjectID::Create(ObjectID::Device_CPU, ObjectID::Type::Device, 0))
    , m_bufXWR(0), m_bufDA(0)
    , m_MI(new PinGroup("МИ", 9, 136))
    , m_CarryIn(new SinglePin("ВхПАЛУ"))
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
    , m_CommandDecoder(new CPUCommand(ObjectID::Create(Device_CPU, ObjType::CommandFieldDecoder, 0)))
    , m_CarryInDecoder(new BooleanCommandDecoder(ObjectID::Create(Device_CPU, ObjType::CommandFieldDecoder, 1), "ВхПАЛУ"))
{
    for (int i = 0; i < 8; i++)
        m_registers[i] = std::shared_ptr<Register>(new Register("РОН"+std::to_string(i), 16));
    m_WR = std::shared_ptr<Register>(new Register("РР", 16));
    m_XWR = std::shared_ptr<Register>(new Register("РРР", 16));
    m_P0 = std::shared_ptr<SinglePin>(new SinglePin("P0", true));
    m_INVPCI = std::make_shared<SinglePin>("!ПСч", true);
    m_INC = std::make_shared<SinglePin>("ИНКР");
    m_PR = std::make_shared<SinglePin>("ПР");
    m_DI = std::make_shared<PinGroup>("ШВх", 16, 0, 0);
    m_DO = std::make_shared<PinGroup>("ШВ", 16, 0, 0);
    m_DA = std::make_shared<PinGroup>("ША", 16, 0, 0);
    m_OutFlags = std::make_shared<PinGroup>("Выходные флаги");
    m_OutFlags->addPin(m_CO3);
    m_OutFlags->addPin(m_CO2);
    m_OutFlags->addPin(m_CO1);
    m_OutFlags->addPin(m_CO0);
    m_OutFlags->addPin(m_INV_WRLFT);
    m_OutFlags->addPin(m_INV_WRRT);
    m_OutFlags->addPin(m_INV_XWRLFT);
    m_OutFlags->addPin(m_INV_XWRRT);
    m_OutFlags->addPin(m_XWR0);
    m_OutFlags->addPin(m_XWR3);
    m_OutFlags->addPin(m_A15);
    m_OutFlags->addPin(m_B15);
}

bool MicroprocessorUnit::execute()
{
    using Command = CPUCommand::Nanoinstruction;
    using OP = Command::Operation;

    // ищем инструкцию в таблице микроинструкций
    unsigned opcode = m_MI->value();
    const Command &cmd = CPUCommand::lookup_table[opcode];

    m_OutFlags->reset();
    m_DO->reset();
    m_DA->reset();
    BaseValue old_wr = m_WR->value();
    // выполняем операцию в зависимости от типа
    switch (cmd.operation) {
    case OP::ADD:
    case OP::SUM:
        adc(cmd.target, cmd.arg1, cmd.arg2, cmd.inv_arg1, cmd.inv_arg2);
        break;
    case OP::AND:
        logic_and(cmd.target, cmd.arg1, cmd.arg2, cmd.inv_arg1, cmd.inv_arg2);
        break;
    case OP::OR:
        logic_or(cmd.target, cmd.arg1, cmd.arg2, cmd.inv_arg1, cmd.inv_arg2);
        break;
    case OP::XOR:
        logic_xor(cmd.target, cmd.arg1, cmd.arg2);
        break;
    case OP::NXOR:
        logic_xor(cmd.target, cmd.arg1, cmd.arg2, true);
        break;
    case OP::LSL:
    case OP::LSR:
    case OP::ASL:
    case OP::ASR:
    case OP::RSL:
    case OP::RSR:
        adc(cmd.target, cmd.arg1, cmd.arg2, cmd.inv_arg1, cmd.inv_arg2);
        shift(cmd.operation, cmd.target, old_wr&0x8000);
        break;
    case OP::SET:
        setOutput(cmd.target, getArgument(cmd.arg1));
        break;
    case OP::SET_NC:
        if (m_CarryIn->value())
            setOutput(cmd.target, 0);
        else
            setOutput(cmd.target, 65535);
        break;
    default:
        return false;
    }

    // изменяем регистр R7 в зависимости от вывода
    if (!m_INVPCI->value()) {
        BaseValue r7 = m_registers[7]->value();
        if (m_INC->value()) r7 += 2;
        else r7++;
        m_registers[7]->setValue(r7);
    }

    // выдаём содержимое буферных регистров шины адреса и РРР
    m_DA->setValue(m_bufDA);

    m_XWR0->setValue((m_bufXWR & 0x0001) != 0);
    m_XWR3->setValue((m_bufXWR & 0x8000) != 0);

    // устанавливаем биты на шинах A и B
    // шины A и B суть шины АЛУ К584ВМ1 и указывают на старшие биты
    // аргументов (очень удобно, ничего не надо сдвигать, чтоб
    // проверить)
    BaseValue A_bus, B_bus;
    A_bus = getArgument(cmd.arg1);
    B_bus = getArgument(cmd.arg2);

    m_A15->setValue((A_bus&0x8000) != 0);
    m_B15->setValue((B_bus&0x8000) != 0);

    // заполняем буферные регистры
    if (m_PR->value())
        m_bufDA = m_registers[7]->value();
    else
        m_bufDA = (cmd.wr_to_da) ? m_WR->value() : m_XWR->value();

    return true;
}

// Потетрадное сложение
// TODO: избавиться ото всех магических чисел
void MicroprocessorUnit::adc(
    CPUCommand::Nanoinstruction::Variable var,
    CPUCommand::Nanoinstruction::Argument arg1,
    CPUCommand::Nanoinstruction::Argument arg2,
    bool inverseArg1,
    bool inverseArg2)
{
    BaseValue A, B, V;
    bool carry = m_CarryIn->value();
    bool ci = carry;

    A = getArgument(arg1);
    if (inverseArg1)
        A = (~A) & 0xFFFF;

    B = getArgument(arg2);
    if (inverseArg2)
        B = (~B) & 0xFFFF;

    for (int i = 0; i < 4; i++) {
        unsigned A_section = (A >> (i * 4)) & 0xF;
        unsigned B_section = (B >> (i * 4)) & 0xF;

        carry = ((A_section + B_section + (carry ? 1 : 0)) >> 4 & 1) != 0;
        switch (i) {
        case 0: m_CO0->setValue(carry); break;
        case 1: m_CO1->setValue(carry); break;
        case 2: m_CO2->setValue(carry); break;
        case 3: m_CO3->setValue(carry); break;
        }
    }

    V = (A + B + (ci ? 1 : 0)) & 0xFFFF;
    setOutput(var, V);
}

void MicroprocessorUnit::logic_and(
    CPUCommand::Nanoinstruction::Variable var,
    CPUCommand::Nanoinstruction::Argument arg1,
    CPUCommand::Nanoinstruction::Argument arg2,
    bool inverseArg1,
    bool inverseArg2)
{
    std::uint64_t A, B, V;

    A = getArgument(arg1);
    if (inverseArg1)
        A = (~A) & 0xFFFF;

    B = getArgument(arg2);
    if (inverseArg2)
        B = (~B) & 0xFFFF;

    V = A & B;
    setOutput(var, V);
}

void MicroprocessorUnit::logic_or(
    CPUCommand::Nanoinstruction::Variable var,
    CPUCommand::Nanoinstruction::Argument arg1,
    CPUCommand::Nanoinstruction::Argument arg2,
    bool inverseArg1,
    bool inverseArg2)
{
    std::uint64_t A, B, V;

    A = getArgument(arg1);
    if (inverseArg1)
        A = (~A) & 0xFFFF;

    B = getArgument(arg2);
    if (inverseArg2)
        B = (~B) & 0xFFFF;

    V = A | B;
    setOutput(var, V);
}

void MicroprocessorUnit::logic_xor(
    CPUCommand::Nanoinstruction::Variable var,
    CPUCommand::Nanoinstruction::Argument arg1,
    CPUCommand::Nanoinstruction::Argument arg2,
    bool inverseResult)
{
    std::uint64_t A, B, V;

    A = getArgument(arg1);
    B = getArgument(arg2);

    V = A ^ B;
    if (inverseResult) V = (~V) & 0xFFFF;

    setOutput(var, V);
}

void MicroprocessorUnit::shift(
    CPUCommand::Nanoinstruction::Operation op,
    CPUCommand::Nanoinstruction::Variable var,
    bool old_sign)
{
    using OP = CPUCommand::Nanoinstruction::Operation;
    using VAR = CPUCommand::Nanoinstruction::Variable;

    int bit, sign;
    std::uint64_t A, B;

    A = m_WR->value();
    B = m_XWR->value();
    m_INV_WRLFT->reset();
    m_INV_WRRT->reset();
    m_INV_XWRLFT->reset();
    m_INV_XWRRT->reset();

    sign = (A & 0x8000) ? 1 : 0;

    switch (op) {
    case OP::LSL:
        m_INV_WRLFT->setValue(!sign);
        A <<= 1;
        if (var == VAR::WR_XWR) {
            bit = (B & 0x8000) ? 1 : 0;
            m_INV_XWRLFT->setValue(!bit);
            m_INV_WRRT->setValue(!bit);
            B <<= 1;
            A |= bit;
        }

        break;
    case OP::LSR:
        bit = A & 1;
        A >>= 1;
        m_INV_WRRT->setValue(!bit);
        if (var == VAR::WR_XWR) {
            m_INV_XWRLFT->setValue(!bit);
            m_INV_XWRRT->setValue(!(B & 1));
            B >>= 1;
            B |= bit << 15;
        }

        break;
    case OP::ASL:
        m_INV_WRLFT->setValue(!sign);
        A <<= 1;
        if (var == VAR::WR_XWR) {
            if (m_P0->value()) {
                bit = (B >> 15) & 1;
            }
            else {
                bit = (B >> 14) & 1;
            }

            B <<= 1;
            A |= bit;
            if (!m_P0->value()) {
                B &= 0x7FFF;
                B |= (A & 0x8000);
            }
        }

        break;
    case OP::ASR:
        bit = A & 1;
        // Из справочника Хвоща:
        // При использовании арифметического сдвига SAR следует помнить,
        // что в старшем разряде рабочего регистра размножается не
        // знак результата операции ALU, а старый знак WR.
        A >>= 1;
        A = (A & 0x7FFF) | (old_sign ? 0x8000 : 0x0000);
        m_INV_WRRT->setValue(!bit);
        if (var == VAR::WR_XWR) {
            if (m_P0->value()) {
                m_INV_XWRRT->setValue(!(B & 1));
                m_INV_XWRLFT->setValue(!bit);
                B >>= 1;
                if (m_P0->value()) {
                    B |= bit << 15;
                }
                else {
                    B &= 0x3FFF;
                    B |= bit << 14;
                    B |= old_sign ? 0x8000 : 0x0000;
                }
            }
        }

        break;
    case OP::RSL:
        if (var == VAR::WR) {
            A = (A << 1) | sign;
            m_INV_WRLFT->setValue(!sign);
            m_INV_WRRT->setValue(!sign);
        }
        else if (var == VAR::WR_XWR) {
            bit = (B & 0x8000) >> 15;
            A = (A << 1) | bit;
            B = (B << 1) | sign;
            m_INV_XWRLFT->setValue(!bit);
            m_INV_WRRT->setValue(!bit);
            m_INV_WRLFT->setValue(!sign);
        }
        break;
    case OP::RSR:
        if (var == VAR::WR) {
            bit = A & 1;
            A = (A >> 1) | (bit << 15);
            m_INV_WRLFT->setValue(!bit);
            m_INV_WRRT->setValue(!bit);
        }
        else if (var == VAR::WR_XWR) {
            sign = (B & 1) << 15;
            bit = (A & 1) << 15;

            A = (A >> 1) | sign;
            B = (B >> 1) | bit;

            m_INV_WRRT->setValue(!bit);
            m_INV_XWRLFT->setValue(!bit);
            m_INV_XWRRT->setValue(!sign);
            m_INV_WRLFT->setValue(!sign);
        }
        break;
    default:
        throw std::logic_error("shift is called for non-shift operation");
    }

    setOutput(VAR::WR, A);
    setOutput(VAR::XWR, B);
}
