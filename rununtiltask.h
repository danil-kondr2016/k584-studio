#ifndef RUNUNTILTASK_H
#define RUNUNTILTASK_H

#include <QRunnable>
#include <stdexcept>

#include "readonlymemory.h"
#include "computer.h"

class RunUntilTask : public QRunnable
{
private:
    int m_lastAddress;
    Computer *m_computer;
public:
    RunUntilTask(Computer *computer, int lastAddress)
        : m_computer(computer)
    {
        if (lastAddress >= N_INSTRUCTIONS)
            throw std::out_of_range("address is out of range 0..1023");

        m_lastAddress = lastAddress;
    }

    void run() override {
        m_computer->executeUntil(m_lastAddress);
    }
};

#endif // RUNUNTILTASK_H
