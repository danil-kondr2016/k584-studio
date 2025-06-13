#include "mpccommand.h"

using Nanoinstruction = MPCCommand::Nanoinstruction;
using OP = Nanoinstruction::Operation;

const std::array<Nanoinstruction, 32> MPCCommand::lookup_table {
    {OP::ADM, 0,    0x33FF}, // 00000
    {OP::ADM, 8,    0x33FF}, // 00001
    {OP::ADM, 16,   0x33FF}, // 00010
    {OP::ADM, 24,   0x33FF}, // 00011
    {OP::ADM, 32,   0x33FF}, // 00100
    {OP::ADM, 40,   0x33FF}, // 00101
    {OP::ADM, 48,   0x33FF}, // 00110
    {OP::ADM, 56,   0x33FF}, // 00111
    {OP::ADS, 0,    0x33FF}, // 01000
    {OP::ADS, 8,    0x33FF}, // 01001
    {OP::ADS, 16,   0x33FF}, // 01010
    {OP::ADS, 24,   0x33FF}, // 01011
    {OP::ADS, 32,   0x33FF}, // 01100
    {OP::ADS, 40,   0x33FF}, // 01101
    {OP::ADS, 48,   0x33FF}, // 01110
    {OP::ADS, 56,   0x33FF}, // 01111
    {OP::ATR, 0,    0x31FF}, // 10000
    {OP::ATR, 8,    0x31FF}, // 10001
    {OP::ATR, 16,   0x31FF}, // 10010
    {OP::ATR, 24,   0x31FF}, // 10011
    {OP::ATM, 0,    0x30FF}, // 10100
    {OP::ATM, 8,    0x30FF}, // 10101
    {OP::ATS, 0,    0x30FF}, // 10110
    {OP::ATS, 8,    0x30FF}, // 10111
    {OP::PT,  0,    0x30FF}, // 11000
    {OP::PT,  8,    0x30FF}, // 11001
    {OP::APS, 0,    0x307F}, // 11010
    {OP::OUT, 0,    0x307F}, // 11011
    {OP::PTR, 0,    0x307F}, // 11100
    {OP::AB,  0,    0x307F}, // 11101
    {OP::MPS, 0,    0x307F}, // 11110
    {OP::IN,  0,    0x307F}, // 11111
};

MPCCommand::MPCCommand() {}
