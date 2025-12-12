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

/** \addtogroup ui
 * @{
 */

/**
 * \brief Модель состояния компьютера.
 */
class ComputerStateModel : public QAbstractItemModel
{
    Q_OBJECT
private:
    /// Внутренний тип: список именованных значений.
    using NamedValueList = std::vector<std::shared_ptr<NamedValue>>;

    /// Названия устройств.
    std::vector<QString> m_deviceNames;
    /// Значения состояния компьютера.
    std::vector<std::shared_ptr<NamedValue>> m_computerStateValues;
    /// Значения состояния устройств.
    std::vector<NamedValueList> m_deviceStates;

    /**
     * \brief Тип элемента модели состояния.
     */
    enum class id_type {
        T_NONE, ///< ничего
        T_DEVICE, ///< устройство
        T_STATE, ///< элемент состояния устройства
        T_COMPUTER_STATE ///< элемент состояния компьютера
    };

    /**
     * \brief Получить идентификатор устройства.
     * \param id идентификатор элемента модели состояния
     * \result идентификатор устройства
     */
    int deviceId(quintptr id) const {
        return (id >> 16) & 0xFFFF;
    }
    /**
     * \brief Получить тип идентификатора.
     * \param id идентификатор элемента модели состояния
     * \result тип идентификатора
     */
    id_type deviceIdType(quintptr id) const {
        return static_cast<id_type>((id >> 12) & 0xF);
    }
    /**
     * \brief Получить идентификатор составной части.
     * \param id идентификатор элемента модели состояния
     * \result идентификатор составной части
     */
    int subDeviceId(quintptr id) const {
        return (id & 0x00000FFF);
    }

    /**
     * \brief Сконструировать идентификатор элемента модели состояния.
     * \param deviceId идентификатор устройства
     * \param type тип идентификатора
     * \param subDeviceId идентификатор составной части
     * \result идентификатор элемента модели состояния
     */
    quintptr itemId(int deviceId, id_type type, int subDeviceId) const {
        quintptr _devId = (deviceId & 0xFFFF) << 16;
        quintptr _type = ((static_cast<quintptr>(type)) & 0xF) << 12;
        quintptr _subDev = subDeviceId & 0xFFF;
        return _devId|_type|_subDev;
    }
public:
    /**
     * Конструктор модели.
     * \param parent объект-родитель
     */
    ComputerStateModel(QObject *parent = nullptr);

    /**
     * \brief Добавить устройство.
     * \param device ссылка на устройство
     */
    void addDevice(std::shared_ptr<Device> device);
    /**
     * \brief Добавить значение состояния компьютера.
     * \param computerStateValue ссылка на значение
     */
    void addComputerStateValue(std::shared_ptr<NamedValue> computerStateValue);
    /**
     * \brief Количество строк.
     * \param parent индекс родительского элемента
     */
    int rowCount(const QModelIndex &parent=QModelIndex()) const override;
    /**
     * \brief Количество столбцов.
     * \param parent индекс родительского элемента
     */
    int columnCount(const QModelIndex &parent) const override;
    /**
     * \brief Получить данные.
     * \param index индекс элемента
     * \param role роль данных
     * \result данные или пустой объект QVariant
     */
    QVariant data(const QModelIndex &index, int role) const override;
    /**
     * \brief Родительский элемент.
     * \param child индекс элемента
     * \result индекс родительского элемента (пустой QModelIndex)
     */
    QModelIndex parent(const QModelIndex &child) const override;
    /**
     * \brief Получить индекс элемента.
     * \param row строка
     * \param column столбец
     * \param parent индекс родительского элемента
     * \result индекс элемента
     */
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;

    /**
     * \brief Получить флаги элемента.
     * \param index индекс элемента
     * \result флаги элемента
     */
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    /**
     * \brief Заменить данные.
     * \param index индекс элемента
     * \param value значение элемента
     * \param role роль данных
     * \result true, если замена произведена, false - если нет
     */
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

public Q_SLOTS:
    /**
     * Вызывается при прекращении исполнения. Обновляет
     * значения состояния.
     */
    void onExecutionTerminated();
};

/** @} */

#endif // COMPUTERSTATEMODEL_H
