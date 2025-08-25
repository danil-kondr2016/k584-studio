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
