#ifndef COMPUTERCODEMODEL_H
#define COMPUTERCODEMODEL_H

#include <QAbstractItemModel>
#include <QObject>
#include <QBitArray>
#include <QVector>
#include <QMap>

#include <utility>

#include "device.h"
#include "commanddecoder.h"
#include "fullmicrocodeworddecoder.h"
#include "readonlymemory.h"

class ComputerCodeModel : public QAbstractItemModel
{
    Q_OBJECT

    struct MicrocodeField {
        int field, subField;
    };

    ReadOnlyMemory *m_ROM;
    std::array<quint64, N_INSTRUCTIONS> m_microcode;
    QBitArray m_breakPoints;

    FullMicrocodeWordDecoder m_command;
    QVector<MicrocodeField> m_microcodeFields;
    QMap<quint64, int> m_deviceFields;
    QVector<QString> m_comments;
    int m_current;
public:
    explicit ComputerCodeModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool canDropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) const override;
    bool dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) override;

    int currentLine() const {
        return m_current;
    }

    void setCurrentLine(int current) {
        if (current >= N_INSTRUCTIONS && current < 0)
            throw std::out_of_range("address is out of range 0-1023");
        m_current = current;
    }

    const FullMicrocodeWordDecoder &commandDecoder() const {
        return m_command;
    }

    QString comment(int address) const {
        return m_comments[address];
    }

    void setComment(int address, QString comment) {
        m_comments[address] = comment;
    }

    bool hasBreakpoint(int address) const {
        if (address >= N_INSTRUCTIONS || address < 0)
            throw std::out_of_range("address is out of range 0..1023");

        return m_breakPoints.testBit(address);
    }

    void setBreakpoint(int address, bool brk=true) {
        if (address >= N_INSTRUCTIONS || address < 0)
            throw std::out_of_range("address is out of range 0..1023");

        m_breakPoints[address] = brk;
    }

    quint64 codeWord(int address) {
        return m_microcode[address];
    }

    void setCodeWord(int address, quint64 codeWord) {
        m_microcode[address] = codeWord;
    }

    void addDevice(std::shared_ptr<Device> device);
    void resetCode();
};

#endif // COMPUTERCODEMODEL_H
