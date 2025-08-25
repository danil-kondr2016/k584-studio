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

#include "computercodemodel.h"

#include <QSize>
#include <QMimeData>
#include <memory>

#include <QtSvg/QSvgRenderer>
#include <QGuiApplication>
#include <QClipboard>

#include <QFile>
#include <QSaveFile>

#include "computercodeitemdelegate.h"
#include "data/qtiodevice.h"

ComputerCodeModel::ComputerCodeModel(Computer *computer, ComputerRunnerQtImpl *runner, QObject *parent)
    : QAbstractItemModel{parent}
    , m_Computer(computer)
    , m_Runner(runner)
    , m_ROM(computer->rom())
    , m_Decoder(computer->commandDecoder())
    , m_DataAdapter(new K584DataAdapter(m_ROM, m_Decoder))
{
    connect(m_Runner, &ComputerRunnerQtImpl::executionTerminated, this, &ComputerCodeModel::onExecutionTerminated);
    connect(m_Runner, &ComputerRunnerQtImpl::stateChanged, this, &ComputerCodeModel::onExecutionTerminated);
    connect(this, &ComputerCodeModel::codeLoaded, this, &ComputerCodeModel::onExecutionTerminated);
    for (int i = 0; i < m_Decoder->fieldCount(); i++) {
        std::shared_ptr<CommandDecoder> field = m_Decoder->fieldAt(i).lock();
        for (int j = 0; j < field->fieldCount(); j++) {
            m_microcodeFields.append(MicrocodeField{field->objectId(), j});
        }
    }
}

QModelIndex ComputerCodeModel::index(int row, int column, const QModelIndex &) const
{
    return createIndex(row, column, nullptr);
}

QModelIndex ComputerCodeModel::parent(const QModelIndex &) const
{
    return QModelIndex();
}

int ComputerCodeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return N_INSTRUCTIONS;
}

int ComputerCodeModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return 3 + m_microcodeFields.size();
}

QVariant ComputerCodeModel::data(const QModelIndex &index, int role) const
{
    if (index.row() >= N_INSTRUCTIONS)
        return QVariant();

    if (role == ComputerCode::CursorState) {
        if (index.column() == 0)
            return (index.row()==m_Computer->address());

        return QVariant();
    }

    if (role == ComputerCode::BreakpointState) {
        if (index.column() == 0)
            return m_ROM->breakpoint(index.row());

        return QVariant();
    }


    if (role == Qt::TextAlignmentRole) {
        QVariant result;

        switch (index.column()) {
        case 0:
        case 1:
            return int(Qt::AlignCenter);
        }

        return int(Qt::AlignLeft | Qt::AlignVCenter);
    }

    if (role != Qt::DisplayRole && role != Qt::EditRole && role != Qt::CheckStateRole)
        return QVariant();

    if (role != Qt::CheckStateRole) {
        switch (index.column()) {
        case 0: return QString("%1").arg(index.row()==m_Computer->address()?"A":" ");
        case 1: return QString("%1").arg(index.row(), 3, 10, QChar('0'));
        }

        if (index.column() == columnCount(QModelIndex())-1)
            return QString::fromStdString(m_ROM->comment(index.row()));
    }
    else {
        switch (index.column()) {
        case 0:
        case 1: return QVariant();
        }

        if (index.column() == columnCount(QModelIndex())-1)
            return QVariant();
    }

    CodeWord codeWord = m_ROM->microcodeWord(index.row());
    std::map<ObjectID::ObjectID, CodeWord> codeValues = m_Decoder->decodeValues(codeWord);
    int pos = index.column() - 2;

    ObjectID::ObjectID device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
    std::vector<CodeWord> fieldValues = dec->fieldValues(codeValues[device]);
    if (role == Qt::CheckStateRole) {
        if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean)
            return fieldValues[subDevice] ? Qt::Checked : Qt::Unchecked;
        else
            return QVariant();
    }

    if (dec->fieldType(subDevice) != CommandDecoder::FieldType::Boolean)
        return QString::fromStdString(dec->fieldRepresentation(subDevice, fieldValues[subDevice]));
    else
        return QVariant();
}

QVariant ComputerCodeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Orientation::Horizontal)
        return QVariant();

    if (role == Qt::TextAlignmentRole) {
        return int(Qt::AlignCenter);
    }

    if (role != Qt::DisplayRole && role != Qt::EditRole)
        return QVariant();

    switch (section) {
    case 0: return QVariant();
    case 1: return QString("Адрес");
    }

    if (section == columnCount(QModelIndex())-1)
        return QString("Комментарий");

    if (m_microcodeFields.size() > 0) {
        int pos = section - 2;
        if (pos >= m_microcodeFields.size())
            return QVariant();

        ObjectID::ObjectID device = m_microcodeFields[pos].field;
        int subDevice = m_microcodeFields[pos].subField;

        std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
        return QString::fromStdString(dec->fieldName(subDevice));
    }

    return QVariant();
}

Qt::ItemFlags ComputerCodeModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() == columnCount(QModelIndex())-1)
        flags |= Qt::ItemIsEditable;

    int pos = index.column() - 2;
    if (pos < 0)
        return flags;
    if (pos == m_microcodeFields.size())
        return flags;

    ObjectID::ObjectID device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
    if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean)
        flags |= Qt::ItemIsUserCheckable;
    else if (dec->fieldType(subDevice) == CommandDecoder::FieldType::Numeric)
        flags |= Qt::ItemIsEditable;

    flags |= Qt::ItemIsDropEnabled;

    return flags;
}

bool ComputerCodeModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.column() == 0 && role == ComputerCode::BreakpointState) {
        bool newValue = value.toBool();
        m_ROM->setBreakpoint(index.row(), newValue);
        return true;
    }

    if (role != Qt::EditRole && role != Qt::CheckStateRole)
        return false;

    if (index.column() == columnCount(QModelIndex())-1) {
        m_ROM->setComment(index.row(), value.toString().toStdString());
        emit dataChanged(index, index);
        return true;
    }

    int pos = index.column() - 2;
    if (pos < 0)
        return false;

    ObjectID::ObjectID device = m_microcodeFields[pos].field;
    int subDevice = m_microcodeFields[pos].subField;

    CodeWord codeWord = m_ROM->microcodeWord(index.row());
    std::map<ObjectID::ObjectID, CodeWord> codeValues = m_Decoder->decodeValues(codeWord);
    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(device).lock();
    std::vector<CodeWord> fieldValues = dec->fieldValues(codeValues[device]);

    if (role == Qt::CheckStateRole && dec->fieldType(subDevice) == CommandDecoder::FieldType::Boolean) {
        fieldValues[subDevice] = (value == Qt::Checked) ? 1 : 0;
    }
    else {
        fieldValues[subDevice] = value.toULongLong();
    }

    codeValues[device] = dec->value(fieldValues);
    codeWord = m_Decoder->value(codeValues);
    m_ROM->setMicrocodeWord(index.row(), codeWord);

    emit dataChanged(index, index);
    return true;
}

bool ComputerCodeModel::canDropMimeData(const QMimeData *data, Qt::DropAction action, int, int, const QModelIndex &) const
{
    if (action == Qt::IgnoreAction)
        return false;

    if (!data)
        return false;

    if (data->hasFormat("application/vnd.k584-studio.command"))
        return true;

    if (data->hasFormat("application/vnd.k584-studio.clipboard"))
        return true;

    return false;
}

bool ComputerCodeModel::dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int, const QModelIndex &parent)
{
    if (action != Qt::CopyAction)
        return false;

    int address = (row == -1) ? parent.row() : row;

    if (data->hasFormat("application/vnd.k584-studio.command")) {
        QByteArray cmd = data->data("application/vnd.k584-studio.command");
        QDataStream cmdStream(cmd);

        ObjectID::ObjectID objectId;
        CodeWord opcode;

        cmdStream >> objectId;
        cmdStream >> opcode;

        if (objectId == ObjectID::NullObject)
            return false;

        setOpcode(address, objectId, opcode);
        return true;
    }
    else if (data->hasFormat("application/vnd.k584-studio.clipboard")) {
        QByteArray content = data->data("application/vnd.k584-studio.clipboard");
        QDataStream stream(content);

        qsizetype count;
        stream >> count;

        if (m_insertMode) {
            for (int i = N_INSTRUCTIONS - 1; i >= row + count; i--) {
                CodeWord codeWord = m_ROM->microcodeWord(i - count);
                std::string comment = m_ROM->comment(i - count);
                bool breakpoint = m_ROM->breakpoint(i - count);

                m_ROM->setMicrocodeWord(i, codeWord);
                m_ROM->setComment(i, comment);
                m_ROM->setBreakpoint(i, breakpoint);
            }
        }

        for (int i = 0; i < count; i++) {
            CodeWord codeWord;
            QString comment;
            bool breakpoint;

            stream >> codeWord >> comment >> breakpoint;
            m_ROM->setMicrocodeWord(row + i, codeWord);
            m_ROM->setComment(row + i, comment.toStdString());
            m_ROM->setBreakpoint(row + i, breakpoint);
        }

        emit dataChanged(index(0, 0, QModelIndex()), index(N_INSTRUCTIONS-1, 0, QModelIndex()));
        emit linesPasted(address, count);
        return true;
    }

    return false;
}

void ComputerCodeModel::onExecutionTerminated()
{
    emit dataChanged(index(0, 0, QModelIndex()), index(N_INSTRUCTIONS-1, 0, QModelIndex()), {ComputerCode::CursorState});
}

void ComputerCodeModel::setOpcode(int address, ObjectID::ObjectID objectId, CodeWord opcode)
{
    CodeWord codeWord = m_ROM->microcodeWord(address);
    std::shared_ptr<CommandDecoder> dec = m_Decoder->field(objectId).lock();
    std::map<ObjectID::ObjectID, CodeWord> codeValues = m_Decoder->decodeValues(codeWord);

    std::vector<CodeWord> fieldValues = dec->fieldValues(codeValues[objectId]);
    fieldValues[dec->mainField()] = opcode;
    codeValues[objectId] = dec->value(fieldValues);
    codeWord = m_Decoder->value(codeValues);
    m_ROM->setMicrocodeWord(address, codeWord);

    emit dataChanged(this->index(address, 0, QModelIndex()), this->index(address, columnCount(QModelIndex())-1, QModelIndex()));
}

void ComputerCodeModel::deleteItems(QSet<int> items)
{
    if (m_insertMode) {
        int oldIndex, newIndex;

        for (oldIndex = 0, newIndex = 0; oldIndex < N_INSTRUCTIONS; oldIndex++) {
            if (!items.contains(oldIndex)) {
                CodeWord codeWord = m_ROM->microcodeWord(oldIndex);
                std::string comment = m_ROM->comment(oldIndex);
                bool breakPoint = m_ROM->breakpoint(oldIndex);

                m_ROM->setMicrocodeWord(newIndex, codeWord);
                m_ROM->setComment(newIndex, comment);
                m_ROM->setBreakpoint(newIndex, breakPoint);

                newIndex++;
            }
        }

        for (; newIndex < N_INSTRUCTIONS; newIndex++) {
            m_ROM->setMicrocodeWord(newIndex, m_Decoder->defaultValue());
            m_ROM->setComment(newIndex, "");
            m_ROM->setBreakpoint(newIndex, false);
        }
    }
    else {
        for (int address : items) {
            m_ROM->setMicrocodeWord(address, m_Decoder->defaultValue());
            m_ROM->setComment(address, "");
            m_ROM->setBreakpoint(address, false);
        }
    }

    emit dataChanged(this->index(0, 0, QModelIndex()), this->index(rowCount(QModelIndex())-1, columnCount(QModelIndex())-1, QModelIndex()));
}

void ComputerCodeModel::copyItems(QList<int> items)
{
    QByteArray content;
    QDataStream data(&content, QIODeviceBase::WriteOnly);

    data << items.count();
    for (int address : items) {
        data << m_ROM->microcodeWord(address);
        data << QString::fromStdString(m_ROM->comment(address));
        data << m_ROM->breakpoint(address);
    }

    QClipboard *clipboard = QGuiApplication::clipboard();
    QMimeData *mimeData = new QMimeData();
    mimeData->setData("application/vnd.k584-studio.clipboard", content);
    clipboard->setMimeData(mimeData);
}

void ComputerCodeModel::cleanCode()
{
    m_Runner->resetComputer();
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        m_ROM->setMicrocodeWord(i, m_Decoder->defaultValue());
        m_ROM->setComment(i, "");
        m_ROM->setBreakpoint(i, false);
    }

    emit codeLoaded();
    emit fileLoaded("");
}


void ComputerCodeModel::loadFile(QString path)
{
    m_Runner->resetComputer();

    QFile file(path);
    if (!file.exists()) {
        throw std::runtime_error("file is not exists");
    }

    if (!file.open(QIODeviceBase::ReadOnly))
        throw std::runtime_error("failed to open file to read");

    QtIODeviceImpl device(&file);
    m_DataAdapter->loadData(&device);

    emit codeLoaded();
    emit fileLoaded(path);
}

void ComputerCodeModel::saveIntoFile(QString path)
{
    QSaveFile file(path);
    if (!file.open(QIODeviceBase::WriteOnly))
        throw std::runtime_error("failed to open file to write");

    QtIODeviceImpl device(&file);
    m_DataAdapter->saveData(&device);
    file.commit();

    emit codeLoaded();
    emit fileLoaded(path);
}
