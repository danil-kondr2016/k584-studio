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

#ifndef BTCOMMAND_H
#define BTCOMMAND_H

#include "commanddecoder.h"
#include "objectid.h"

#include "codeword.h"

#include <QString>
#include <map>

class BTCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    BTCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

    static const std::uint64_t FORBIDDEN_OPCODE = 0x66;

    struct Nanoinstruction {
        enum class Bus : std::uint8_t {
            NONE, M1, M2, M3, R1, R2
        };

        Bus source, temp, dest;

        static std::string busToString(Bus bus) {
            static std::map<Bus, std::string> names
            {
                {Bus::NONE, ""},
                {Bus::M1,   "М1"},
                {Bus::M2,   "М2"},
                {Bus::M3,   "М3"},
                {Bus::R1,   "РР1"},
                {Bus::R2,   "РР2"}
            };

            return names[bus];
        }
    };

    static std::array<Nanoinstruction, 16> lookup_table_1;
    static std::array<Nanoinstruction, 16> lookup_table_2;

    static bool requiresInput(int opcode) {
        using BUS = Nanoinstruction::Bus;
        int m2 = (opcode >> 4) & 0xf;
        int m1 = opcode & 0xf;

        Nanoinstruction i1 = lookup_table_1[m1];
        Nanoinstruction i2 = lookup_table_2[m2];

        return (i1.source == BUS::M3 || i2.source == BUS::M3);
    }

    static std::map<std::uint8_t, std::vector<std::uint8_t>> tree_gen;

    virtual int width() const override {return 8;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return "МИ БМПП";
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Mnemonic;
    }

    virtual int mainField() const override {return 0;}

    static std::string mnemonics(unsigned opcode);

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
            return QString("%1").arg(value, 2, 16, QChar('0')).toStdString();
        case RepresentationType::Binary:
            return QString("%1").arg(value, 8, 2, QChar('0')).toStdString();
        }

        throw std::logic_error("invalid type");
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0];
    }

    virtual CodeWord defaultValue() const override {
        return 0x10;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value & 0xFF};
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};

#endif // BTCOMMAND_H
