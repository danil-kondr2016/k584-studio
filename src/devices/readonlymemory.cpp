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

#include "readonlymemory.h"

#include <stdexcept>

/// Сокращение для ObjectID::ObjectID.
using ObjID = ObjectID::ObjectID;

CodeWord ReadOnlyMemory::microcodeWord(int address) const
{
    return m_microcode[address];
}

std::string ReadOnlyMemory::comment(int address) const
{
    return m_comments[address];
}

bool ReadOnlyMemory::breakpoint(int address) const
{
    if (address >= N_INSTRUCTIONS || address < 0)
        throw std::out_of_range("address is out of range [0;1023]");

    return m_breakPoints.test(address);
}

void ReadOnlyMemory::setMicrocodeWord(int address, CodeWord word)
{
    m_microcode[address] = word;
}

void ReadOnlyMemory::setComment(int address, std::string comment)
{
    m_comments[address] = comment;
}

void ReadOnlyMemory::setBreakpoint(int address, bool breakpoint)
{
    m_breakPoints.set(address, breakpoint);
}

void ReadOnlyMemory::clearCode(CodeWord defaultCodeWord)
{
    m_breakPoints.reset();

    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_comments[i].clear();
        m_microcode[i] = defaultCodeWord;
    }
}

int ReadOnlyMemory::commentedWordsCount() const
{
    int count = 0;

    for (int i = 0; i < N_INSTRUCTIONS; i++)
        if (!m_comments[i].empty())
            count++;

    return count;
}

int ReadOnlyMemory::breakpointsCount() const
{
    return m_breakPoints.count();
}

CodeWord ReadOnlyMemory::opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id) const
{
    auto values = decoder->decodeValues(m_microcode[address]);
    return values.at(id);
}

CodeWord ReadOnlyMemory::opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield) const
{
    auto dec = decoder->field(id).lock();
    auto values = decoder->decodeValues(m_microcode[address]);
    auto subValues = dec->fieldValues(values.at(id));

    return subValues.at(subfield);
}

void ReadOnlyMemory::setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, CodeWord word)
{
    auto values = decoder->decodeValues(m_microcode[address]);
    values[id] = word;
    m_microcode[address] = decoder->value(values);
}

void ReadOnlyMemory::setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield, CodeWord word)
{
    auto dec = decoder->field(id).lock();
    auto values = decoder->decodeValues(m_microcode[address]);
    auto subValues = dec->fieldValues(values.at(id));

    subValues[subfield] = word;
    values[id] = dec->value(subValues);
    m_microcode[address] = decoder->value(values);
}

void ReadOnlyMemory::cleanInstruction(int address, CodeWord defaultCodeWord)
{
    m_microcode[address] = defaultCodeWord;
    m_comments[address].clear();
    m_breakPoints.reset(address);
}

void ReadOnlyMemory::deleteInstruction(int address, CodeWord defaultCodeWord)
{
    int oldIndex, newIndex;
    for (oldIndex = address + 1, newIndex = address; oldIndex < N_INSTRUCTIONS; ++oldIndex, ++newIndex) {
        m_microcode[newIndex] = std::move(m_microcode[oldIndex]);
        m_comments[newIndex] = std::move(m_comments[oldIndex]);
        m_breakPoints[newIndex] = m_breakPoints[oldIndex];
    }

    m_microcode[newIndex] = defaultCodeWord;
    m_comments[newIndex].clear();
    m_breakPoints.reset(newIndex);
}        

void ReadOnlyMemory::cleanInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord)
{
    for (int address: addresses) {
        m_microcode[address] = defaultCodeWord;
        m_comments[address].clear();
        m_breakPoints.reset(address);
    }
}

void ReadOnlyMemory::deleteInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord)
{
    int oldIndex, newIndex;

    for (oldIndex = 0, newIndex = 0; oldIndex < N_INSTRUCTIONS; oldIndex++) {
        if (addresses.find(oldIndex) == addresses.end()) {
            m_microcode[newIndex] = std::move(m_microcode[oldIndex]);
            m_comments[newIndex] = std::move(m_comments[oldIndex]);
            m_breakPoints[newIndex] = m_breakPoints[oldIndex];

            newIndex++;
        }
    }

    for (; newIndex < N_INSTRUCTIONS; newIndex++) {
        m_microcode[newIndex] = defaultCodeWord;
        m_comments[newIndex] = "";
        m_breakPoints[newIndex] = false;
    }
}

void ReadOnlyMemory::replaceInstruction(int address, const Instruction &instruction)
{
    m_microcode[address] = instruction.code;
    m_comments[address] = instruction.comment;
    m_breakPoints[address] = instruction.breakpoint;
}

void ReadOnlyMemory::insertInstruction(int address, const Instruction &instruction)
{
    for (int i = N_INSTRUCTIONS - 1; i > address; i--) {
        m_microcode[i] = std::move(m_microcode[i - 1]);
        m_comments[i] = std::move(m_comments[i - 1]);
        m_breakPoints[i] = m_breakPoints[i - 1];
    }

    m_microcode[address] = instruction.code;
    m_comments[address] = instruction.comment;
    m_breakPoints[address] = instruction.breakpoint;
}

void ReadOnlyMemory::replaceInstructions(int address, const std::vector<Instruction> &instructions)
{
    for (int i = 0; i < (int)instructions.size() && address + i < N_INSTRUCTIONS; i++) {
        m_microcode[address + i] = instructions[i].code;
        m_comments[address + i] = instructions[i].comment;
        m_breakPoints[address + i] = instructions[i].breakpoint;
    }
}

void ReadOnlyMemory::insertInstructions(int address, const std::vector<Instruction> &instructions)
{
    int count = (int)instructions.size();

    for (int i = N_INSTRUCTIONS - 1; i >= address + count; i--) {
        m_microcode[i] = std::move(m_microcode[i - count]);
        m_comments[i] = std::move(m_comments[i - count]);
        m_breakPoints[i] = m_breakPoints[i - count];
    }

    replaceInstructions(address, instructions);
}
