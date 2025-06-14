#ifndef DEVICECOMMANDTREEMODEL_H
#define DEVICECOMMANDTREEMODEL_H

#include <QAbstractItemModel>

#include <string>
#include <vector>

#include "device.h"
#include "commandtree.h"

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
