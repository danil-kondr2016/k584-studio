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

#ifndef COMPUTERCODEMODEL_H
#define COMPUTERCODEMODEL_H

#include <QAbstractItemModel>
#include <QObject>
#include <QBitArray>
#include <QVector>
#include <QMap>

#include "data/k584dataadapter.h"
#include "devices/computer.h"
#include "devices/fullmicrocodeworddecoder.h"
#include "devices/readonlymemory.h"
#include "devices/computerrunnerqtimpl.h"
#include "devices/objectid.h"
#include "devices/codeword.h"

#include <QList>

class ComputerCodeModel : public QAbstractItemModel
{
    Q_OBJECT

    struct MicrocodeField {
        ObjectID::ObjectID field;
        int subField;
    };

    Computer *m_Computer;
    ComputerRunnerQtImpl *m_Runner;
    ReadOnlyMemory *m_ROM;
    FullMicrocodeWordDecoder *m_Decoder;
    std::unique_ptr<K584DataAdapter> m_DataAdapter;

    FullMicrocodeWordDecoder m_command;
    QVector<MicrocodeField> m_microcodeFields;

    bool m_insertMode;
public:
    explicit ComputerCodeModel(Computer *computer, ComputerRunnerQtImpl *runner, QObject *parent = nullptr);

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

    void setOpcode(int address, ObjectID::ObjectID objectId, CodeWord opcode);
    void setInsertMode(bool mode) {
        m_insertMode = mode;
    }

    void deleteItems(std::set<int> items);
    void copyItems(QList<int> items);

public slots:
    void onExecutionTerminated();

    void clearCode();
    void loadFile(QString path);
    void saveIntoFile(QString path);

signals:
    void linesPasted(int start, int count);

    void codeLoaded();
    void fileLoaded(QString file);
};

#endif // COMPUTERCODEMODEL_H
