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

#ifndef COMPUTERRUNNERQTIMPL_H
#define COMPUTERRUNNERQTIMPL_H

#include "computer.h"
#include "computerrunner.h"

#include <QObject>

class ComputerRunnerQtImpl : public QObject, public ComputerRunner
{
    Q_OBJECT
public:
    explicit ComputerRunnerQtImpl(Computer *computer, QObject *parent=nullptr)
    : QObject(parent)
    , ComputerRunner(computer)
    {
    }

signals:
    void invalidInstruction(int address);
    void executionTerminated();
    void inputRequired();
    void stateChanged();

protected:
    void onInvalidInstruction(int address) override
    {
        emit invalidInstruction(address);
    }

    void onExecutionTerminated() override
    {
        emit executionTerminated();
    }

    void onInputRequired() override
    {
        emit inputRequired();
    }

    void onStateChanged() override
    {
        emit stateChanged();
    }
};

#endif // COMPUTERRUNNERQTIMPL_H
