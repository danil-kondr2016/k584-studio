#ifndef DEVICECOMMANDMODEL_H
#define DEVICECOMMANDMODEL_H

#include <QAbstractItemModel>

#include <string>
#include <vector>

#include "device.h"
#include "commandtree.h"

class DeviceCommandModel : public QAbstractItemModel
{
    Q_OBJECT
    std::vector<std::shared_ptr<CommandTree>> m_commands;
public:
    explicit DeviceCommandModel(QObject *parent = nullptr);

    void addDevice(std::shared_ptr<Device> device);
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
};

#endif // DEVICECOMMANDMODEL_H
