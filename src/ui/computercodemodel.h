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

#ifndef COMPUTERCODEMODEL_H
#define COMPUTERCODEMODEL_H

#include <QAbstractItemModel>
#include <QObject>
#include <QBitArray>
#include <QVector>
#include <QMap>

#include "computerrunner.h"

#include "data/k584dataadapter.h"
#include "devices/computer.h"
#include "devices/fullmicrocodeworddecoder.h"
#include "devices/readonlymemory.h"
#include "devices/objectid.h"
#include "devices/codeword.h"

#include <QList>

/** \addtogroup ui
 * @{
 */

/**
 * \brief Модель данных для ПЗУ компьютера.
 *
 * Используется вместе с QTreeView для формирования таблицы и заполнения
 * её данными, а также для редактирования данных с использованием
 * графического интерфейса.
 *
 * \see MainWindow
 */
class ComputerCodeModel : public QAbstractItemModel
{
    Q_OBJECT

    /// Компьютер.
    Computer *m_Computer;
    /// Исполнитель кода компьютера.
    ComputerRunner *m_Runner;
    /// ПЗУ компьютера.
    ReadOnlyMemory *m_ROM;
    /// Декодер полного кодового слова компьютера.
    FullMicrocodeWordDecoder *m_Decoder;
    /// Адаптер данных для импорта файлов K584.
    std::unique_ptr<K584DataAdapter> m_DataAdapter;

    /// Флаг режима вставки.
    bool m_insertMode;
public:
    /**
     * Конструктор модели.
     * \param computer компьютер
     * \param runner исполнитель кода
     * \param parent объект-родитель
     */
    explicit ComputerCodeModel(Computer *computer, ComputerRunner *runner, QObject *parent = nullptr);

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
     * \brief Получить данные заголовка.
     * \param section номер строки или столбца
     * \param orientation ориентация
     * \param role роль данных
     * \result данные заголовка
     */
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    /**
     * \brief Заменить данные.
     * \param index индекс элемента
     * \param value значение элемента
     * \param role роль данных
     * \result true, если замена произведена, false - если нет
     */
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    /**
     * \brief Получить флаги элемента.
     * \param index индекс элемента
     * \result флаги элемента
     */
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    /**
     * \brief Можно ли вставить данные в модель.
     * \details Данные могут быть следующих типов:
     * - \p application/vnd.k584-studio.command - команда
     * - \p application/vnd.k584-studio.clipboard - элементы в буфере обмена
     * \param data данные с MIME-типом
     * \param action действие по вставке
     * \param row строка
     * \param column столбец
     * \param parent родительский объект
     * \result true, если можно вставить, false - если нельзя
     */
    bool canDropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) const override;
    /**
     * \brief Вставить данные в модель.
     * \param data данные с MIME-типом
     * \param action действие по вставке
     * \param row строка
     * \param column столбец
     * \param parent родительский объект
     * \result true, если данные вставлены, false - если нет
     */
    bool dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) override;

    /**
     * \brief Изменить опкод устройства.
     * \param address адрес
     * \param objectId идентификатор декодера микрокоманды
     * \param opcode опкод
     */
    void setOpcode(int address, ObjectID::ObjectID objectId, CodeWord opcode);
    /**
     * \brief Включить или выключить режим вставки.
     * \param mode true, если режим вставки включается, false - если выключается
     */
    void setInsertMode(bool mode) {
        m_insertMode = mode;
    }

    /**
     * \brief Удалить инструкции.
     * \param items адреса удаляемых инструкций
     */
    void deleteItems(std::set<int> items);
    /**
     * \brief Скопировать элементы в буфер обмена.
     * \details При копировании элементы записываются в заданном
     * порядке, элементам присваивается тип \p application/vnd.k584-studio.clipboard .
     *
     * Формат данных:
     * - количество элементов N: uint32
     * - N элементов следующего формата:
     *   <ul>
     *      <li>полное кодовое слово: uint64</li>
     *      <li>комментарий: строка (длина m uint32 и m символов UTF-16)</li>
     *      <li>наличие точки останова: uint8</li>
     *   </ul>
     * \param items адреса копируемых инструкций
     */
    void copyItems(QList<int> items);

public Q_SLOTS:
    /**
     * Вызывается при прекращении исполнения. Обновляет состояние
     * курсора.
     */
    void onExecutionTerminated();

    /**
     * \brief Очистить код.
     */
    void clearCode();
    /**
     * \brief Загрузить файл K584 в микроЭВМ.
     * \param path путь к файлу
     */
    void loadFile(QString path);
    /**
     * \brief Сохранить код в файл.
     * \param path путь к файлу
     */
    void saveIntoFile(QString path);

Q_SIGNALS:
    /**
     * \brief Сигнал "Строки вставлены".
     * \param start начальный адрес
     * \param count количество вставленных строк
     */
    void linesPasted(int start, int count);

    /**
     * \brief Сигнал "Код загружен".
     */
    void codeLoaded();
    /**
     * \brief Сигнал "Файл загружен".
     * \param file путь к файлу
     */
    void fileLoaded(QString file);
};

/** @} */

#endif // COMPUTERCODEMODEL_H
