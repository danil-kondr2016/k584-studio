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

#ifndef READONLYMEMORY_H
#define READONLYMEMORY_H

#include <array>
#include <bitset>
#include <set>
#include <string>
#include <vector>

#include "codeword.h"
#include "fullmicrocodeworddecoder.h"
#include "objectid.h"

#include "data/instruction.h"

const int N_INSTRUCTIONS = 1024;

class ReadOnlyMemory
{
    using ObjID = ObjectID::ObjectID;
    
    std::array<CodeWord, N_INSTRUCTIONS> m_microcode;
    std::array<std::string, N_INSTRUCTIONS> m_comments;
    std::bitset<N_INSTRUCTIONS> m_breakPoints;
public:
    CodeWord microcodeWord(int address) const;
    std::string comment(int address) const;
    bool breakpoint(int address) const;

    int commentedWordsCount() const;
    int breakpointsCount() const;

    void setMicrocodeWord(int address, CodeWord word);
    void setComment(int address, std::string comment);
    void setBreakpoint(int address, bool breakpoint=true);
    void clearCode(CodeWord defaultCodeWord);

    CodeWord opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id) const;
    CodeWord opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield) const;
    void setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, CodeWord word);
    void setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield, CodeWord word);

    void cleanInstruction(int address, CodeWord defaultCodeWord);
    void deleteInstruction(int address, CodeWord defaultCodeWord);

    void cleanInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord);
    void deleteInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord);

    void replaceInstruction(int address, const Instruction &instruction);
    void insertInstruction(int address, const Instruction &instruction);

    void replaceInstructions(int address, const std::vector<Instruction> &instruction);
    void insertInstructions(int address, const std::vector<Instruction> &instruction);
};

#endif // READONLYMEMORY_H
