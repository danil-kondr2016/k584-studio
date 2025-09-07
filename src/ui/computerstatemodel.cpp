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

#include "computerstatemodel.h"

ComputerStateModel::ComputerStateModel(QObject *parent)
    : QAbstractItemModel(parent)
{}

void ComputerStateModel::addDevice(std::shared_ptr<Device> device)
{
    if (!device)
        return;

    beginInsertRows(QModelIndex(),
        m_computerStateValues.size() + m_deviceStates.size(),
        m_computerStateValues.size() + m_deviceStates.size() + 1);
    m_deviceNames.push_back(QString::fromStdString(device->name()));
    m_deviceStates.push_back(device->deviceState());

    endInsertRows();
}

void ComputerStateModel::addComputerStateValue(std::shared_ptr<NamedValue> computerStateValue)
{
    if (!computerStateValue)
        return;

    beginInsertRows(QModelIndex(),
                    m_computerStateValues.size(),
                    m_computerStateValues.size()+1);
    m_computerStateValues.push_back(computerStateValue);
    endInsertRows();
}

int ComputerStateModel::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return m_deviceStates.size() + m_computerStateValues.size();

    if (parent.row() >= (int)m_deviceStates.size() + (int)m_computerStateValues.size())
        return 0;
    if (!parent.internalId())
        return 0;

    int device = deviceId(parent.internalId());
    id_type type = deviceIdType(parent.internalId());

    if (type == id_type::T_DEVICE) {
        return m_deviceStates[device].size();
    }

    return 0;
}

int ComputerStateModel::columnCount(const QModelIndex &) const
{
    return 2;
}

QVariant ComputerStateModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole && role != Qt::EditRole && role != Qt::CheckStateRole)
        return QVariant();

    if (!index.isValid())
        return QVariant();

    int device = deviceId(index.internalId());
    id_type type = deviceIdType(index.internalId());
    int subDevice = subDeviceId(index.internalId());

    std::shared_ptr<NamedValue> value;
    if (index.parent() == QModelIndex()) {
        if (role != Qt::CheckStateRole) {
            if (type == id_type::T_DEVICE)
                return m_deviceNames[device];
        }
        if (type == id_type::T_COMPUTER_STATE) {
            value = m_computerStateValues[subDevice];
        }
    }

    if (type == id_type::T_STATE) {
        value = m_deviceStates[device][subDevice];
    }

    using NVT = NamedValue::Type;
    switch (index.column()) {
    case 0:
        if (role == Qt::DisplayRole || role == Qt::EditRole)
            return QString::fromStdString(value->name());
        else
            return QVariant();
    case 1:
        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            if (value->type() == NVT::Boolean || value->type() == NVT::OutFlag)
                return QVariant();
            else
                return value->value();
        }
        else if (role == Qt::CheckStateRole) {
            if (value->type() == NVT::Boolean || value->type() == NVT::OutFlag)
                return value->value() ? Qt::Checked : Qt::Unchecked;
            else
                return QVariant();
        }
    }

    return QVariant();
}

QModelIndex ComputerStateModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return QModelIndex();

    quintptr id = child.internalId();
    int device = deviceId(id);

    switch (deviceIdType(id)) {
    case id_type::T_DEVICE:
    case id_type::T_COMPUTER_STATE:
        return QModelIndex();
    case id_type::T_STATE:
        return createIndex(device, 0, itemId(device, id_type::T_DEVICE, 0));
    default:;
    }

    return QModelIndex();
}

QModelIndex ComputerStateModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!parent.isValid()) {
        int deviceFirst = m_computerStateValues.size();
        quintptr id;

        if (row >= deviceFirst) {
            id = itemId(row - deviceFirst, id_type::T_DEVICE, 0);
            if (column > 0)
                return QModelIndex();
        }
        else
            id = itemId(0, id_type::T_COMPUTER_STATE, row);

        return createIndex(row, column, id);
    }

    // parent.isValid()
    if (deviceIdType(parent.internalId()) != id_type::T_DEVICE)
        if (deviceIdType(parent.internalId()) != id_type::T_COMPUTER_STATE)
            return QModelIndex();

    int device = deviceId(parent.internalId());

    quintptr id;
    id = itemId(device, id_type::T_STATE, row);

    return createIndex(row, column, id);
}

Qt::ItemFlags ComputerStateModel::flags(const QModelIndex &index) const
{
    using NVT = NamedValue::Type;
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);

    if (index.column() == 0)
        return flags;

    std::shared_ptr<NamedValue> state;
    int device = deviceId(index.internalId());
    int subDevice = subDeviceId(index.internalId());

    if (deviceIdType(index.internalId()) == id_type::T_STATE) {
        state = m_deviceStates[device][subDevice];
    }
    else if (deviceIdType(index.internalId()) == id_type::T_COMPUTER_STATE) {
        state = m_computerStateValues[subDevice];
    }

    if (state) {
        if (state->type() == NVT::Boolean || state->type() == NVT::OutFlag)
            flags |= Qt::ItemIsUserCheckable;
        if (state->type() == NVT::Numeric)
            flags |= Qt::ItemIsEditable;
    }

    return flags;
}

bool ComputerStateModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::EditRole && role != Qt::CheckStateRole)
        return false;

    if (!index.isValid())
        return false;

    if (deviceIdType(index.internalId()) == id_type::T_NONE)
        return false;

    if (deviceIdType(index.internalId()) == id_type::T_DEVICE)
        return false;

    if (index.column() != 1)
        return false;

    int device = deviceId(index.internalId());
    id_type type = deviceIdType(index.internalId());
    int subDevice = subDeviceId(index.internalId());

    bool ok;
    qulonglong newValue;
    bool newValueBool;

    using NVT = NamedValue::Type;
    std::shared_ptr<NamedValue> deviceState;

    if (type == id_type::T_STATE) {
        deviceState = m_deviceStates[device][subDevice];
    }
    else if (type == id_type::T_COMPUTER_STATE) {
        deviceState = m_computerStateValues[subDevice];
    }

    if (!deviceState)
        return false;

    switch (deviceState->type()) {
    case NVT::Numeric:
        if (role != Qt::EditRole)
            return false;
        newValue = value.toULongLong(&ok);
        if (!ok)
            return false;
        deviceState->setValue(newValue);
        Q_EMIT dataChanged(index, index);
        break;
    case NVT::Boolean:
        if (role != Qt::CheckStateRole)
            return false;
        newValueBool = value.toBool();
        deviceState->setValue(newValueBool);
        Q_EMIT dataChanged(index, index);
        break;
    default:
        return false;
    }

    return true;
}

void ComputerStateModel::onExecutionTerminated()
{
    Q_EMIT dataChanged(index(0, 0, QModelIndex()), index(m_computerStateValues.size()-1, 1, QModelIndex()));
    Q_EMIT dataChanged(index(m_computerStateValues.size(), 0, QModelIndex()), index(rowCount()-1, 0, QModelIndex()));

    int first = m_computerStateValues.size();
    for (int i = 0; i < (int)m_deviceStates.size(); i++) {
        QModelIndex deviceIndex = index(first + i, 0, QModelIndex());
        int deviceRowCount = rowCount(deviceIndex);

        Q_EMIT dataChanged(index(0, 0, deviceIndex), index(deviceRowCount-1, 1, deviceIndex));
    }
}
