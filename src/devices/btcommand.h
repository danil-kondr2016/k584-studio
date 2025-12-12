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

#include <map>

#include <fmt/format.h>

/** \addtogroup commands
 * @{
 */

/**
 * \brief Декодер команды для блока магистрального приёмопередатчика.
 *
 * Микрокоманда БМПП имеет ширину 8 бит и состоит из двух частей по
 * 4 бита: старшие 4 бита (биты 7-4) отвечают за второй подканал,
 * младшие 4 бита (биты 3-0) - за первый подканал.
 *
 * <table>
 * <caption>Система микрокоманд первого подканала МПП</caption>
 * <tr>
 *  <th>Код микрокоманды</th>
 *  <th>Действия в первом подканале МПП</th>
 * </tr>
 * <tr><td><tt>1111</tt></td><td>НОП *</td></tr>
 * <tr><td><tt>1110</tt></td><td>М1 := РР2</td></tr>
 * <tr><td><tt>1101</tt></td><td>М3 := РР1 := М1</td></tr>
 * <tr><td><tt>1100</tt></td><td>РР1 := М1</td></tr>
 * <tr><td><tt>1011</tt></td><td>М1 := РР1</td></tr>
 * <tr><td><tt>1010</tt></td><td>М1 := РР1</td></tr>
 * <tr><td><tt>1001</tt></td><td>М3 := РР1</td></tr>
 * <tr><td><tt>1000</tt></td><td>РР1 := М3</td></tr>
 * <tr><td><tt>0111</tt></td><td>НОП</td></tr>
 * <tr><td><tt>0110</tt></td><td>М1 := М2</td></tr>
 * <tr><td><tt>0101</tt></td><td>М3 := М1</td></tr>
 * <tr><td><tt>0100</tt></td><td>М1 := М3</td></tr>
 * <tr><td><tt>0011</tt></td><td>НОП</td></tr>
 * <tr><td><tt>0010</tt></td><td>М1 := М3</td></tr>
 * <tr><td><tt>0001</tt></td><td>М3 := М1</td></tr>
 * <tr><td><tt>0000</tt></td><td>НОП</td></tr>
 * </table>
 *
 * <table>
 * <caption>Система микрокоманд второго подканала МПП</caption>
 * <tr>
 *  <th>Код микрокоманды</th>
 *  <th>Действия во втором подканале МПП</th>
 * </tr>
 * <tr><td><tt>1111</tt></td><td>НОП *</td></tr>
 * <tr><td><tt>1110</tt></td><td>М2 := РР1</td></tr>
 * <tr><td><tt>1101</tt></td><td>М3 := РР2 := М2</td></tr>
 * <tr><td><tt>1100</tt></td><td>М2 := РР2 := М3</td></tr>
 * <tr><td><tt>1011</tt></td><td>РР2 := М2</td></tr>
 * <tr><td><tt>1010</tt></td><td>М2 := РР2</td></tr>
 * <tr><td><tt>1001</tt></td><td>М3 := РР2</td></tr>
 * <tr><td><tt>1000</tt></td><td>РР2 := М3</td></tr>
 * <tr><td><tt>0111</tt></td><td>НОП</td></tr>
 * <tr><td><tt>0110</tt></td><td>М2 := М1 ***</td></tr>
 * <tr><td><tt>0101</tt></td><td>М3 := М2</td></tr>
 * <tr><td><tt>0100</tt></td><td>М2 := М3</td></tr>
 * <tr><td><tt>0011</tt></td><td>НОП</td></tr>
 * <tr><td><tt>0010</tt></td><td>М2 := М3</td></tr>
 * <tr><td><tt>0001</tt></td><td>М3 := М2</td></tr>
 * <tr><td><tt>0000</tt></td><td>НОП</td></tr>
 * </table>
 *
 * \note Одновременная выдача М1 := М2 и М2 := М1 запрещена. В K584 Studio
 * соответствующий опкод обрабатывается как неправильная инструкция.
 */
class BTCommand : public CommandDecoder
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
public:
    /**
     * Конструктор декодера микрокоманд.
     *
     * \param deviceId идентификатор микрокоманды
     */
    BTCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

    /**
     * \brief Запрещённый опкод.
     * \details Согласно справочнику Хвоща "Микропроцессоры и микроЭВМ 
     * в системах автоматического управления", одновременная выдача
     * М1 := М2 и М2 := М1 запрещена. Такой выдаче соответствует 
     * код 0b01100110.
     */
    static const CodeWord FORBIDDEN_OPCODE = 0x66;

    /**
     * \brief Наноинструкция БМПП.
     */
    struct Nanoinstruction {
        /**
         * \brief Обозначение источника или приёмника.
         */
        enum class Bus : std::uint8_t {
            NONE, ///< ничего
            M1,   ///< магистраль М1
            M2,   ///< магистраль М2
            M3,   ///< магистраль М3
            R1,   ///< регистр РР1
            R2    ///< регистр РР2
        };

        /// Источник.
        Bus source;
        
        /// Промежуточное хранилище.
        Bus temp;
        
        /// Приёмник.
        Bus dest;

        /**
         * Получить название источника или приёмника.
         *
         * \param bus источник или приёмник
         * \return название
         */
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

    /// \brief Таблица наноинструкций для первого подканала БМПП.
    static std::array<Nanoinstruction, 16> lookup_table_1;
    
    /// \brief Таблица наноинструкций для второго подканала БМПП.
    static std::array<Nanoinstruction, 16> lookup_table_2;

    /// \brief Подготовленное дерево микрокоманд.
    static std::map<std::uint8_t, std::vector<std::uint8_t>> tree_gen;

    virtual int width() const override {return 8;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return "МИ БМПП";
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Mnemonic;
    }

    virtual int mainField() const override {return 0;}

    /**
     * \brief Сгенерировать мнемокод для опкода БМПП.
     * \param opcode опкод БМПП
     * \return мнемокод инструкции БМПП в кодировке UTF-8
     */
    static std::string mnemonics(unsigned opcode);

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
        return 0x10;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value & 0xFF};
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};

/** @} */

#endif // BTCOMMAND_H
