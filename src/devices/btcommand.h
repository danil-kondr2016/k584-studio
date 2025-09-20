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

/**
 * \brief Декодер команды для блока магистрального приёмопередатчика.
 */
class BTCommand : public CommandDecoder
{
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
     * \details Согласно Хвощу, одновременная выдача М1 := М2 и М2 := М1
     * запрещена. Такой выдаче соответствует код 0b01100110.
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
            /**
             * Ничего.
             */
            NONE, 
            
            /**
             * Магистраль М1.
             */
            M1, 
            
            /**
             * Магистраль М2.
             */
            M2, 
            
            /**
             * Магистраль М3.
             */
            M3, 
            
            /**
             * Регистр РР1.
             */
            R1, 
            
            /**
             * Регистр РР2.
             */
            R2
        };

        /**
         * Источник.
         */
        Bus source;
        
        /**
         * Промежуточное хранилище.
         */
        Bus temp;
        
        /**
         * Приёмник.
         */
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

    /**
     * \brief Таблица наноинструкций для первого подканала БМПП.
     */
    static std::array<Nanoinstruction, 16> lookup_table_1;
    
    /**
     * \brief Таблица наноинструкций для второго подканала БМПП.
     */
    static std::array<Nanoinstruction, 16> lookup_table_2;

    /**
     * \brief Подготовленное дерево микрокоманд.
     */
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

#endif // BTCOMMAND_H
