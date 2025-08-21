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

#ifndef MPCCOMMAND_H
#define MPCCOMMAND_H

#include <vector>
#include <string>

#include "commanddecoder.h"

#include <map>

class MPCCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    static const int R_FIELD_MASK = 3;

    static const int A_FIELD_MASK = 0x3FF;
    static const int A_FIELD_SHIFT = 2;

    static const int F_FIELD_SHIFT = 12;
    static const int F_FIELD_MASK = 3;

    MPCCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

    struct Nanoinstruction {
        enum class Operation : std::uint8_t {
            NONE, ADM, ADS, ATR, ATM, ATS, PT, APS,
            OUT, PTR, AB, MPS, IN
        };

        Operation command;
        std::uint8_t offset;
        std::uint16_t mask;
        bool uses_register;

        static std::string operationToString(Operation op) {
            static std::map<Operation, std::string> operationNames = {
                {Operation::NONE, ""},
                {Operation::ADM,  "АДМ"},
                {Operation::ADS,  "АДС"},
                {Operation::ATR,  "АТР"},
                {Operation::ATM,  "АТМ"},
                {Operation::ATS,  "АТС"},
                {Operation::PT,   "ПТ"},
                {Operation::APS,  "АПС"},
                {Operation::OUT,  "Вых"},
                {Operation::PTR,  "ПТР"},
                {Operation::AB,   "АБ"},
                {Operation::MPS,  "ВМП"},
                {Operation::IN,   "Вх"}
            };

            return operationNames[op];
        }
    };

    static const std::array<Nanoinstruction, 32> lookup_table;

    virtual int width() const override {
        return 14;
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;

    virtual int fieldCount() const override {
        return 2;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return FieldType::Mnemonic;
        case 1:;
        }

        return FieldType::Numeric;
    }

    virtual int mainField() const override {return 0;}

    virtual std::string fieldName(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return "МИ БМУ";
        case 1: return "Адрес БМУ";
        }

        return "";
    }

    static std::string mnemonics(unsigned command);

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override;

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override;

    virtual CodeWord defaultValue() const override {
        return 0x2000;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override;
};

#endif // MPCCOMMAND_H
