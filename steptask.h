#ifndef STEPTASK_H
#define STEPTASK_H

#include <QRunnable>

#include "computer.h"

class StepTask : public QRunnable
{
private:
    Computer *m_computer;
    int m_count;
public:
    StepTask(Computer *computer, int countOfInstructions=1)
        : m_computer(computer), m_count(countOfInstructions)
    {}

    void run() override {
        for (int i = 0; i < m_count; i++)
            m_computer->executeSingleInstruction();
    }
};

#endif // STEPTASK_H
