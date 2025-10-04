/*
 * Copyright (c) 2025 Danila A. Kondratenko
 * Copyright (c) 2005-2024 X584 developers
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

#include "cpucommand.h"

#include <fmt/format.h>

using Operation = CPUCommand::InstructionDescription::Operation;
using Argument = CPUCommand::InstructionDescription::Argument;
using Variable = CPUCommand::InstructionDescription::Variable;
using InstructionDescription = CPUCommand::InstructionDescription;

CPUCommand::InstructionDescriptionTable CPUCommand::instruction_set {
    // формат 1
    InstructionDescription{Operation::ALU, Argument::REG, Argument::WR,           Variable::REG,    false, false,  L"aaaa00rrr", true,      L"Операция над РОН и РР, результат в РОН"},                          //00
    InstructionDescription{Operation::ALU, Argument::REG, Argument::WR,           Variable::WR,     false, false,  L"aaaa01rrr", true,      L"Операция над РОН и РР, результат в РР"},                           //01
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::WR,           Variable::DO,     false, false,  L"aaaa11000", false,     L"Подать на шину выхода результат операции над шиной входа и РР"},   //02
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::WR,           Variable::WR,     false, false,  L"aaaa11001", false,     L"Операция над шиной входа и РР, результат в РР"},                   //03
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::XWR,          Variable::WR,     false, false,  L"aaaa11011", true,      L"Операция над шиной входа и РРР, результат в РР"},                  //04
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::WR,           Variable::XWR,    false, false,  L"aaaa11100", true,      L"Операция над шиной входа и РР, результат в РРР"},                  //05
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::XWR,          Variable::XWR,    false, false,  L"aaaa11110", true,      L"Операция над шиной входа и РРР, результат в РРР"},                 //06
    InstructionDescription{Operation::ALU, Argument::DI,  Argument::XWR,          Variable::DO,     false, false,  L"aaaa11111", true,      L"Подать на шину выхода результат операции над шиной входа и РРР"},  //07
    //формат 2
    InstructionDescription{Operation::SUM, Argument::REG, Argument::WR,           Variable::XWR,    false, false,  L"001110rrr", true,      L"Поместить в РРР сумму РОНа, РР и ПАЛУ"},                           //08
    InstructionDescription{Operation::SUM, Argument::REG, Argument::DI,           Variable::WR,     false, false,  L"010010rrr", true,      L"Поместить в РР сумму РОНа, шины входа и ПАЛУ"},                    //09
    InstructionDescription{Operation::SUM, Argument::REG, Argument::DI,           Variable::XWR,    false, false,  L"010110rrr", true,      L"Поместить в РРР сумму РОНа, шины входа и ПАЛУ"},                   //10
    InstructionDescription{Operation::SUM, Argument::REG, Argument::DI,           Variable::REG,    false, false,  L"011110rrr", true,      L"Прибавить к РОНу сумму шины входа и ПАЛУ"},                        //11
    InstructionDescription{Operation::SUM, Argument::REG, Argument::XWR,          Variable::WR,     false, false,  L"110010rrr", true,      L"Поместить в РР сумму РОНа, РРР и ПАЛУ"},                           //12
    InstructionDescription{Operation::SUM, Argument::REG, Argument::XWR,          Variable::XWR,    false, false,  L"110110rrr", true,      L"Прибавить к РРР сумму РОНа и ПАЛУ"},                               //13
    InstructionDescription{Operation::SUM, Argument::XWR, Argument::NONE,         Variable::REG,    false, false,  L"111010rrr", true,      L"Присвоить РОНу сумму РРР и ПАЛУ"},                                 //14
    InstructionDescription{Operation::SUM, Argument::WR,  Argument::DI,           Variable::XWR,    false, false,  L"001111010", true,      L"Поместить в РРР сумму РР, шины входа и ПАЛУ"},                     //15
    InstructionDescription{Operation::SUM, Argument::WR,  Argument::DI,           Variable::DO,     false, false,  L"011111010", true,      L"Подать на шину выхода сумму РР, шины входа и ПАЛУ"},               //16
    InstructionDescription{Operation::SUM, Argument::XWR, Argument::DI,           Variable::WR,     false, false,  L"110011010", true,      L"Поместить в РР сумму РРР, шины входа и ПАЛУ"},                     //17
    InstructionDescription{Operation::SUM, Argument::XWR, Argument::DI,           Variable::XWR,    false, false,  L"110111010", true,      L"Прибавить к РРР сумму шины входа и ПАЛУ"},                         //18
    InstructionDescription{Operation::SUM, Argument::XWR, Argument::NONE,         Variable::DO,     false, false,  L"111011010", true,      L"Подать на шину выхода сумму РРР и ПАЛУ"},                          //19
    //формат 3
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::REG,    false, false,  L"111110rrr", true,      L"Переслать слово из шины входа в РОН"},                             //20
    InstructionDescription{Operation::SET, Argument::REG, Argument::NONE,         Variable::DO,     false, false,  L"000010rrr", true,      L"Переслать значение РОНа на шину выхода"},                          //21
    InstructionDescription{Operation::SET, Argument::REG, Argument::NONE,         Variable::XWR,    false, false,  L"000110rrr", true,      L"Переслать значение РОНа в РРР"},                                   //22
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::WR,     false, false,  L"011010xxx", true,      L"Переслать слово из шины входа в РР"},                              //23
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::WR,     false, false,  L"011011010", true,      L"Переслать слово из шины входа в РР"},                              //24
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::XWR,    false, false,  L"000111010", true,      L"Переслать слово из шины входа в РРР"},                             //25
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::DO,     false, false,  L"111111010", true,      L"Переслать слово с шины входа на шину выхода"},                     //26
    InstructionDescription{Operation::SET, Argument::DI,  Argument::NONE,         Variable::DO,     false, false,  L"000011010", true,      L"Переслать слово с шины входа на шину выхода"},                     //27
    //формат 4
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::DI,           Variable::WR_XWR, false, true,   L"100011010", true,      L"Сдвиг циклический левый двойной точности суммы РР, инверсного значения шины входа и ПАЛУ"},     //28
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::DI,           Variable::WR_XWR, false, false,  L"100111010", true,      L"Сдвиг циклический левый двойной точности суммы РР, шины входа и ПАЛУ"},                         //29
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::REG,          Variable::WR_XWR, false, true,   L"100010rrr", true,      L"Сдвиг циклический левый двойной точности суммы РР, инверсного значения РОНа и ПАЛУ"},           //30
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::REG,          Variable::WR_XWR, false, false,  L"100110rrr", true,      L"Сдвиг циклический левый двойной точности суммы РР, РОНа и ПАЛУ"},                               //31
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"101010xxx", true,      L"Сдвиг арифметический правый двойной точности суммы РР и ПАЛУ"},                                 //32
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"101011010", true,      L"Сдвиг арифметический правый двойной точности суммы РР и ПАЛУ"},                                 //33
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::DI,           Variable::WR_XWR, false, true,   L"001011010", true,      L"Сдвиг арифметический правый двойной точности суммы РР, инверсного значения шины входа и ПАЛУ"}, //34
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::DI,           Variable::WR_XWR, false, false,  L"101111010", true,      L"Сдвиг арифметический правый двойной точности суммы РР, шины входа и ПАЛУ"},                     //35
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::REG,          Variable::WR_XWR, false, true,   L"001010rrr", true,      L"Сдвиг арифметический правый двойной точности суммы РР, инверсного значения РОНа и ПАЛУ"},       //36
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::REG,          Variable::WR_XWR, false, false,  L"101110rrr", true,      L"Сдвиг арифметический правый двойной точности суммы РР, РОНа и ПАЛУ"},                           //37
    //формат 5
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"000011101", true,      L"Поместить в РР сдвиг арифметический правый суммы РР и ПАЛУ"},      //38
    InstructionDescription{Operation::RSR, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"x00111101", true,      L"Поместить в РР сдвиг циклический правый суммы РР и ПАЛУ"},         //39
    InstructionDescription{Operation::ASL, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"001011101", true,      L"Поместить в РР сдвиг арифметический левый суммы РР и ПАЛУ"},       //40
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"x01111101", true,      L"Поместить в РР сдвиг циклический левый суммы РР и ПАЛУ"},          //41
    InstructionDescription{Operation::LSR, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"100011101", true,      L"Поместить в РР сдвиг логический правый суммы РР и ПАЛУ"},          //42
    InstructionDescription{Operation::LSL, Argument::WR,  Argument::NONE,         Variable::WR,     false, false,  L"101011101", true,      L"Поместить в РР сдвиг логический левый суммы РР и ПАЛУ"},           //43
    //формат 6
    InstructionDescription{Operation::ASR, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"010011101", true,      L"Сдвиг арифметический правый двойной точности суммы РР и ПАЛУ"},    //44
    InstructionDescription{Operation::RSR, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"x10111101", true,      L"Сдвиг циклический правый двойной точности суммы РР и ПАЛУ"},       //45
    InstructionDescription{Operation::ASL, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"011011101", true,      L"Сдвиг арифметический левый двойной точности суммы РР и ПАЛУ"},     //46
    InstructionDescription{Operation::RSL, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"x11111101", true,      L"Сдвиг циклический левый двойной точности суммы РР и ПАЛУ"},        //47
    InstructionDescription{Operation::LSR, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"110011101", true,      L"Сдвиг логический правый двойной точности суммы РР и ПАЛУ"},        //48
    InstructionDescription{Operation::LSL, Argument::WR,  Argument::NONE,         Variable::WR_XWR, false, false,  L"111011101", true,      L"Сдвиг логический левый двойной точности суммы РР и ПАЛУ"}          //49
};
const CPUCommand::NanoinstructionTable CPUCommand::lookup_table(CPUCommand::instruction_set);

CPUCommand::InstructionDescriptionTable::InstructionDescriptionTable(std::initializer_list<InstructionDescription> array)
{
    int i = 0;

    for (auto iter = array.begin(); iter != array.end(); iter++, i++) {
        at(i) = *iter;
        at(i).bit_mask = 0;
        at(i).bit_value = 0;
        for (int j = 0; j < 9; j++) {
            if (at(i).bit_field[j] == L'0' || at(i).bit_field[j] == L'1') {
                at(i).bit_value |= (at(i).bit_field[j] == L'1' ? 1 : 0) << (8 - j);
                at(i).bit_mask |= 1 << (8 - j);
            }
        }
    }
}

CPUCommand::NanoinstructionTable::NanoinstructionTable(InstructionDescriptionTable &table)
{
    for (InstructionDescription &descr : table) {
        generateNanoinstruction(descr);
    }
}

static const CPUCommand::Nanoinstruction::Argument arg_regs[8] = {
    CPUCommand::Nanoinstruction::Argument::RF0,
    CPUCommand::Nanoinstruction::Argument::RF1,
    CPUCommand::Nanoinstruction::Argument::RF2,
    CPUCommand::Nanoinstruction::Argument::RF3,
    CPUCommand::Nanoinstruction::Argument::RF4,
    CPUCommand::Nanoinstruction::Argument::RF5,
    CPUCommand::Nanoinstruction::Argument::RF6,
    CPUCommand::Nanoinstruction::Argument::RF7,
};

static const CPUCommand::Nanoinstruction::Variable var_regs[8] = {
    CPUCommand::Nanoinstruction::Variable::RF0,
    CPUCommand::Nanoinstruction::Variable::RF1,
    CPUCommand::Nanoinstruction::Variable::RF2,
    CPUCommand::Nanoinstruction::Variable::RF3,
    CPUCommand::Nanoinstruction::Variable::RF4,
    CPUCommand::Nanoinstruction::Variable::RF5,
    CPUCommand::Nanoinstruction::Variable::RF6,
    CPUCommand::Nanoinstruction::Variable::RF7,
};

void CPUCommand::NanoinstructionTable::generateNanoinstruction(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.target == Variable::REG)
        reg = true;
    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;

    Nanoinstruction::Variable var = Nanoinstruction::Variable::NONE;
    Nanoinstruction::Argument arg1 = Nanoinstruction::Argument::NONE;
    Nanoinstruction::Argument arg2 = Nanoinstruction::Argument::NONE;

    Nanoinstruction::Operation op;
    switch (descr.operation) {
    case Operation::SET: op = Nanoinstruction::Operation::SET; break;
    case Operation::SUM: op = Nanoinstruction::Operation::SUM; break;
    case Operation::LSL: op = Nanoinstruction::Operation::LSL; break;
    case Operation::LSR: op = Nanoinstruction::Operation::LSR; break;
    case Operation::ASL: op = Nanoinstruction::Operation::ASL; break;
    case Operation::ASR: op = Nanoinstruction::Operation::ASR; break;
    case Operation::RSL: op = Nanoinstruction::Operation::RSL; break;
    case Operation::RSR: op = Nanoinstruction::Operation::RSR; break;
    default:;
    }

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::REG: var = var_regs[r]; break;
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
        case Variable::XWR: var = Nanoinstruction::Variable::XWR; break;
        case Variable::DO:  var = Nanoinstruction::Variable::DO; break;
        case Variable::WR_XWR: var = Nanoinstruction::Variable::WR_XWR; break;
        }

        switch (descr.arg1) {
        case Argument::NONE: arg1 = Nanoinstruction::Argument::NONE; break;
        case Argument::REG:  arg1 = arg_regs[r]; break;
        case Argument::WR:   arg1 = Nanoinstruction::Argument::WR; break;
        case Argument::XWR:  arg1 = Nanoinstruction::Argument::XWR; break;
        case Argument::DI:   arg1 = Nanoinstruction::Argument::DI; break;
        }

        switch (descr.arg2) {
        case Argument::NONE: arg2 = Nanoinstruction::Argument::NONE; break;
        case Argument::REG:  arg2 = arg_regs[r]; break;
        case Argument::WR:   arg2 = Nanoinstruction::Argument::WR; break;
        case Argument::XWR:  arg2 = Nanoinstruction::Argument::XWR; break;
        case Argument::DI:   arg2 = Nanoinstruction::Argument::DI; break;
        }

        unsigned instruction_index = 0;

        switch (descr.operation) {
        case Operation::ALU:
            for (int i = 0; i < 16; i++) {
                unsigned instruction_index = descr.bit_value | (i << 5) | (reg ? (r & 7) : 0);
                at(instruction_index).wr_to_da = descr.wr_to_da;
                switch (i) {
                case 0: /* V := !C */
                    at(instruction_index).operation = Nanoinstruction::Operation::SET_NC;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                case 1: /* V := B - A - 1 + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg2;
                    at(instruction_index).arg2 = arg1;
                    at(instruction_index).inv_arg2 = true;
                    break;
                case 2: /* V := A - B - 1 + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    at(instruction_index).inv_arg2 = true;
                    break;
                case 3: /* V := A + B + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                case 4: /* V := B + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg2;
                    at(instruction_index).inv_arg1 = false;
                    break;
                case 5: /* V := !B + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg2;
                    at(instruction_index).inv_arg1 = true;
                    break;
                case 6: /* V := A + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).inv_arg1 = false;
                    break;
                case 7: /* V := !A + C */
                    at(instruction_index).operation = Nanoinstruction::Operation::ADD;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).inv_arg1 = true;
                    break;
                case 8: /* V := A and B */
                    at(instruction_index).operation = Nanoinstruction::Operation::AND;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                case 9: /* V := A xor B */
                    at(instruction_index).operation = Nanoinstruction::Operation::XOR;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                case 10: /* V := !(A xor B) */
                    at(instruction_index).operation = Nanoinstruction::Operation::NXOR;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                case 11: /* V := !A and B */
                    at(instruction_index).operation = Nanoinstruction::Operation::AND;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    at(instruction_index).inv_arg1 = true;
                    break;
                case 12: /* V := A and !B */
                    at(instruction_index).operation = Nanoinstruction::Operation::AND;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    at(instruction_index).inv_arg2 = true;
                    break;
                case 13: /* V := A or !B */
                    at(instruction_index).operation = Nanoinstruction::Operation::OR;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    at(instruction_index).inv_arg2 = true;
                    break;
                case 14: /* V := !A or B */
                    at(instruction_index).operation = Nanoinstruction::Operation::OR;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    at(instruction_index).inv_arg1 = true;
                    break;
                case 15: /* V := A or B */
                    at(instruction_index).operation = Nanoinstruction::Operation::OR;
                    at(instruction_index).target = var;
                    at(instruction_index).arg1 = arg1;
                    at(instruction_index).arg2 = arg2;
                    break;
                }
            }
            break;
        case Operation::SUM:
        case Operation::SET:
        case Operation::LSR:
        case Operation::LSL:
        case Operation::ASL:
        case Operation::ASR:
        case Operation::RSL:
        case Operation::RSR:
            instruction_index = descr.bit_value | (reg ? (r & 7) : 0);
            at(instruction_index).wr_to_da = descr.wr_to_da;
            at(instruction_index).operation = op;
            at(instruction_index).target = var;
            at(instruction_index).arg1 = arg1;
            at(instruction_index).arg2 = arg2;
            at(instruction_index).inv_arg1 = descr.inv_arg1;
            at(instruction_index).inv_arg2 = descr.inv_arg2;
            break;
        }
    }
}

std::string CPUCommand::mnemonics(unsigned command, bool formatRF, bool formatOp)
{
    using NI = CPUCommand::Nanoinstruction;
    using OP = NI::Operation;
    using VAR = NI::Variable;
    using ARG = NI::Argument;
    const NI &instruction = CPUCommand::lookup_table[command];

    bool alu = false;
    switch (instruction.operation) {
    case OP::AND:
    case OP::OR:
    case OP::XOR:
    case OP::NXOR:
    case OP::SET:
    case OP::ADD:
    case OP::SET_NC:
        alu = true;
        break;
    default:;
    }

    std::string result;
    if (instruction.operation == OP::NOP)
        return "???";

    std::string carry_str = "П";

    std::string var = NI::variableToString(instruction.target, formatRF);
    std::string arg1 = NI::argumentToString(instruction.arg1, formatRF);
    std::string arg2 = NI::argumentToString(instruction.arg2, formatRF);

    result = var + " := ";
    switch (instruction.operation) {
    case OP::LSL: result += "СЛЛ("; break;
    case OP::LSR: result += "СЛП("; break;
    case OP::ASL: result += "САЛ("; break;
    case OP::ASR: result += "САП("; break;
    case OP::RSL: result += "СЦЛ("; break;
    case OP::RSR: result += "СЦП("; break;
    case OP::NXOR: result += "!("; break;
    default:;
    }

    if (instruction.arg1 != ARG::NONE) {
        if (!formatOp || (formatOp && instruction.operation != OP::SET_NC)) {
            if (instruction.inv_arg1)
                result += "!";
            result += arg1;
        }

        if (instruction.arg2 != ARG::NONE) {
            if (alu && !formatOp) {
                result += " н ";
            }
            else {
                switch (instruction.operation) {
                case OP::AND: result += " and "; break;
                case OP::OR: result += " or "; break;
                case OP::XOR: case OP::NXOR:
                    result += " xor "; break;
                default:;
                }

                if (instruction.inv_arg2) {
                    switch (instruction.operation) {
                    case OP::ADD: case OP::SUM:
                    case OP::LSL: case OP::LSR:
                    case OP::ASL: case OP::ASR:
                    case OP::RSL: case OP::RSR:
                        result += " - "; break;
                    default:
                        result += "!"; break;
                    }
                }
                else {
                    switch (instruction.operation) {
                    case OP::ADD: case OP::SUM:
                    case OP::LSL: case OP::LSR:
                    case OP::ASL: case OP::ASR:
                    case OP::RSL: case OP::RSR:
                        result += " + "; break;
                    default:;
                    }
                }
            }

            if (!formatOp || (formatOp && instruction.operation != OP::SET_NC))
                result += arg2;
            if (!alu || formatOp) {
                switch (instruction.operation) {
                case OP::ADD: case OP::SUM:
                case OP::LSL: case OP::LSR:
                case OP::ASL: case OP::ASR:
                case OP::RSL: case OP::RSR:
                    if (instruction.inv_arg2)
                        result += " - 1";
                    break;
                default:;
                }
            }
        }

        if (!alu || formatOp) {
            switch (instruction.operation) {
            case OP::ADD: case OP::SUM:
            case OP::LSL: case OP::LSR:
            case OP::ASL: case OP::ASR:
            case OP::RSL: case OP::RSR:
                result += " + " + carry_str;
                break;
            default:;
            }
        }
    }

    if (!alu || formatOp) {
        switch (instruction.operation) {
        case OP::LSL:
        case OP::LSR:
        case OP::ASL:
        case OP::ASR:
        case OP::RSL:
        case OP::RSR:
            if (instruction.target == VAR::WR_XWR)
                result += ", РРР";
            [[fallthrough]];
        case OP::NXOR: result += ")"; break;
        case OP::SET_NC: result += "!П"; break;
        default:;
        }
    }

    return result;
}

std::string CPUCommand::fieldRepresentation(int index, CodeWord value, RepresentationType type) const
{
    if (index > 1 || index < 0)
        throw std::out_of_range("field index is out of range");

    switch (type) {
    case RepresentationType::Default:
    case RepresentationType::Mnemonic:
        return mnemonics(value);
    case RepresentationType::Decimal:
        return std::to_string(value);
    case RepresentationType::Hexadecimal:
        return fmt::format("{1:0{0}x}", (width() + 3)/4, value);
    case RepresentationType::Binary:
        return fmt::format("{1:0{0}b}", width(), value);
    }

    throw std::logic_error("invalid type");
}

std::shared_ptr<CommandTree> CPUCommand::commandTree() const
{
    using OP = CPUCommand::InstructionDescription::Operation;
    using ARG = CPUCommand::InstructionDescription::Argument;
    using VAR = CPUCommand::InstructionDescription::Variable;
    using InstructionDescription = CPUCommand::InstructionDescription;

    std::shared_ptr<CommandTree> commandTree(new CommandTree("БМП", objectId()));
    CommandTree::Node *root = commandTree->root();

    for (InstructionDescription &descr : CPUCommand::instruction_set) {
        std::string title = CPUCommand::mnemonics(descr.bit_value, false, false);
        bool reg = (descr.arg1 == ARG::REG) || (descr.arg2 == ARG::REG) || (descr.target == VAR::REG);
        bool alu = (descr.operation == OP::ALU);

        if (alu) {
            std::unique_ptr<CommandTree::Node> alu_group_node(new CommandTree::Group(title, objectId(), root));

            for (int i = 0; i < 16; i++) {
                unsigned opcode = descr.bit_value | (i << 5);
                title = CPUCommand::mnemonics(opcode, false);
                if ((i == 0 || i == 4 || i == 5) && descr.target != VAR::REG) {
                    std::unique_ptr<CommandTree::Node> alu_op_node(new CommandTree::Leaf(title, opcode, objectId(), alu_group_node.get()));
                    alu_group_node->addChild(std::move(alu_op_node));
                }
                else if (reg) {
                    std::unique_ptr<CommandTree::Node> alu_op_group_node(new CommandTree::Group(title, objectId(), alu_group_node.get()));

                    for (int r = 0; r < 8; r++) {
                        unsigned opcode_reg = opcode | r;
                        title = CPUCommand::mnemonics(opcode_reg);

                        std::unique_ptr<CommandTree::Node> alu_op_node(new CommandTree::Leaf(title, opcode_reg, objectId(), alu_op_group_node.get()));
                        alu_op_group_node->addChild(std::move(alu_op_node));
                    }

                    alu_group_node->addChild(std::move(alu_op_group_node));
                }
                else {
                    std::unique_ptr<CommandTree::Node> alu_op_node(new CommandTree::Leaf(title, opcode, objectId(), alu_group_node.get()));
                    alu_group_node->addChild(std::move(alu_op_node));
                }
            }

            root->addChild(std::move(alu_group_node));
        }
        else if (reg) { // !alu && reg
            unsigned opcode = descr.bit_value;
            title = CPUCommand::mnemonics(opcode, false);
            if (reg) {
                std::unique_ptr<CommandTree::Node> op_group_node(new CommandTree::Group(title, objectId(), root));

                for (int r = 0; r < 8; r++) {
                    unsigned opcode_reg = opcode | r;
                    title = CPUCommand::mnemonics(opcode_reg);

                    std::unique_ptr<CommandTree::Node> op_node(new CommandTree::Leaf(title, opcode_reg, objectId(), op_group_node.get()));
                    op_group_node->addChild(std::move(op_node));
                }

                root->addChild(std::move(op_group_node));
            }
        }
        else { // !alu && !reg
            std::unique_ptr<CommandTree::Node> op_node(new CommandTree::Leaf(title, descr.bit_value, objectId(), root));
            root->addChild(std::move(op_node));
        }
    }

    return commandTree;
}
