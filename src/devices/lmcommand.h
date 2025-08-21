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

#ifndef LMCOMMAND_H
#define LMCOMMAND_H

#include <QString>

#include "commanddecoder.h"
#include "objectid.h"

class LMCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    LMCommand(ObjID deviceId)
        : CommandDecoder(deviceId)
    {}

    enum ArgumentType {
        Zero, One,
        InvCO3, InvCO2, InvCO1, InvCO0,
        InvWRLFT, InvWRRT, InvXWRLFT, InvXWRRT,
        InvXWR0, InvXWR3, InvA15, InvB15,
        InvDTM, InvDRA,

        ArgumentTypeCount
    };

    virtual int width() const override {return 10;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return "МИ МЛУ";
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Mnemonic;
    }

    virtual int mainField() const override {return 0;}

    static std::string mnemonics(unsigned opcode, bool formatM1=true);

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        switch (type) {
        case RepresentationType::Default:
        case RepresentationType::Mnemonic:
            return mnemonics(value);
        case RepresentationType::Decimal:
            return std::to_string(value);
        case RepresentationType::Hexadecimal:
            return QString("%1").arg(value, 3, 16, QChar('0')).toStdString();
        case RepresentationType::Binary:
            return QString("%1").arg(value, 10, 2, QChar('0')).toStdString();
        }

        throw std::logic_error("invalid type");
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0];
    }

    virtual CodeWord defaultValue() const override {
        return 0;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value};
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};

#endif // LMCOMMAND_H
