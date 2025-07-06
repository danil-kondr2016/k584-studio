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

ReadOnlyMemory::ReadOnlyMemory(QObject *parent)
    : QObject{parent}, m_breakPoints(N_INSTRUCTIONS, false)
{}

CodeWord ReadOnlyMemory::microcodeWord(int address) const
{
    return m_microcode[address];
}

QString ReadOnlyMemory::comment(int address) const
{
    return m_comments[address];
}

bool ReadOnlyMemory::breakpoint(int address) const
{
    if (address >= N_INSTRUCTIONS && address < 0)
        throw std::out_of_range("address is out of range [0;1023]");

    return m_breakPoints.testBit(address);
}

void ReadOnlyMemory::setMicrocodeWord(int address, CodeWord word)
{
    m_microcode[address] = word;
    emit microcodeWordChanged(address, word);
}

void ReadOnlyMemory::setComment(int address, QString comment)
{
    m_comments[address] = comment;
    emit commentChanged(address, comment);
}

void ReadOnlyMemory::setBreakpoint(int address, bool breakpoint)
{
    m_breakPoints.setBit(address, breakpoint);
    emit breakpointSet(address, breakpoint);
}

void ReadOnlyMemory::clearCode(CodeWord defaultCodeWord)
{
    m_breakPoints.fill(false);

    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_comments[i].clear();
        m_microcode[i] = defaultCodeWord;
    }
}

int ReadOnlyMemory::commentedWordsCount() const
{
    int count = 0;

    for (int i = 0; i < N_INSTRUCTIONS; i++)
        if (!m_comments[i].isEmpty())
            count++;

    return count;
}

int ReadOnlyMemory::breakpointsCount() const
{
    return m_breakPoints.count(true);
}
