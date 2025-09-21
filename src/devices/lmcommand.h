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
 *
 * Ширина команды МЛУ составляет 8 бит, старшие 4 бита отвечают за
 * выдачу сигнала на M0, младшие 4 бита - на M1. 
 *
 * <table>
 * <caption id="lm_commands">Команды мультиплексора логических условий</caption>
 * <thead>
 * <tr>
 * <th>Адрес</th>
 * <th>Логическое условие</th>
 * <th>Источник</th>
 * <th>Назначение</th>
 * </tr>
 * </thead>
 * <tbody>
 * <tr><td>0000</td><td>0</td><td>МЛУ</td><td>Логический нуль</td></tr>
 * <tr><td>0001</td><td>1</td><td>МЛУ</td><td>Логическая единица</td></tr>
 * <tr><td>0010</td><td>!ПАЛУ3</td><td>БМП</td><td>Перенос из старшей тетрады</td></tr>
 * <tr><td>0011</td><td>!ПАЛУ2</td><td>БМП</td><td>Перенос из третьей тетрады</td></tr>
 * <tr><td>0100</td><td>!ПАЛУ1</td><td>БМП</td><td>Перенос из второй тетрады</td></tr>
 * <tr><td>0101</td><td>!ПАЛУ0</td><td>БМП</td><td>Перенос из младшей тетрады</td></tr>
 * <tr><td>0110</td><td>!СДЛ1</td><td>БМП</td><td>Инверсный сдвиг влево из регистра РР</td></tr>
 * <tr><td>0111</td><td>!СДП1</td><td>БМП</td><td>Инверсный сдвиг вправо из регистра РР</td></tr>
 * <tr><td>1000</td><td>!СДЛ2</td><td>БМП</td><td>Инверсный сдвиг влево из регистра РРР</td></tr>
 * <tr><td>1001</td><td>!СДП2</td><td>БМП</td><td>Инверсный сдвиг вправо из регистра РРР</td></tr>
 * <tr><td>1010</td><td>!РРР0</td><td>БМП</td><td>Младший бит РРР</td></tr>
 * <tr><td>1011</td><td>!РРР3</td><td>БМП</td><td>Старший бит РРР</td></tr>
 * <tr><td>1100</td><td>!A15</td><td>БМП</td><td>Старший бит шины A АЛУ</td></tr>
 * <tr><td>1101</td><td>!B15</td><td>БМП</td><td>Старший бит шины B АЛУ</td></tr>
 * <tr><td>1110</td><td>!СД</td><td>БМПП</td><td>Инверсный сигнал сопровождения данных</td></tr>
 * <tr><td>1111</td><td>!ППД</td><td>БМПП</td><td>Инверсный сигнал подтверждения приёма данных</td></tr>
 * </tbody>
 * </table>
 *
 * \todo Нужно что-то делать с МЛУ. Что-то мне не нравится, что у меня в документации
 * написано одно, а код делает немного другое. У меня перепутаны M0 и M1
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
