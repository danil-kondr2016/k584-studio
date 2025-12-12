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

#ifndef OBJECTID_H
#define OBJECTID_H

#include <cstdint>

/** \addtogroup devices
 * @{
 */

/**
 * \namespace ObjectID
 * \brief Идентификаторы объектов.
 * \details Каждому устройству, каждой составной части устройства и
 * каждому декодеру команд присваивается свой идентификатор.
 * Идентификатор объекта является 32-битным целым беззнаковым числом
 * и состоит из следующих полей:
 *
 * \li Биты 31-20: номер устройства в системе;
 * \li Биты 19-16: тип объекта:
 * <ul>
 * <li>тип 0 - устройство;</li>
 * <li>тип 1 - шина микроЭВМ;</li>
 * <li>тип 2 - вход;</li>
 * <li>тип 3 - выход;</li>
 * <li>тип 4 - регистр;</li>
 * <li>тип 5 - декодер микрокоманды;</li>
 * <li>тип 6 - шина инструкций;</li>
 * </ul>
 * \li Биты 15-0: номер составной части устройства, уникален в рамках
 * устройства и типа объекта.
 *
 * \note На практике идентификаторы присваиваются устройствам и
 * декодерам микрокоманд, притом для декодеров они используются чаще,
 * чем для устройств.
 *
 * \todo упорядочить присвоение идентификаторов устройства
 *
 * @{
 */
namespace ObjectID {

/**
 * \brief Идентификатор объекта.
 */
enum class ObjectID : std::uint32_t {};

/// Нулевой объект.
const ObjectID NullObject = ObjectID(0);

/// Тип объекта
enum class Type
{
    Device, ///< устройство
    Bus, ///< шина микроЭВМ
    Input, ///< вход устройства
    Output, ///< выход устройства
    Register, ///< регистр устройства
    CommandFieldDecoder, ///< декодер микрокоманд устройства
    CommandInput ///< вход микрокоманды устройства
};

/**
 * \brief Сконструктировать идентификатор объекта.
 * \param device номер устройства в системе
 * \param type тип объекта
 * \param subDevice номер составной части устройства
 * \result идентификатор объекта.
 */
static inline ObjectID Create(int device, Type type, int subDevice)
{
    return static_cast<ObjectID>(((device & 0xFFFF) << 16)
    | ((static_cast<int>(type) & 0xF) << 12)
        | (subDevice & 0xFFF));
}

/**
 * \brief Получить номер устройства в системе.
 * \param objectId идентификатор объекта
 */
static inline int GetDevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) >> 16) & 0xFFFF;
}

/**
 * \brief Получить тип объекта.
 * \param objectId идентификатор объекта
 */
static inline Type GetObjectType(ObjectID objectId)
{
    return static_cast<Type>((static_cast<std::uint32_t>(objectId) >> 12) & 0xF);
}

/**
 * \brief Получить номер составной части устройства.
 * \param objectId идентификатор объекта
 */
static inline int GetSubdevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) & 0xFFF);
}

};

/** @} */
/** @} */

#endif // OBJECTID_H
