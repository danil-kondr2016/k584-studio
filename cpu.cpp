#include "cpu.h"

#include <QDebug>

MicroprocessorUnit::MicroprocessorUnit()
    : m_bufXWR(0), m_bufDA(0), m_Command(new CPUCommand("МИ БМПП", 136))
{
    for (int i = 0; i < 8; i++)
        m_registers[i] = std::make_shared<Register>("РОН"+std::to_string(i), 16);
    m_WR = std::make_shared<Register>("РР", 16);
    m_XWR = std::make_shared<Register>("РРР", 16);
    m_MI = std::make_shared<PinGroup>("МИ");
    m_cmd_OP = m_MI->addPins("OP", 4, 4, 4);
    m_cmd_D = m_MI->addPins("D", 2, 1, 1);
    m_cmd_S = m_MI->addPins("S", 3, 0, 0);
    m_CarryIn = std::make_shared<SinglePin>("ВхПАЛУ");
    m_P0 = std::make_shared<SinglePin>("P0", true);
    m_INVPCI = std::make_shared<SinglePin>("!ПСч", true);
    m_INC = std::make_shared<SinglePin>("ИНКР");
    m_PR = std::make_shared<SinglePin>("ПР");
    m_DI = std::make_shared<PinGroup>("ШВх", 16, 0, 0);
    m_DO = std::make_shared<PinGroup>("ШВ", 16, 0, 0);
    m_DA = std::make_shared<PinGroup>("ША", 16, 0, 0);
    m_OutFlags = std::make_shared<PinGroup>("Выходные флаги");
    m_CO3 = m_OutFlags->addPin("ПАЛУ3", false, false);
    m_CO2 = m_OutFlags->addPin("ПАЛУ2", false, false);
    m_CO1 = m_OutFlags->addPin("ПАЛУ1", false, false);
    m_CO0 = m_OutFlags->addPin("ПАЛУ0", false, false);
    m_INV_WRLFT = m_OutFlags->addPin("!СДЛ1", true, true);
    m_INV_WRRT = m_OutFlags->addPin("!СДП1", true, true);
    m_INV_XWRLFT = m_OutFlags->addPin("!СДЛ2", true, true);
    m_INV_XWRRT = m_OutFlags->addPin("!СДП2", true, true);
    m_XWR0 = m_OutFlags->addPin("РРР0", false, false);
    m_XWR3 = m_OutFlags->addPin("РРР3", false, false);
    m_A15 = m_OutFlags->addPin("A15", false, false);
    m_B15 = m_OutFlags->addPin("B15", false, false);
}

void MicroprocessorUnit::execute()
{
    using Command = CPUCommand::Nanoinstruction;
    using OP = Command::Operation;

    // ищем инструкцию в таблице микроинструкций
    unsigned opcode = m_MI->value();
    const Command &cmd = CPUCommand::lookup_table[opcode];

    m_OutFlags->reset();
    std::uint64_t old_wr = m_WR->value();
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
    default:
        return;
    }

    // изменяем регистр R7 в зависимости от вывода
    if (!m_INVPCI->value()) {
        std::uint64_t r7 = m_registers[7]->value();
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
    std::uint64_t A_bus, B_bus;
    A_bus = getArgument(cmd.arg1);
    B_bus = getArgument(cmd.arg2);

    m_A15->setValue((A_bus&0x8000) != 0);
    m_B15->setValue((B_bus&0x8000) != 0);

    // заполняем буферные регистры
    if (m_PR->value())
        m_bufDA = m_registers[7]->value();
    else
        m_bufDA = (cmd.wr_to_da) ? m_WR->value() : m_XWR->value();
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
    std::uint64_t A, B, V;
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
    std::uint64_t A, B, V;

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
    }

    setOutput(VAR::WR, A);
    setOutput(VAR::XWR, B);
}
