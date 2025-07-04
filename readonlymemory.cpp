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

#include <QCborMap>
#include <QCborArray>
#include <QDataStream>

ReadOnlyMemory::ReadOnlyMemory(QObject *parent)
    : QObject{parent}, m_breakPoints(N_INSTRUCTIONS, false)
{}

quint64 ReadOnlyMemory::microcodeWord(int address) const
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

void ReadOnlyMemory::setMicrocodeWord(int address, quint64 word)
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

QCborValue ReadOnlyMemory::serialize(bool hasDefaultValue, quint64 defaultValue) const
{
    QCborMap result;

    QByteArray code;
    QDataStream codeStream(&code, QIODeviceBase::WriteOnly);
    QCborArray breakpoints;
    QCborMap comments;

    codeStream.setByteOrder(QDataStream::LittleEndian);
    int code_size = N_INSTRUCTIONS;

    if (hasDefaultValue) {
        for (; code_size > 0; code_size--) {
            if (m_microcode[code_size - 1] != defaultValue)
                break;
        }
    }

    for (int i = 0; i < code_size; i++) {
        codeStream << m_microcode[i];
    }

    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        if (!m_comments[i].isEmpty())
            comments.insert(i, m_comments[i]);

        if (m_breakPoints.testBit(i))
            breakpoints.append(i);
    }

    result.insert(QString("code"), QCborValue(QCborTag(71), code));
    result.insert(QString("comments"), comments);
    if (breakpoints.size() > 0)
        result.insert(QString("breakpoints"), breakpoints);

    return result;
}
