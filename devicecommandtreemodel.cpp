#include "devicecommandtreemodel.h"

#include <QMimeData>
#include <QDataStream>
#include <QIODevice>

#include "objectid.h"

DeviceCommandTreeModel::DeviceCommandTreeModel(QObject *parent)
    : QAbstractItemModel(parent)
{}

void DeviceCommandTreeModel::addDevice(std::shared_ptr<Device> device)
{
    std::shared_ptr<CommandDecoder> cmd = device->command();
    m_commands.push_back(cmd->commandTree());
}

int DeviceCommandTreeModel::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return m_commands.size();

    CommandTree::Node *cmdTree = reinterpret_cast<CommandTree::Node *>(parent.internalPointer());
    if (cmdTree)
        return cmdTree->childrenCount();
    return 0;
}

int DeviceCommandTreeModel::columnCount(const QModelIndex &parent) const
{
    return 1;
}

QVariant DeviceCommandTreeModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    CommandTree::Node *cmdTree = reinterpret_cast<CommandTree::Node *>(index.internalPointer());
    if (!cmdTree)
        return QVariant();

    return QString::fromStdString(cmdTree->name());
}

QModelIndex DeviceCommandTreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (column != 0)
        return QModelIndex();
    if (row < 0)
        return QModelIndex();

    if (!parent.isValid()) {
        if (row >= m_commands.size())
            return QModelIndex();

        CommandTree::Node *cmdTree = reinterpret_cast<CommandTree::Node *>(m_commands[row]->root());
        return createIndex(row, column, cmdTree);
    }

    CommandTree::Node *cmdParentTree = reinterpret_cast<CommandTree::Node *>(parent.internalPointer());
    if (!cmdParentTree)
        return QModelIndex();
    return createIndex(row, column, cmdParentTree->child(row));
}

QModelIndex DeviceCommandTreeModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return QModelIndex();

    CommandTree::Node *cmdNode = reinterpret_cast<CommandTree::Node *>(child.internalPointer());
    if (!cmdNode)
        return QModelIndex();

    if (!cmdNode->parent())
        return QModelIndex();

    CommandTree::Node *cmdParentNode = cmdNode->parent();
    if (!cmdParentNode->parent()) {
        for (int i = 0; i < m_commands.size(); i++) {
            if (m_commands[i]->root() == cmdParentNode)
                return createIndex(i, 0, cmdParentNode);
        }
    }
    else {
        CommandTree::Node *cmdGrandParentNode = cmdParentNode->parent();
        for (int i = 0; i < cmdGrandParentNode->childrenCount(); i++) {
            if (cmdGrandParentNode->child(i) == cmdParentNode)
                return createIndex(i, 0, cmdParentNode);
        }
    }

    return QModelIndex();
}

Qt::ItemFlags DeviceCommandTreeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);

    CommandTree::Node *cmdNode = reinterpret_cast<CommandTree::Node *>(index.internalPointer());
    if (cmdNode->opcode() != -1)
        flags |= Qt::ItemIsDragEnabled;
    if (cmdNode->opcode() == -1)
        flags &= ~Qt::ItemIsSelectable;

    return flags;
}

QStringList DeviceCommandTreeModel::mimeTypes() const
{
    return {"application/vnd.k584-studio.command"};
}

QMimeData *DeviceCommandTreeModel::mimeData(const QModelIndexList &indexes) const
{
    if (indexes.size() < 1)
        return nullptr;

    QModelIndex index = indexes[0];
    if (!index.isValid())
        return nullptr;

    // найти корень
    CommandTree::Node *node = reinterpret_cast<CommandTree::Node *>(index.internalPointer());
    if (!node)
        return nullptr;
    if (node->opcode() == -1)
        return nullptr;

    // найти индекс корня
    ObjectID::ObjectID device = node->objectId();

    // записать устройство и опкод
    QMimeData *result = new QMimeData();
    QByteArray mimeData;
    QDataStream cmd(&mimeData, QIODevice::WriteOnly);

    cmd << static_cast<std::uint32_t>(device);
    cmd << node->opcode();

    result->setData("application/vnd.k584-studio.command", mimeData);
    return result;
}
