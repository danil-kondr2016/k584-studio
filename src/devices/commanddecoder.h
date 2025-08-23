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

#ifndef COMMANDDECODER_H
#define COMMANDDECODER_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "objectid.h"

#include "codeword.h"

class CommandDecoder
{
private:
    using ObjID = ObjectID::ObjectID;
    ObjID m_objectId;
public:
    CommandDecoder(ObjID objectId) : m_objectId(objectId)
    {}

    enum class FieldType {
        Numeric, Boolean, Mnemonic
    };

    ObjID objectId() const {
        return m_objectId;
    }

    virtual int width() const = 0;

    virtual int fieldCount() const = 0;
    virtual std::string fieldName(int index) const = 0;
    virtual FieldType fieldType(int index) const = 0;
    virtual int mainField() const = 0;

    enum class RepresentationType {
        Default, Decimal, Binary, Hexadecimal, Mnemonic
    };

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type=RepresentationType::Default) const = 0;
    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const = 0;
    virtual CodeWord defaultValue() const = 0;

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const = 0;
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;

    virtual ~CommandDecoder() = default;
};

class BooleanCommandDecoder : public CommandDecoder
{
private:
    using ObjID = ObjectID::ObjectID;
    std::string m_name;
public:
    BooleanCommandDecoder(ObjID deviceId, std::string name="")
        : CommandDecoder(deviceId), m_name(name)
    {}

    virtual int width() const override {return 1;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return m_name;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Boolean;
    };

    virtual int mainField() const override {return 0;}

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        switch (type) {
        case RepresentationType::Default:
        case RepresentationType::Mnemonic:
            return std::to_string(value != 0);
        default:
            return std::to_string((value != 0) ? 1 : 0);
        }
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0]&1;
    }

    virtual CodeWord defaultValue() const override {
        return false;
    };

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value&1};
    };
    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return std::shared_ptr<CommandTree>(nullptr);
    }
};

#endif // COMMANDDECODER_H
