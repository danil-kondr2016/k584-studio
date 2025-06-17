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
    RunUntilTask(int lastAddress, Computer *computer)
        : m_computer(computer)
    {
        if (lastAddress >= N_INSTRUCTIONS)
            throw std::out_of_range("address is out of range 0..1023");

        m_lastAddress = lastAddress;
    }

    void run() override {
        while (m_computer->address() != m_lastAddress)
            m_computer->execute();
    }
};

#endif // RUNUNTILTASK_H
