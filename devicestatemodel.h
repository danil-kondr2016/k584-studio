#ifndef DEVICESTATEMODEL_H
#define DEVICESTATEMODEL_H

#include <QAbstractItemModel>

#include "singlepin.h"
#include "command.h"
#include "device.h"

class DeviceStateModel : public QAbstractItemModel
{
    Q_OBJECT
private:
    using PinList = std::vector<std::shared_ptr<SinglePin>>;
    using DeviceList = std::vector<std::shared_ptr<Device>>;
    using RegisterList = std::vector<std::shared_ptr<Register>>;
    DeviceList m_devices;
    std::vector<PinList> m_inputLists, m_outputLists;
    std::vector<RegisterList> m_registerLists;

    enum class id_type {
        T_NONE, T_DEVICE, T_INPUT, T_OUTPUT, T_REGISTER,
    };

    int deviceId(quintptr id) const {
        return (id >> 24) & 0xFF;
    }
    id_type deviceIdType(quintptr id) const {
        return static_cast<id_type>((id >> 20) & 0xF);
    }
    int subDeviceId(quintptr id) const {
        return (id & 0x000FFFFF);
    }

    quintptr itemId(int deviceId, id_type type, int subDeviceId) const {
        quintptr _devId = (deviceId & 0xFF) << 24;
        quintptr _type = ((static_cast<quintptr>(type)) & 0xF) << 20;
        quintptr _subDev = subDeviceId & 0xFFFFF;
        return _devId|_type|_subDev;
    }
public:
    DeviceStateModel(QObject *parent = nullptr);

    void addDevice(std::shared_ptr<Device> device);
    int rowCount(const QModelIndex &parent=QModelIndex()) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
};

#endif // DEVICESTATEMODEL_H
