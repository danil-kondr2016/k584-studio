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

    QCborValue serialize(bool hasDefaultValue=false, quint64 defaultValue=0) const;

public slots:
    void setMicrocodeWord(int address, quint64 word);
    void setComment(int address, QString comment);
    void setBreakpoint(int address, bool breakpoint=true);
signals:
    void microcodeWordChanged(int address, quint64 word);
    void commentChanged(int address, QString newComment);
    void breakpointSet(int address, bool breakpoint);
};

#endif // READONLYMEMORY_H
