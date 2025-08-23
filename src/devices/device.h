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

#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

#include "namedvalue.h"
#include "singlepin.h"
#include "register.h"
#include "commanddecoder.h"
#include "objectid.h"

class Device
{
private:
    using ObjID = ObjectID::ObjectID;
    ObjID m_objectId;
public:
    Device(ObjID objectId) : m_objectId(objectId)
    {}

    ObjID objectId() const {
        return m_objectId;
    }

    virtual std::string name() const = 0;
    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const = 0;
    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const = 0;
    virtual std::vector<std::shared_ptr<Register>> registers() const = 0;

    virtual std::shared_ptr<CommandDecoder> command() const = 0;

    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const = 0;
    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const = 0;
    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const = 0;

    virtual bool execute() = 0;
    virtual void reset() = 0;

    virtual ~Device() = default;
};

#endif // DEVICE_H
