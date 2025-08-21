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

#ifndef DEVICECOMMANDTREEMODEL_H
#define DEVICECOMMANDTREEMODEL_H

#include <QAbstractItemModel>

#include <string>
#include <vector>

#include "devices/device.h"
#include "devices/commandtree.h"

class DeviceCommandTreeModel : public QAbstractItemModel
{
    Q_OBJECT
    std::vector<std::shared_ptr<CommandTree>> m_commands;
public:
    explicit DeviceCommandTreeModel(QObject *parent = nullptr);

    void addDevice(std::shared_ptr<Device> device);
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    QStringList mimeTypes() const override;
    QMimeData *mimeData(const QModelIndexList &indexes) const override;
};

#endif // DEVICECOMMANDTREEMODEL_H
