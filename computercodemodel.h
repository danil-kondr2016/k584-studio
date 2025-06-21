#ifndef COMPUTERCODEMODEL_H
#define COMPUTERCODEMODEL_H

#include <QAbstractItemModel>
#include <QObject>
#include <QBitArray>
#include <QVector>
#include <QMap>

#include <utility>

#include "device.h"
#include "computer.h"
#include "commanddecoder.h"
#include "fullmicrocodeworddecoder.h"
#include "readonlymemory.h"

#include <QList>

class ComputerCodeModel : public QAbstractItemModel
{
    Q_OBJECT

    struct MicrocodeField {
        std::uint64_t field;
        int subField;
    };

    Computer *m_Computer;
    ReadOnlyMemory *m_ROM;
    FullMicrocodeWordDecoder *m_Decoder;

    FullMicrocodeWordDecoder m_command;
    QVector<MicrocodeField> m_microcodeFields;
    QMap<quint64, int> m_deviceFields;

    bool m_insertMode;
public:
    explicit ComputerCodeModel(Computer *computer, QObject *parent = nullptr);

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

    void setOpcode(int address, std::uint64_t objectId, std::uint64_t opcode);
    void setInsertMode(bool mode) {
        m_insertMode = mode;
    }

    void deleteItems(QSet<int> items);
    void copyItems(QList<int> items);

public slots:
    void onExecutionTerminated();

signals:
    void linesPasted(int start, int count);
};

#endif // COMPUTERCODEMODEL_H
