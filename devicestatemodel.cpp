#include "devicestatemodel.h"

DeviceStateModel::DeviceStateModel(QObject *parent)
    : QAbstractItemModel(parent)
{}

void DeviceStateModel::addDevice(std::shared_ptr<Device> device)
{
    if (!device)
        return;

    beginInsertRows(QModelIndex(), m_devices.size(), m_devices.size()+1);
    m_devices.push_back(device);
    m_deviceStates.push_back(device->deviceState());

    endInsertRows();
}

int DeviceStateModel::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return m_devices.size();

    if (parent.row() >= m_devices.size())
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

int DeviceStateModel::columnCount(const QModelIndex &parent) const
{
    return 2;
}

QVariant DeviceStateModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole && role != Qt::EditRole && role != Qt::CheckStateRole)
        return QVariant();

    if (!index.isValid())
        return QVariant();

    int device = deviceId(index.internalId());

    if (index.parent() == QModelIndex()) {

        if (role != Qt::CheckStateRole)
            return QString::fromStdString(m_devices[device]->name());
        else
            return QVariant();
    }

    id_type type = deviceIdType(index.internalId());
    int subDevice = subDeviceId(index.internalId());

    if (role == Qt::CheckStateRole) {
        if (index.column() != 1)
            return QVariant();
        if (type == id_type::T_STATE) {
            std::shared_ptr<NamedValue> value = m_deviceStates[device][subDevice];
            if (value->type() == NamedValue::Type::Boolean || value->type() == NamedValue::Type::OutFlag)
                return value->value() ? Qt::Checked : Qt::Unchecked;
        }

        return QVariant();
    }

    if (type == id_type::T_STATE) {
        std::shared_ptr<NamedValue> value = m_deviceStates[device][subDevice];
        switch (index.column()) {
        case 0: return QString::fromStdString(value->name());
        case 1:
            if (value->type() == NamedValue::Type::Numeric)
                return value->value();
            else if (value->width() > 1)
                return value->value();
            else
                return QVariant();
        }
    }

    return QVariant();
}

QModelIndex DeviceStateModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return QModelIndex();

    quintptr id = child.internalId();
    int device = deviceId(id);

    switch (deviceIdType(id)) {
    case id_type::T_DEVICE:
        return QModelIndex();
    case id_type::T_STATE:
        return createIndex(device, 0, itemId(device, id_type::T_DEVICE, 0));
    }

    return QModelIndex();
}

QModelIndex DeviceStateModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!parent.isValid() && column > 0)
        return QModelIndex();

    if (!parent.isValid()) {
        quintptr id = itemId(row, id_type::T_DEVICE, 0);
        return createIndex(row, column, id);
    }

    // parent.isValid()
    if (deviceIdType(parent.internalId()) != id_type::T_DEVICE)
        return QModelIndex();

    int device = deviceId(parent.internalId());

    quintptr id;
    id = itemId(device, id_type::T_STATE, row);

    return createIndex(row, column, id);
}

Qt::ItemFlags DeviceStateModel::flags(const QModelIndex &index) const
{
    using NVT = NamedValue::Type;
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);

    if (index.column() == 0)
        return flags;

    int device = deviceId(index.internalId());
    if (deviceIdType(index.internalId()) == id_type::T_STATE) {
        int subDevice = subDeviceId(index.internalId());

        std::shared_ptr<NamedValue> deviceState = m_deviceStates[device][subDevice];
        if (deviceState->type() == NVT::Boolean || deviceState->type() == NVT::OutFlag)
            flags |= Qt::ItemIsUserCheckable;
        if (deviceState->type() == NVT::Boolean || deviceState->type() == NVT::Numeric)
            flags |= Qt::ItemIsEditable;
    }

    return flags;
}

bool DeviceStateModel::setData(const QModelIndex &index, const QVariant &value, int role)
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
    int subDevice = subDeviceId(index.internalId());

    bool ok;
    qulonglong newValue;
    bool newValueBool;

    using NVT = NamedValue::Type;
    std::shared_ptr<NamedValue> deviceState = m_deviceStates[device][subDevice];

    switch (deviceState->type()) {
    case NVT::Numeric:
        if (role != Qt::EditRole)
            return false;
        newValue = value.toULongLong(&ok);
        if (!ok)
            return false;
        deviceState->setValue(newValue);
        emit dataChanged(index, index);
        break;
    case NVT::Boolean:
        if (role != Qt::CheckStateRole)
            return false;
        newValueBool = value.toBool();
        deviceState->setValue(newValueBool);
        emit dataChanged(index, index);
        break;
    }

    return true;
}
