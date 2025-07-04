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

#include "mpccommand.h"

#include <QString>

using Nanoinstruction = MPCCommand::Nanoinstruction;
using OP = Nanoinstruction::Operation;

const std::array<Nanoinstruction, 32> MPCCommand::lookup_table {
    Nanoinstruction{OP::ADM, 0,    0x3303, true},  // 00000
    Nanoinstruction{OP::ADM, 8,    0x3303, true},  // 00001
    Nanoinstruction{OP::ADM, 16,   0x3303, true},  // 00010
    Nanoinstruction{OP::ADM, 24,   0x3303, true},  // 00011
    Nanoinstruction{OP::ADM, 32,   0x3303, true},  // 00100
    Nanoinstruction{OP::ADM, 40,   0x3303, true},  // 00101
    Nanoinstruction{OP::ADM, 48,   0x3303, true},  // 00110
    Nanoinstruction{OP::ADM, 56,   0x3303, true},  // 00111

    Nanoinstruction{OP::ADS, 0,    0x3303, true},  // 01000
    Nanoinstruction{OP::ADS, 8,    0x3303, true},  // 01001
    Nanoinstruction{OP::ADS, 16,   0x3303, true},  // 01010
    Nanoinstruction{OP::ADS, 24,   0x3303, true},  // 01011
    Nanoinstruction{OP::ADS, 32,   0x3303, true},  // 01100
    Nanoinstruction{OP::ADS, 40,   0x3303, true},  // 01101
    Nanoinstruction{OP::ADS, 48,   0x3303, true},  // 01110
    Nanoinstruction{OP::ADS, 56,   0x3303, true},  // 01111

    Nanoinstruction{OP::ATR, 0,    0x3383, true},  // 10000
    Nanoinstruction{OP::ATR, 8,    0x3383, true},  // 10001
    Nanoinstruction{OP::ATR, 16,   0x3383, true},  // 10010
    Nanoinstruction{OP::ATR, 24,   0x3383, true},  // 10011

    Nanoinstruction{OP::ATM, 0,    0x33C3, true},  // 10100
    Nanoinstruction{OP::ATM, 8,    0x33C3, true},  // 10101

    Nanoinstruction{OP::ATS, 0,    0x33C3, true},  // 10110
    Nanoinstruction{OP::ATS, 8,    0x33C3, true},  // 10111

    Nanoinstruction{OP::PT,  0,    0x33C3, false}, // 11000
    Nanoinstruction{OP::PT,  8,    0x33C3, false}, // 11001

    Nanoinstruction{OP::APS, 0,    0x33E3, true},  // 11010
    Nanoinstruction{OP::OUT, 0,    0x33E3, false}, // 11011
    Nanoinstruction{OP::PTR, 0,    0x33E3, false}, // 11100
    Nanoinstruction{OP::AB,  0,    0x33E3, true},  // 11101
    Nanoinstruction{OP::MPS, 0,    0x33E3, true},  // 11110
    Nanoinstruction{OP::IN,  0,    0x33E3, false}, // 11111
};

CodeWord MPCCommand::value(const std::vector<CodeWord> &fieldValues) const
{
    std::uint64_t result;
    int F, A;

    std::uint64_t opcode = 0, arg = 0;
    if (fieldValues.size() >= 1)
        opcode = fieldValues[0];
    if (fieldValues.size() >= 2)
        arg = fieldValues[1];

    F = (opcode >> F_FIELD_SHIFT) & F_FIELD_MASK;
    A = arg & 0x3FF;

    int op = (opcode >> 5) & 31;
    Nanoinstruction instr = lookup_table[op];

    switch (F) {
    case 0: // режим РКС
    case 3: // режим РКМ
        arg = arg & ((~instr.mask) >> 2) & 0x3FF;
        result = opcode | ((arg << A_FIELD_SHIFT));
        break;
    case 1: // режим ПА
        result = opcode | ((arg & A_FIELD_MASK) << A_FIELD_SHIFT);
        break;
    case 2: // режим Сч
        result = opcode & ~(A_FIELD_MASK << A_FIELD_SHIFT);
        break;
    }

    return result;
}

std::vector<CodeWord> MPCCommand::fieldValues(CodeWord value) const
{
    int F, A;

    F = (value >> F_FIELD_SHIFT) & F_FIELD_MASK;
    A = (value >> A_FIELD_SHIFT) & A_FIELD_MASK;

    int op = (value >> 5) & 31;
    Nanoinstruction instr = lookup_table[op];

    std::vector<CodeWord> result;
    switch (F) {
    case 0: // режим РКС
    case 3: // режим РКМ
        result.push_back((value & instr.mask) & 0x3FFF);
        result.push_back(A & ((~instr.mask) >> 2) & 0x3FF);
        break;
    case 1: // режим ПА
        result.push_back(value & 0x3003);
        result.push_back(A);
        break;
    case 2: // режим Сч
        result.push_back(value & 0x3003);
        result.push_back(0);
        break;
    }

    return result;
}

std::string MPCCommand::mnemonics(unsigned int value)
{
    static const std::string r_modes[4] = {"", "РК := ШД, ", "ШД7-0 := РКМ, ", "ШД15-8 := РКМ, "};
    int F, A, R;

    F = (value >> F_FIELD_SHIFT) & F_FIELD_MASK;
    A = (value >> A_FIELD_SHIFT) & A_FIELD_MASK;
    R = (value) & R_FIELD_MASK;

    int cmd = (A >> 3) & 31;
    Nanoinstruction instr = MPCCommand::lookup_table[cmd];

    std::string op_name = Nanoinstruction::operationToString(instr.command);
    std::string result = r_modes[R];
    switch (F) {
    case 3: // режим РКМ
        result += op_name;
        if (instr.uses_register)
            result += " РКМ";
        break;
    case 0: // режим РКС
        result += op_name;
        if (instr.uses_register)
            result += " РКС";
        break;
    case 1: // режим ПА
        result += "ПА";
        break;
    case 2:
        result += "Сч";
        break;
    }

    return result;
}

std::string MPCCommand::fieldRepresentation(int index, CodeWord value, RepresentationType type) const
{
    if (index > fieldCount() || index < 0)
        throw std::out_of_range("field index is out of range");

    if (type == RepresentationType::Default) {
        if (index == 0) type = RepresentationType::Mnemonic;
        else type = RepresentationType::Decimal;
    }

    switch (type) {
    case RepresentationType::Mnemonic:
        switch (index) {
        case 0: return mnemonics(value);
        case 1: return std::to_string(value);
        }
        break;
    case RepresentationType::Binary:
        switch (index) {
        case 0: return QString("%1").arg(value, width(), 2, QChar('0')).toStdString();
        case 1: return QString("%1").arg(value, 10, 2, QChar('0')).toStdString();
        }
    case RepresentationType::Decimal:
        return std::to_string(value);
    case RepresentationType::Hexadecimal:
        switch (index) {
        case 0: return QString("%1").arg(value, 4, 16, QChar('0')).toStdString();
        case 1: return QString("%1").arg(value, 3, 16, QChar('0')).toStdString();
        }
    default:;
    }

    return "";
}

std::shared_ptr<CommandTree> MPCCommand::commandTree() const
{
    using NI = Nanoinstruction;
    using OP = Nanoinstruction::Operation;
    std::shared_ptr<CommandTree> result(new CommandTree("БМУ", objectId()));
    CommandTree::Node *root = result->root();

    std::map<OP, int> ops{
        {OP::ADM, 0x0000},
        {OP::ADS, 0x0100},
        {OP::ATR, 0x0200},
        {OP::ATM, 0x0280},
        {OP::ATS, 0x02C0},
        {OP::PT,  0x0300},
        {OP::APS, 0x0340},
        {OP::OUT, 0x0360},
        {OP::PTR, 0x0380},
        {OP::AB,  0x03A0},
        {OP::MPS, 0x03C0},
        {OP::IN,  0x03E0}
    };

    int F, A, R;

    // Группа Сч
    std::unique_ptr<CommandTree::Node> CNT_group(new CommandTree::Group("Сч", objectId(), root));
    F = 2;
    for (int R = 0; R < 4; R++) {
        unsigned opcode = (F << 12) | R;
        std::string title = mnemonics(opcode);
        std::unique_ptr<CommandTree::Node> count_cmd(new CommandTree::Leaf(title, opcode,  objectId(), CNT_group.get()));
        CNT_group->addChild(std::move(count_cmd));
    }
    root->addChild(std::move(CNT_group));

    // Группа ПА
    std::unique_ptr<CommandTree::Node> FA_group(new CommandTree::Group("ПА", objectId(), root));
    F = 1;
    for (int R = 0; R < 4; R++) {
        unsigned opcode = (F << 12) | R;
        std::string title = mnemonics(opcode);
        std::unique_ptr<CommandTree::Node> FA_cmd(new CommandTree::Leaf(title, opcode,  objectId(), FA_group.get()));
        FA_group->addChild(std::move(FA_cmd));
    }
    root->addChild(std::move(FA_group));

    // Группа РКМ
    std::unique_ptr<CommandTree::Node> RIL_group(new CommandTree::Group("РКМ", objectId(), root));
    F = 3;
    for (std::pair<OP, int> operation : ops) {
        std::unique_ptr<CommandTree::Node> cmd_group(new CommandTree::Group(NI::operationToString(operation.first), objectId(), RIL_group.get()));
        for (int R = 0; R < 4; R++) {
            unsigned opcode = (F << 12) | (operation.second) | R;
            std::string title = mnemonics(opcode);
            std::unique_ptr<CommandTree::Node> RIL_cmd(new CommandTree::Leaf(title, opcode, objectId(), cmd_group.get()));
            cmd_group->addChild(std::move(RIL_cmd));
        }
        RIL_group->addChild(std::move(cmd_group));
    }
    root->addChild(std::move(RIL_group));

    // Группа РКС
    std::unique_ptr<CommandTree::Node> RIH_group(new CommandTree::Group("РКС", objectId(), root));
    F = 0;
    for (std::pair<OP, int> operation : ops) {
        std::unique_ptr<CommandTree::Node> cmd_group(new CommandTree::Group(NI::operationToString(operation.first), objectId(), RIH_group.get()));
        for (int R = 0; R < 4; R++) {
            unsigned opcode = (F << 12) | (operation.second) | R;
            std::string title = mnemonics(opcode);
            std::unique_ptr<CommandTree::Node> RIH_cmd(new CommandTree::Leaf(title, opcode, objectId(), cmd_group.get()));
            cmd_group->addChild(std::move(RIH_cmd));
        }
        RIH_group->addChild(std::move(cmd_group));
    }
    root->addChild(std::move(RIH_group));

    return result;
}
