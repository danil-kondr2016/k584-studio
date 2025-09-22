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

#ifndef IODEVICE_H
#define IODEVICE_H

#include <cstdint>
#include <vector>

/** \addtogroup data
 * @{
 */

/**
 * \brief Интерфейс для устройств ввода-вывода. 
 * 
 * Введён для абстрагирования от
 * конкретных деталей реализации.
 */
class IODevice
{
public:
    /**
     * \brief Является ли устройство последовательным.
     * \note Последовательное устройство не поддерживает произвольного доступа.
     *
     * \return true, если последовательное, false - если поддерживается
     * произвольный доступ.
     */
    virtual bool isSequential() const = 0;
    
    /**
     * \brief Размер данных, имеющихся в устройстве, или размер открытого файла.
     *
     * \return размер файла или данных, имеющихся в устройстве
     */
    virtual int64_t size() const = 0;
    
    /**
     * \brief Считать заданное количество байт из устройства.
     * 
     * \param[in,out] data буфер, принимающий данные
     * \param maxSize максимальный размер буфера
     * \return количество байт, считанных в буфер
     */
    virtual int64_t read(char *data, int64_t maxSize) = 0;
    
    /**
     * \brief Считать заданное количество байт из устройства.
     *
     * \param maxSize максимальное количество байт, которые нужно считать
     * \return массив байт, считанных из устройства
     */
    virtual std::vector<uint8_t> read(int64_t maxSize) = 0;

    /**
     * \brief Считать все данные из устройства.
     *
     * \return массив байт, считанных из устройства
     */
    virtual std::vector<uint8_t> readAll() = 0;
    
    /**
     * \brief Записать байты в устройство.
     *
     * \param[in] data указатель на массив байт, которые надо записать
     * \param size размер массива байт
     * \return количество байт, записанных в устройство
     */
    virtual int64_t write(const char *data, int64_t size) = 0;
    
    /**
     * Виртуальный деструктор по умолчанию.
     */
    virtual ~IODevice() = default;
};

/** @} */

#endif // IODEVICE_H
