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

QCborValue ReadOnlyMemory::serialize() const
{
    QCborMap result;

    QByteArray code;
    QDataStream codeStream(&code, QIODeviceBase::WriteOnly);
    QCborArray comments, breakpoints;

    codeStream.setByteOrder(QDataStream::LittleEndian);
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        codeStream << m_microcode[i];
        comments.append(QCborValue(m_comments[i]));

        if (m_breakPoints.testBit(i))
            breakpoints.append(i);
    }

    result.insert(QString("code"), code);
    result.insert(QString("comments"), comments);
    if (breakpoints.size() > 0)
        result.insert(QString("breakpoints"), breakpoints);

    return result;
}
