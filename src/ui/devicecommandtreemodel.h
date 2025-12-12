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

/** \addtogroup ui
 * @{
 */

/**
 * \brief Модель дерева команд.
 */
class DeviceCommandTreeModel : public QAbstractItemModel
{
    Q_OBJECT
    /// Деревья команд.
    std::vector<std::shared_ptr<CommandTree>> m_commands;
public:
    /**
     * Конструктор модели.
     * \param parent объект-родитель
     */
    explicit DeviceCommandTreeModel(QObject *parent = nullptr);

    /**
     * \brief Добавить дерево команд устройства.
     * \param device ссылка на устройство
     */
    void addDevice(std::shared_ptr<Device> device);
    /**
     * \brief Количество строк.
     * \param parent индекс родительского элемента
     */
    int rowCount(const QModelIndex &parent) const override;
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
     * \brief Получить список MIME-типов модели.
     * \result список из одного элемента:
     * \p application/vnd.k584-studio.command
     */
    QStringList mimeTypes() const override;
    /**
     * \brief Сформировать пакет данных для отправки в модель
     * ComputerCodeModel (при перетаскивании команд).
     *
     * Пакет данных имеет тип \p application/vnd.k584-studio.command
     * и содержит данные следующего формата:
     * - идентификатор декодера команд: uint32
     * - опкод: uint64
     * \param indexes перетаскиваемые элементы
     * \result пакет данных
     */
    QMimeData *mimeData(const QModelIndexList &indexes) const override;
};

/** @} */

#endif // DEVICECOMMANDTREEMODEL_H
