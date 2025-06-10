#include "cpucommand.h"

using Operation = CPUCommand::InstructionDescription::Operation;
using Argument = CPUCommand::InstructionDescription::Argument;
using Variable = CPUCommand::InstructionDescription::Variable;
using InstructionDescription = CPUCommand::InstructionDescription;

CPUCommand::InstructionDescriptionTable CPUCommand::instruction_set = {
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

CPUCommand::NanoinstructionTable::NanoinstructionTable(InstructionDescriptionTable &table)
{
    for (InstructionDescription &descr : table) {
        descr.bit_mask = 0;
        descr.bit_value = 0;
        for (int j = 0; j < 9; j++) {
            if (descr.bit_field[j] == L'0' || descr.bit_field[j] == L'1') {
                descr.bit_value |= (descr.bit_field[j] == L'1' ? 1 : 0) << (8 - j);
                descr.bit_mask |= 1 << (8 - j);
            }
        }

        switch (descr.operation) {
        case Operation::ALU:
            alu(descr);
            break;
        case Operation::SUM:
            sum(descr);
            break;
        case Operation::SET:
            set(descr);
            break;
        case Operation::LSL:
            lsl(descr);
            break;
        case Operation::LSR:
            lsr(descr);
            break;
        case Operation::ASL:
            asl(descr);
            break;
        case Operation::ASR:
            asr(descr);
            break;
        case Operation::RSL:
            rsl(descr);
            break;
        case Operation::RSR:
            rsr(descr);
            break;
        }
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

void CPUCommand::NanoinstructionTable::alu(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.target == Variable::REG)
        reg = true;
    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;

    Nanoinstruction::Variable var;
    Nanoinstruction::Argument arg1, arg2;

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::REG: var = var_regs[r]; break;
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
        case Variable::XWR: var = Nanoinstruction::Variable::XWR; break;
        case Variable::DO:  var = Nanoinstruction::Variable::DO; break;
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

        for (int i = 0; i < 16; i++) {
            unsigned instruction_index = descr.bit_value | (i << 5) | (reg ? (r & 7) : 0);
            at(instruction_index).wr_to_da = descr.wr_to_da;
            switch (i) {
            case 0: /* V := !C */
                at(instruction_index).operation = Nanoinstruction::Operation::SET_NC;
                at(instruction_index).target = var;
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
    }
}

void CPUCommand::NanoinstructionTable::sum(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.target == Variable::REG)
        reg = true;
    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;


    Nanoinstruction::Variable var;
    Nanoinstruction::Argument arg1, arg2;

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::REG: var = var_regs[r]; break;
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
        case Variable::XWR: var = Nanoinstruction::Variable::XWR; break;
        case Variable::DO:  var = Nanoinstruction::Variable::DO; break;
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

        unsigned instruction_index = descr.bit_value | (reg ? (r & 7) : 0);
        at(instruction_index).wr_to_da = descr.wr_to_da;
        at(instruction_index).operation = Nanoinstruction::Operation::SUM;
        at(instruction_index).target = var;
        at(instruction_index).arg1 = arg1;
        at(instruction_index).arg2 = arg2;
    }
}

void CPUCommand::NanoinstructionTable::set(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.target == Variable::REG)
        reg = true;
    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;

    Nanoinstruction::Variable var;
    Nanoinstruction::Argument arg1, arg2;

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::REG: var = var_regs[r]; break;
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
        case Variable::XWR: var = Nanoinstruction::Variable::XWR; break;
        case Variable::DO:  var = Nanoinstruction::Variable::DO; break;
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

        unsigned instruction_index = descr.bit_value | (reg ? (r & 7) : 0);
        at(instruction_index).wr_to_da = descr.wr_to_da;
        at(instruction_index).operation = Nanoinstruction::Operation::SET;
        at(instruction_index).target = var;
        at(instruction_index).arg1 = arg1;
        at(instruction_index).arg2 = arg2;
    }
}

void CPUCommand::NanoinstructionTable::lsl(InstructionDescription &descr)
{
    unsigned instruction_index = descr.bit_value;
    at(instruction_index).wr_to_da = descr.wr_to_da;

    if (descr.target == Variable::WR)
        at(instruction_index).target = Nanoinstruction::Variable::WR;
    else if (descr.target == Variable::WR_XWR)
        at(instruction_index).target = Nanoinstruction::Variable::WR_XWR;

    at(instruction_index).operation = Nanoinstruction::Operation::LSL;
    at(instruction_index).arg1 = Nanoinstruction::Argument::WR;
}

void CPUCommand::NanoinstructionTable::lsr(InstructionDescription &descr)
{
    unsigned instruction_index = descr.bit_value;
    at(instruction_index).wr_to_da = descr.wr_to_da;

    if (descr.target == Variable::WR)
        at(instruction_index).target = Nanoinstruction::Variable::WR;
    else if (descr.target == Variable::WR_XWR)
        at(instruction_index).target = Nanoinstruction::Variable::WR_XWR;

    at(instruction_index).operation = Nanoinstruction::Operation::LSR;
    at(instruction_index).arg1 = Nanoinstruction::Argument::WR;
}

void CPUCommand::NanoinstructionTable::asl(InstructionDescription &descr)
{
    unsigned instruction_index = descr.bit_value;
    at(instruction_index).wr_to_da = descr.wr_to_da;

    if (descr.target == Variable::WR)
        at(instruction_index).target = Nanoinstruction::Variable::WR;
    else if (descr.target == Variable::WR_XWR)
        at(instruction_index).target = Nanoinstruction::Variable::WR_XWR;

    at(instruction_index).operation = Nanoinstruction::Operation::ASL;
    at(instruction_index).arg1 = Nanoinstruction::Argument::WR;
}

void CPUCommand::NanoinstructionTable::asr(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;

    Nanoinstruction::Variable var;
    Nanoinstruction::Argument arg1, arg2;

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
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

        unsigned instruction_index = descr.bit_value | (reg ? (r & 7) : 0);
        at(instruction_index).wr_to_da = descr.wr_to_da;
        at(instruction_index).operation = Nanoinstruction::Operation::ASR;
        at(instruction_index).target = var;
        at(instruction_index).arg1 = arg1;
        at(instruction_index).arg2 = arg2;
        at(instruction_index).inv_arg1 = descr.inv_arg1;
        at(instruction_index).inv_arg2 = descr.inv_arg2;
    }
}

void CPUCommand::NanoinstructionTable::rsl(InstructionDescription &descr)
{
    bool reg = false;

    if (descr.arg1 == Argument::REG)
        reg = true;
    if (descr.arg2 == Argument::REG)
        reg = true;

    Nanoinstruction::Variable var;
    Nanoinstruction::Argument arg1, arg2;

    for (int r = 0; r < (reg?8:1); r++) {
        switch (descr.target) {
        case Variable::WR:  var = Nanoinstruction::Variable::WR; break;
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

        unsigned instruction_index = descr.bit_value | (reg ? (r & 7) : 0);
        at(instruction_index).wr_to_da = descr.wr_to_da;
        at(instruction_index).operation = Nanoinstruction::Operation::RSL;
        at(instruction_index).target = var;
        at(instruction_index).arg1 = arg1;
        at(instruction_index).arg2 = arg2;
        at(instruction_index).inv_arg1 = descr.inv_arg1;
        at(instruction_index).inv_arg2 = descr.inv_arg2;
    }
}

void CPUCommand::NanoinstructionTable::rsr(InstructionDescription &descr)
{
    unsigned instruction_index = descr.bit_value;
    at(instruction_index).wr_to_da = descr.wr_to_da;

    if (descr.target == Variable::WR)
        at(instruction_index).target = Nanoinstruction::Variable::WR;
    else if (descr.target == Variable::WR_XWR)
        at(instruction_index).target = Nanoinstruction::Variable::WR_XWR;

    at(instruction_index).operation = Nanoinstruction::Operation::RSR;
    at(instruction_index).arg1 = Nanoinstruction::Argument::WR;
}

std::string CPUMnemonicsCommandField::mnemonics(unsigned command, bool formatCarry, bool carry, bool formatRF, bool formatOp)
{
    using NI = CPUCommand::Nanoinstruction;
    using OP = NI::Operation;
    using VAR = NI::Variable;
    using ARG = NI::Argument;
    const NI &instruction = CPUCommand::lookup_table[command];

    bool alu = false;
    switch (instruction.operation) {
    case OP::AND:
        alu = true;
        break;
    case OP::ADD:
    case OP::OR:
    case OP::XOR:
    case OP::NXOR:
        alu = true;
    case OP::SET:
        formatCarry = false;
        break;
    }

    std::string result;
    if (instruction.operation == OP::NOP)
        return "???";

    std::string vars[] = {"", "РОН0", "РОН1", "РОН2",
                           "РОН3", "РОН4", "РОН5", "РОН6",
                           "РОН7", "РР", "РРР", "ШИНвых",
                          "(РР,РРР)"};
    std::string args[] = {"", "РОН0", "РОН1", "РОН2",
                          "РОН3", "РОН4", "РОН5", "РОН6",
                          "РОН7", "РР", "РРР", "ШИНвх"};
    std::string carry_str = "П";

    std::string var = vars[static_cast<int>(instruction.target)];
    std::string arg1 = args[static_cast<int>(instruction.arg1)];
    std::string arg2 = args[static_cast<int>(instruction.arg2)];

    if (!formatRF) {
        if (instruction.arg1 == ARG::RF0
            || instruction.arg1 == ARG::RF1
            || instruction.arg1 == ARG::RF2
            || instruction.arg1 == ARG::RF3
            || instruction.arg1 == ARG::RF4
            || instruction.arg1 == ARG::RF5
            || instruction.arg1 == ARG::RF6
            || instruction.arg1 == ARG::RF7)
            arg1 = "РОН";
        if (instruction.arg2 == ARG::RF0
            || instruction.arg2 == ARG::RF1
            || instruction.arg2 == ARG::RF2
            || instruction.arg2 == ARG::RF3
            || instruction.arg2 == ARG::RF4
            || instruction.arg2 == ARG::RF5
            || instruction.arg2 == ARG::RF6
            || instruction.arg2 == ARG::RF7)
            arg2 = "РОН";
        if (instruction.target == VAR::RF0
            || instruction.target == VAR::RF1
            || instruction.target == VAR::RF2
            || instruction.target == VAR::RF3
            || instruction.target == VAR::RF4
            || instruction.target == VAR::RF5
            || instruction.target == VAR::RF6
            || instruction.target == VAR::RF7)
            var = "РОН";
    }

    result = var + " := ";
    switch (instruction.operation) {
    case OP::LSL: result += "СЛЛ("; break;
    case OP::LSR: result += "СЛП("; break;
    case OP::ASL: result += "САЛ("; break;
    case OP::ASR: result += "САП("; break;
    case OP::RSL: result += "СЦЛ("; break;
    case OP::RSR: result += "СЦП("; break;
    case OP::NXOR: result += "!("; break;
    case OP::SET_NC: result += "!П"; break;
    }

    if (instruction.arg1 != ARG::NONE) {
        if (instruction.inv_arg1)
            result += "!";
        result += arg1;

        if (instruction.arg2 != ARG::NONE) {
            if (alu && !formatOp) {
                result += " н ";
            }
            else {
                switch (instruction.operation) {
                case OP::SUM: result += " + "; break;
                case OP::AND: result += " and "; break;
                case OP::OR: result += " or "; break;
                case OP::XOR: case OP::NXOR:
                    result += " xor "; break;
                }

                if (instruction.inv_arg2) {
                    switch (instruction.operation) {
                    case OP::AND:
                    case OP::OR:
                    case OP::XOR:
                    case OP::NXOR:
                        result += "!"; break;
                    case OP::ADD: case OP::SUM:
                    case OP::LSL: case OP::LSR:
                    case OP::ASL: case OP::ASR:
                    case OP::RSL: case OP::RSR:
                        result += " - "; break;
                    }
                }
                else {
                    switch (instruction.operation) {
                    case OP::ADD: case OP::SUM:
                    case OP::LSL: case OP::LSR:
                    case OP::ASL: case OP::ASR:
                    case OP::RSL: case OP::RSR:
                        result += " + "; break;
                    }
                }
            }

            result += arg2;
            if (!alu || formatOp) {
                switch (instruction.operation) {
                case OP::ADD: case OP::SUM:
                case OP::LSL: case OP::LSR:
                case OP::ASL: case OP::ASR:
                case OP::RSL: case OP::RSR:
                    if (instruction.inv_arg2)
                        result += " - 1";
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
        case OP::NXOR: result += ")"; break;
        }

        if (formatCarry) {
            result += carry ? " (П=1)" : " (П=0)";
        }
    }

    return result;
}

std::string CPUMnemonicsCommandField::representation() const
{
    unsigned opcode = value() & 0x1FF;
    bool carry = (value() & 0x200) != 0;
    return mnemonics(opcode, true, carry);
}

CPUCommand::CPUCommand()
{
    m_fields[0] = std::shared_ptr<CommandField>(new BooleanCommandField("ВхПАЛУ", 0));
    m_fields[1] = std::shared_ptr<CommandField>(new CPUMnemonicsCommandField("МИ БМП", 136));
}

std::uint64_t CPUCommand::commandWord() const
{
    return (m_fields[0]->value()) << 9 | (m_fields[1]->value() & 0x1FF);
}
