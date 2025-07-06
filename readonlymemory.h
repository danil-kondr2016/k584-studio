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

#include <QObject>
#include <QString>
#include <QBitArray>

#include <array>

const int N_INSTRUCTIONS = 1024;

class ReadOnlyMemory : public QObject
{
    Q_OBJECT
    std::array<quint64, N_INSTRUCTIONS> m_microcode;
    std::array<QString, N_INSTRUCTIONS> m_comments;
    QBitArray m_breakPoints;
public:
    explicit ReadOnlyMemory(QObject *parent = nullptr);

    quint64 microcodeWord(int address) const;
    QString comment(int address) const;
    bool breakpoint(int address) const;

    int commentedWordsCount() const;
    int breakpointsCount() const;

public slots:
    void setMicrocodeWord(int address, quint64 word);
    void setComment(int address, QString comment);
    void setBreakpoint(int address, bool breakpoint=true);
    void clearCode(quint64 defaultCodeWord);
signals:
    void microcodeWordChanged(int address, quint64 word);
    void commentChanged(int address, QString newComment);
    void breakpointSet(int address, bool breakpoint);
};

#endif // READONLYMEMORY_H
