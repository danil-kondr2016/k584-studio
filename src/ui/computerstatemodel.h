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

#ifndef COMPUTERSTATEMODEL_H
#define COMPUTERSTATEMODEL_H

#include <QAbstractItemModel>

#include "devices/namedvalue.h"
#include "devices/singlepin.h"
#include "devices/commanddecoder.h"
#include "devices/device.h"

class ComputerStateModel : public QAbstractItemModel
{
    Q_OBJECT
private:
    using NamedValueList = std::vector<std::shared_ptr<NamedValue>>;

    std::vector<QString> m_deviceNames;
    std::vector<std::shared_ptr<NamedValue>> m_computerStateValues;
    std::vector<NamedValueList> m_deviceStates;

    enum class id_type {
        T_NONE, T_DEVICE, T_STATE, T_COMPUTER_STATE
    };

    int deviceId(quintptr id) const {
        return (id >> 16) & 0xFFFF;
    }
    id_type deviceIdType(quintptr id) const {
        return static_cast<id_type>((id >> 12) & 0xF);
    }
    int subDeviceId(quintptr id) const {
        return (id & 0x00000FFF);
    }

    quintptr itemId(int deviceId, id_type type, int subDeviceId) const {
        quintptr _devId = (deviceId & 0xFFFF) << 16;
        quintptr _type = ((static_cast<quintptr>(type)) & 0xF) << 12;
        quintptr _subDev = subDeviceId & 0xFFF;
        return _devId|_type|_subDev;
    }
public:
    ComputerStateModel(QObject *parent = nullptr);

    void addDevice(std::shared_ptr<Device> device);
    void addComputerStateValue(std::shared_ptr<NamedValue> computerStateValue);
    int rowCount(const QModelIndex &parent=QModelIndex()) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

public Q_SLOTS:
    void onExecutionTerminated();
};

#endif // COMPUTERSTATEMODEL_H
