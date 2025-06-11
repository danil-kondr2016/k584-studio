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
    m_inputLists.push_back(device->inputs());
    m_outputLists.push_back(device->outputs());
    m_registerLists.push_back(device->registers());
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
        int count = 0;
        count += m_inputLists[device].size();
        count += m_outputLists[device].size();
        count += m_registerLists[device].size();

        return count;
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

    if (index.parent() == QModelIndex()) {
        int device = deviceId(index.internalId());
        if (role != Qt::CheckStateRole)
            return QString::fromStdString(m_devices[device]->name());
        else
            return QVariant();
    }

    int parent_row = deviceId(index.internalId()); // номер строки-устройства
    int index_row = index.row();

    int first_inputs = 0;
    int first_outputs = first_inputs + m_inputLists[parent_row].size();
    int first_registers = first_outputs + m_outputLists[parent_row].size();
    int size = first_registers + m_registerLists[parent_row].size();

    if (role == Qt::CheckStateRole) {
        if (index.column() != 1)
            return QVariant();
        if (first_inputs <= index_row && index_row < first_outputs) {
            std::shared_ptr<SinglePin> input = m_inputLists[parent_row][index_row - first_inputs];
            if (input->width() == 1)
                return input->value() ? Qt::Checked : Qt::Unchecked;
        }
        else if (first_outputs <= index_row && index_row < first_registers) {
            std::shared_ptr<SinglePin> output = m_outputLists[parent_row][index_row - first_outputs];
            if (output->width() == 1)
                return output->value() ? Qt::Checked : Qt::Unchecked;
        }

        return QVariant();
    }

    if (first_inputs <= index_row && index_row < first_outputs) {
        std::shared_ptr<SinglePin> input = m_inputLists[parent_row][index_row - first_inputs];
        switch (index.column()) {
        case 0: return QString::fromStdString(input->name());
        case 1: return input->width() > 1 ? input->value() : QVariant();
        }
    }
    else if (first_outputs <= index_row && index_row < first_registers) {
        std::shared_ptr<SinglePin> output = m_outputLists[parent_row][index_row - first_outputs];
        switch (index.column()) {
        case 0: return QString::fromStdString(output->name());
        case 1: return output->width() > 1 ? output->value() : QVariant();
        }
    }
    else if (first_registers <= index_row && index_row < size) {
        std::shared_ptr<Register> reg = m_registerLists[parent_row][index_row - first_registers];
        switch (index.column()) {
        case 0: return QString::fromStdString(reg->name());
        case 1: return reg->value();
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
    case id_type::T_INPUT:
    case id_type::T_OUTPUT:
    case id_type::T_REGISTER:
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

    int first_inputs = 0;
    int first_outputs = first_inputs + m_inputLists[device].size();
    int first_registers = first_outputs + m_outputLists[device].size();
    int size = first_registers + m_registerLists[device].size();

    quintptr id;
    if (first_inputs <= row && row < first_outputs) {
        id = itemId(device, id_type::T_INPUT, row - first_inputs);
    }
    else if (first_outputs <= row && row < first_registers) {
        id = itemId(device, id_type::T_OUTPUT, row - first_outputs);
    }
    else if (first_registers <= row && row < size) {
        id = itemId(device, id_type::T_REGISTER, row - first_registers);
    }
    else
        return QModelIndex();

    return createIndex(row, column, id);
}

Qt::ItemFlags DeviceStateModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);

    if (index.column() == 0)
        return flags;

    int device = deviceId(index.internalId());
    if (deviceIdType(index.internalId()) == id_type::T_INPUT) {
        int subDevice = subDeviceId(index.internalId());

        if (m_inputLists[device][subDevice]->width() == 1)
            flags |= Qt::ItemIsUserCheckable;
    }

    if (deviceIdType(index.internalId()) == id_type::T_OUTPUT) {
        int subDevice = subDeviceId(index.internalId());

        if (m_outputLists[device][subDevice]->width() == 1)
            flags |= Qt::ItemIsUserCheckable;
    }

    if (deviceIdType(index.internalId()) == id_type::T_REGISTER)
        flags |= Qt::ItemIsEditable;

    return flags;
}

bool DeviceStateModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::EditRole)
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

    switch (type) {
    case id_type::T_INPUT:
        return false;
    case id_type::T_OUTPUT:
        return false;
    case id_type::T_REGISTER:
        newValue = value.toULongLong(&ok);
        if (!ok)
            return false;
        m_registerLists[device][subDevice]->setValue(newValue);
        emit dataChanged(index, index);
        break;
    }

    return true;
}
