#include "mpccommand.h"

using Nanoinstruction = MPCCommand::Nanoinstruction;
using OP = Nanoinstruction::Operation;

const std::array<Nanoinstruction, 32> MPCCommand::lookup_table {
    Nanoinstruction{OP::ADM, 0,    0x33FF, true}, // 00000
    Nanoinstruction{OP::ADM, 8,    0x33FF, true}, // 00001
    Nanoinstruction{OP::ADM, 16,   0x33FF, true}, // 00010
    Nanoinstruction{OP::ADM, 24,   0x33FF, true}, // 00011
    Nanoinstruction{OP::ADM, 32,   0x33FF, true}, // 00100
    Nanoinstruction{OP::ADM, 40,   0x33FF, true}, // 00101
    Nanoinstruction{OP::ADM, 48,   0x33FF, true}, // 00110
    Nanoinstruction{OP::ADM, 56,   0x33FF, true}, // 00111

    Nanoinstruction{OP::ADS, 0,    0x33FF, true}, // 01000
    Nanoinstruction{OP::ADS, 8,    0x33FF, true}, // 01001
    Nanoinstruction{OP::ADS, 16,   0x33FF, true}, // 01010
    Nanoinstruction{OP::ADS, 24,   0x33FF, true}, // 01011
    Nanoinstruction{OP::ADS, 32,   0x33FF, true}, // 01100
    Nanoinstruction{OP::ADS, 40,   0x33FF, true}, // 01101
    Nanoinstruction{OP::ADS, 48,   0x33FF, true}, // 01110
    Nanoinstruction{OP::ADS, 56,   0x33FF, true}, // 01111

    Nanoinstruction{OP::ATR, 0,    0x31FF, true}, // 10000
    Nanoinstruction{OP::ATR, 8,    0x31FF, true}, // 10001
    Nanoinstruction{OP::ATR, 16,   0x31FF, true}, // 10010
    Nanoinstruction{OP::ATR, 24,   0x31FF, true}, // 10011

    Nanoinstruction{OP::ATM, 0,    0x30FF, true}, // 10100
    Nanoinstruction{OP::ATM, 8,    0x30FF, true}, // 10101

    Nanoinstruction{OP::ATS, 0,    0x30FF, true}, // 10110
    Nanoinstruction{OP::ATS, 8,    0x30FF, true}, // 10111

    Nanoinstruction{OP::PT,  0,    0x30FF, false}, // 11000
    Nanoinstruction{OP::PT,  8,    0x30FF, false}, // 11001

    Nanoinstruction{OP::APS, 0,    0x307F, true}, // 11010
    Nanoinstruction{OP::OUT, 0,    0x307F, false}, // 11011
    Nanoinstruction{OP::PTR, 0,    0x307F, false}, // 11100
    Nanoinstruction{OP::AB,  0,    0x307F, true}, // 11101
    Nanoinstruction{OP::MPS, 0,    0x307F, true}, // 11110
    Nanoinstruction{OP::IN,  0,    0x307F, false}, // 11111
};

std::uint64_t MPCCommand::value() const
{
    std::uint64_t result;
    int F, A;

    F = (m_opcode >> F_FIELD_SHIFT) & F_FIELD_MASK;
    A = (m_opcode >> A_FIELD_SHIFT) & A_FIELD_MASK;

    int op = (m_opcode >> 5) & 31;
    Nanoinstruction instr = lookup_table[op];

    switch (F) {
    case 0: // режим РКС
    case 3: // режим РКМ
        result = m_opcode | ((m_argument << A_FIELD_SHIFT) & instr.mask);
        break;
    case 1: // режим ПА
        result = m_opcode | ((m_argument & A_FIELD_MASK) << A_FIELD_SHIFT);
        break;
    case 2: // режим Сч
        result = m_opcode & ~(A_FIELD_MASK << A_FIELD_SHIFT);
        break;
    }

    return result;
}

void MPCCommand::setValue(std::uint64_t newValue)
{
    std::uint64_t cmd, arg;

    cmd = newValue & 0x3FFF;
    arg = (cmd >> A_FIELD_SHIFT) & A_FIELD_MASK;

    int F = (cmd >> F_FIELD_SHIFT) & F_FIELD_MASK;
    int op = (cmd >> 5) & 31;
    Nanoinstruction instr = lookup_table[op];

    switch (F) {
    case 0: // режим РКС
    case 3: // режим РКМ
        cmd &= (~instr.mask) & 0x3FFF;
        arg &= (instr.mask >> 2);
        break;
    case 1: // режим ПА
        cmd &= 0x3003;
        break;
    case 2: // режим Сч
        cmd &= 0x3003;
        arg = 0;
        break;
    }

    m_opcode = cmd;
    m_argument = arg;
}

void MPCCommand::setFieldValue(int index, std::uint64_t value)
{
    if (index > fieldCount() || index < 0)
        throw std::out_of_range("field index is out of range");

    switch (index) {
    case 0: {
        int F = (value >> F_FIELD_SHIFT) & F_FIELD_MASK;
        int op = (value >> 5) & 31;
        Nanoinstruction instr = lookup_table[op];

        switch (F) {
        case 0: case 3:
            value &= (~instr.mask) & 0x3FFF;
            break;
        case 1: case 2:
            value &= 0x3003;
            break;
        }

        m_opcode = value;

        break;
    };
    case 1: {
        int F = (m_opcode >> F_FIELD_SHIFT) & F_FIELD_MASK;
        int op = (m_opcode >> 5) & 31;
        Nanoinstruction instr = lookup_table[op];

        switch (F) {
        case 0: case 3:
            value &= (instr.mask >> 2) & 0x3FF;
            break;
        case 1:
            value &= 0x3FF;
            break;
        case 2:
            value = 0;
            break;
        }

        m_argument = value;

        break;
    };
    }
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

std::string MPCCommand::fieldRepresentation(int index) const
{
    if (index > fieldCount() || index < 0)
        throw std::out_of_range("field index is out of range");

    switch (index) {
    case 0: return mnemonics(m_opcode);
    case 1: return std::to_string(m_argument);
    }

    return "";
}

std::shared_ptr<CommandTree> MPCCommand::commandTree() const
{
    using NI = Nanoinstruction;
    using OP = Nanoinstruction::Operation;
    std::shared_ptr<CommandTree> result(new CommandTree("БМУ"));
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
    std::unique_ptr<CommandTree::Node> CNT_group(new CommandTree::Group("Сч", root));
    F = 2;
    for (int R = 0; R < 4; R++) {
        unsigned opcode = (F << 12) | R;
        std::string title = mnemonics(opcode);
        std::unique_ptr<CommandTree::Node> count_cmd(new CommandTree::Leaf(title, opcode, CNT_group.get()));
        CNT_group->addChild(std::move(count_cmd));
    }
    root->addChild(std::move(CNT_group));

    // Группа ПА
    std::unique_ptr<CommandTree::Node> FA_group(new CommandTree::Group("ПА", root));
    F = 1;
    for (int R = 0; R < 4; R++) {
        unsigned opcode = (F << 12) | R;
        std::string title = mnemonics(opcode);
        std::unique_ptr<CommandTree::Node> FA_cmd(new CommandTree::Leaf(title, opcode, FA_group.get()));
        FA_group->addChild(std::move(FA_cmd));
    }
    root->addChild(std::move(FA_group));

    // Группа РКМ
    std::unique_ptr<CommandTree::Node> RIL_group(new CommandTree::Group("РКМ", root));
    F = 3;
    for (std::pair<OP, int> operation : ops) {
        std::unique_ptr<CommandTree::Node> cmd_group(new CommandTree::Group(NI::operationToString(operation.first), RIL_group.get()));
        for (int R = 0; R < 4; R++) {
            unsigned opcode = (F << 12) | (operation.second) | R;
            std::string title = mnemonics(opcode);
            std::unique_ptr<CommandTree::Node> RIL_cmd(new CommandTree::Leaf(title, opcode, cmd_group.get()));
            cmd_group->addChild(std::move(RIL_cmd));
        }
        RIL_group->addChild(std::move(cmd_group));
    }
    root->addChild(std::move(RIL_group));

    // Группа РКС
    std::unique_ptr<CommandTree::Node> RIH_group(new CommandTree::Group("РКС", root));
    F = 0;
    for (std::pair<OP, int> operation : ops) {
        std::unique_ptr<CommandTree::Node> cmd_group(new CommandTree::Group(NI::operationToString(operation.first), RIH_group.get()));
        for (int R = 0; R < 4; R++) {
            unsigned opcode = (F << 12) | (operation.second) | R;
            std::string title = mnemonics(opcode);
            std::unique_ptr<CommandTree::Node> RIH_cmd(new CommandTree::Leaf(title, opcode, cmd_group.get()));
            cmd_group->addChild(std::move(RIH_cmd));
        }
        RIH_group->addChild(std::move(cmd_group));
    }
    root->addChild(std::move(RIH_group));

    return result;
}
