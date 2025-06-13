#ifndef READONLYMEMORYMODEL_H
#define READONLYMEMORYMODEL_H

#include <QAbstractItemModel>
#include <QObject>
#include <QBitArray>
#include <QVector>

#include <utility>

#include "device.h"
#include "command.h"

const int N_INSTRUCTIONS = 1024;

class ReadOnlyMemoryModel : public QAbstractItemModel
{
    Q_OBJECT

    quint64 m_microcode[N_INSTRUCTIONS];
    QBitArray m_breakPoints;

    FullMicrocodeCommand m_command;
    QVector<std::pair<int, int>> m_microcodeFields;
    int m_current;
public:
    explicit ReadOnlyMemoryModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
    int currentLine() const;

    void addDevice(std::shared_ptr<Device> device);
};

#endif // READONLYMEMORYMODEL_H
