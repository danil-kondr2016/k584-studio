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

namespace ObjectID {

enum class ObjectID : std::uint32_t {};

const ObjectID NullObject = ObjectID(0);

enum class Type
{
    Device,
    Bus,
    Input,
    Output,
    Register,
    CommandFieldDecoder,
    CommandInput
};

static inline ObjectID Create(int device, Type type, int subDevice)
{
    return static_cast<ObjectID>(((device & 0xFFFF) << 16)
    | ((static_cast<int>(type) & 0xF) << 12)
        | (subDevice & 0xFFF));
}

static inline int GetDevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) >> 16) & 0xFFFF;
}

static inline Type GetObjectType(ObjectID objectId)
{
    return static_cast<Type>((static_cast<std::uint32_t>(objectId) >> 12) & 0xF);
}

static inline int GetSubdevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) & 0xFFF);
}

};

#endif // OBJECTID_H
