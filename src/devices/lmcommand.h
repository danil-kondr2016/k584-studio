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

#include <fmt/format.h>

#include "commanddecoder.h"
#include "objectid.h"

/**
 * \brief Декодер команды для мультиплексора логических условий.
 */
class LMCommand : public CommandDecoder
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
public:
    /// Конструктор декодера.
    /// \param deviceId идентификатор декодера команды
    LMCommand(ObjID deviceId)
        : CommandDecoder(deviceId)
    {}

    /**
     * \brief Тип аргумента.
     */
    enum ArgumentType {
        Zero, ///< 0
        One,  ///< 1
        InvCO3, ///< !ПАЛУ3
        InvCO2, ///< !ПАЛУ2
        InvCO1, ///< !ПАЛУ1
        InvCO0, ///< !ПАЛУ0
        InvWRLFT, ///< !СДЛ1
        InvWRRT, ///< !СДП1
        InvXWRLFT, ///< !СДЛ2
        InvXWRRT, ///< !СДП2
        InvXWR0, ///< !РРР0
        InvXWR3, ///< !РРР3
        InvA15, ///< !A15
        InvB15, ///< !B15
        InvDTM, ///< !СД
        InvDRA, ///< !ППД2

        ArgumentTypeCount
    };

    virtual int width() const override {return 8;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return "МИ МЛУ";
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Mnemonic;
    }

    virtual int mainField() const override {return 0;}

    /**
     * \brief Получить мнемокод инструкции мультиплексора логических условий.
     * \param opcode опкод микроинструкции
     * \param formatM1 формирование команды для M1
     * \result мнемокод инструкции МЛУ в кодировке UTF-8
     */
    static std::string mnemonics(unsigned opcode, bool formatM1=true);

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        switch (type) {
        case RepresentationType::Default:
        case RepresentationType::Mnemonic:
            return mnemonics(value);
        case RepresentationType::Decimal:
            return std::to_string(value);
        case RepresentationType::Hexadecimal:
            return fmt::format("{1:0{0}x}", 2, value);
        case RepresentationType::Binary:
            return fmt::format("{1:0{0}b}", 8, value);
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
