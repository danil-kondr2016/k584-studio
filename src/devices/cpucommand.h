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

#ifndef CPUCOMMAND_H
#define CPUCOMMAND_H

#include "commanddecoder.h"
#include "objectid.h"

#include <map>

/**
 * \brief Декодер микрокоманды блока микропроцессоров.
 */
class CPUCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    /**
     * Конструктор декодера микрокоманды БМП.
     * \param deviceId идентификатор декодера
     */
    CPUCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

    /**
     * \brief Наноинструкция блока микропроцессоров.
     */
    struct Nanoinstruction {
        /**
         * \brief Операция
         */
        enum class Operation : std::uint8_t {
            /**
             * Нет операции.
             */
            NOP, 
            /**
             * Установка всех битов в инверсный входной перенос.
             */
            SET_NC, 
            /**
             * Сложение (инструкции АЛУ).
             */
            ADD, 
            /**
             * Побитовое И.
             */
            AND, 
            /**
             * Побитовое ИЛИ.
             */
            OR, 
            /**
             * Побитовое Исключающее ИЛИ.
             */
            XOR, 
            /**
             * Побитовое Исключающее ИЛИ-НЕ.
             */
            NXOR,
            /**
             * Сложение (прочие инструкции).
             */
            SUM,
            /**
             * Запись значения.
             */
            SET,
            /**
             * Сдвиг логический левый.
             */
            LSL, 
            /**
             * Сдвиг логический правый.
             */
            LSR, 
            /**
             * Сдвиг арифметический левый.
             */
            ASL, 
            /**
             * Сдвиг арифметический правый.
             */
            ASR, 
            /**
             * Сдвиг циклический левый.
             */
            RSL, 
            /**
             * Сдвиг циклический правый.
             */
            RSR,
        };

        /**
         * \brief Переменная (регистр, шина).
         */
        enum class Variable : std::uint8_t {
            /**
             * Ничего.
             */
            NONE, 
            /**
             * РОН0.
             */
            RF0, 
            /**
             * РОН1.
             */
            RF1, 
            /**
             * РОН2.
             */
            RF2,
            /**
             * РОН3.
             */
            RF3, 
            /**
             * РОН4.
             */
            RF4, 
            /**
             * РОН5.
             */
            RF5, 
            /**
             * РОН6.
             */
            RF6,
            /**
             * РОН7.
             */
            RF7,
            /**
             * РР.
             */
            WR, 
            /**
             * РРР.
             */
            XWR, 
            /**
             * Шина выхода (ШИНвх).
             */
            DO,
            /**
             * (РР,РРР).
             */
            WR_XWR,
        };

        /**
         * \brief Аргумент (регистр, шина).
         */
        enum class Argument : std::uint8_t {
            /**
             * Ничего.
             */
            NONE,
            /**
             * РОН0.
             */
            RF0, 
             /**
             * РОН1.
             */
            RF1,
            /**
             * РОН2.
             */
            RF2,
            /**
             * РОН3.
             */
            RF3, 
            /**
             * РОН4.
             */
            RF4, 
            /**
             * РОН5.
             */
            RF5, 
            /**
             * РОН6.
             */
            RF6,
            /**
             * РОН7.
             */
            RF7, 
            /**
             * РР.
             */
            WR, 
            /**
             * РРР.
             */
            XWR, 
            /**
             * Шина входа (ШИНвх).
             */
            DI
        };

        /**
         * \brief Операция
         */
        Operation operation;
        /**
         * \brief Приёмник
         */
        Variable target;
        /**
         * \brief Аргумент 1
         */
        Argument arg1 : 4;
        /**
         * \brief Аргумент 2
         */
        Argument arg2 : 4;
        /**
         * \brief Инверсия аргумента 1
         */
        bool inv_arg1 : 1;
        /**
         * \brief Инверсия аргумента 2
         */
        bool inv_arg2 : 1;
        /**
         * \brief Запись РР или РРР на шину адреса
         */
        bool wr_to_da : 1;

        /**
         * \brief Преобразовать аргумент в строку.
         * \param arg аргумент
         * \param formatRF форматирование номера РОН
         * \result название аргумента в кодировке UTF-8
         */
        static std::string argumentToString(Argument arg, bool formatRF=true) {
            static std::map<Argument, std::string> argumentNames = {
                {Argument::NONE, ""},
                {Argument::RF0,  "РОН0"},
                {Argument::RF1,  "РОН1"},
                {Argument::RF2,  "РОН2"},
                {Argument::RF3,  "РОН3"},
                {Argument::RF4,  "РОН4"},
                {Argument::RF5,  "РОН5"},
                {Argument::RF6,  "РОН6"},
                {Argument::RF7,  "РОН7"},
                {Argument::WR,   "РР"},
                {Argument::XWR,  "РРР"},
                {Argument::DI,   "ШИНвх"}
            };

            static std::map<Argument, std::string> argumentNamesNoRFNumber = {
                {Argument::NONE, ""},
                {Argument::RF0,  "РОН"},
                {Argument::RF1,  "РОН"},
                {Argument::RF2,  "РОН"},
                {Argument::RF3,  "РОН"},
                {Argument::RF4,  "РОН"},
                {Argument::RF5,  "РОН"},
                {Argument::RF6,  "РОН"},
                {Argument::RF7,  "РОН"},
                {Argument::WR,   "РР"},
                {Argument::XWR,  "РРР"},
                {Argument::DI,   "ШИНвх"}
            };

            return formatRF ? argumentNames[arg] : argumentNamesNoRFNumber[arg];
        }

        /**
         * \brief Преобразовать переменную в строку.
         * \param var переменная
         * \param formatRF форматирование номера РОН
         * \result название переменной в кодировке UTF-8
         */
        static std::string variableToString(Variable var, bool formatRF=true) {
            static std::map<Variable, std::string> variableNames = {
                {Variable::NONE, ""},
                {Variable::RF0,  "РОН0"},
                {Variable::RF1,  "РОН1"},
                {Variable::RF2,  "РОН2"},
                {Variable::RF3,  "РОН3"},
                {Variable::RF4,  "РОН4"},
                {Variable::RF5,  "РОН5"},
                {Variable::RF6,  "РОН6"},
                {Variable::RF7,  "РОН7"},
                {Variable::WR,   "РР"},
                {Variable::XWR,  "РРР"},
                {Variable::DO,   "ШИНвых"},
                {Variable::WR_XWR, "(РР,РРР)"}
            };

            static std::map<Variable, std::string> variableNamesNoRFNumber = {
                {Variable::NONE, ""},
                {Variable::RF0,  "РОН"},
                {Variable::RF1,  "РОН"},
                {Variable::RF2,  "РОН"},
                {Variable::RF3,  "РОН"},
                {Variable::RF4,  "РОН"},
                {Variable::RF5,  "РОН"},
                {Variable::RF6,  "РОН"},
                {Variable::RF7,  "РОН"},
                {Variable::WR,   "РР"},
                {Variable::XWR,  "РРР"},
                {Variable::DO,   "ШИНвых"},
                {Variable::WR_XWR, "(РР,РРР)"}
            };

            return formatRF ? variableNames[var] : variableNamesNoRFNumber[var];
        }
    };

    /**
     * \brief Описание инструкции для создания дерева микроинструкций и 
     * таблицы наноинструкций. 
     */
    struct InstructionDescription {
        enum class Operation  {
            /**
             * Инструкция АЛУ.
             */
            ALU, 
            /**
             * Сумма.
             */
            SUM, 
            /**
             * Запись значения.
             */
            SET, 
            /**
             * Сдвиг логический левый.
             */
            LSL, 
            /**
             * Сдвиг логический правый.
             */
            LSR, 
            /**
             * Сдвиг арифметический левый.
             */
            ASL, 
            /**
             * Сдвиг арифметический правый.
             */
            ASR, 
            /**
             * Сдвиг циклический левый.
             */
            RSL, 
            /**
             * Сдвиг циклический правый.
             */
            RSR,
        };

        /**
         * \brief Аргумент.
         */
        enum class Argument {
            /**
             * Ничего.
             */
            NONE, 
            /**
             * Регистр общего назначения.
             */
            REG,
            /**
             * Рабочий регистр (РР).
             */
            WR, 
            /**
             * Расширенный рабочий регистр (РРР).
             */
            XWR, 
            /**
             * Шина входа (ШИНвх).
             */
            DI
        };

        enum class Variable {
            /**
             * Регистр общего назначения.
             */
            REG,
            /**
             * Рабочий регистр (РР).
             */
            WR, 
            /**
             * Расширенный рабочий регистр (РРР).
             */
            XWR,
            /**
             * Шина выхода (ШИНвых).
             */
            DO, 
            /**
             * (РР,РРР).
             */
            WR_XWR
        };

        /**
         * \brief Операция.
         */
        Operation operation;
        /**
         * \brief Аргумент 1.
         */
        Argument arg1;
        /**
         * \brief Аргумент 2.
         */
        Argument arg2;
        /**
         * \brief Переменная.
         */
        Variable target;
        /**
         * \brief Инверсия аргумента 1.
         */
        bool inv_arg1;
        /**
         * \brief Инверсия аргумента 1.
         */
        bool inv_arg2;
        /**
         * \brief Битовое поле в текстовом виде.
         */
        wchar_t bit_field[10];
        /**
         * \brief Запись РР или РРР на шину адреса
         */
        bool wr_to_da;
        wchar_t help[128];
        /**
         * \brief Значение опкода инструкции.
         */
        unsigned bit_value = 0;
        /**
         * \brief Битовая маска инструкции.
         */
        unsigned bit_mask = 0;
    };

    /**
     * \brief Количество типов инструкций.
     */
    static const int instruction_kinds = 50;

    /**
     * \brief Таблица описания инструкций.
     */
    class InstructionDescriptionTable : public std::array<InstructionDescription, instruction_kinds>
    {
    public:
        InstructionDescriptionTable(std::initializer_list<InstructionDescription> array);
    };

    /**
     * \brief Таблица наноинструкций.
     */
    class NanoinstructionTable : public std::array<Nanoinstruction, 512>
    {
    private:
        /**
         * \brief Сгенерировать наноинструкции по описанию.
         * \param descr описание наноинструкции
         */
        void generateNanoinstruction(InstructionDescription &descr);
    public:
        NanoinstructionTable(InstructionDescriptionTable &table);
    };

    /**
     * \brief Набор инструкции
     */
    static InstructionDescriptionTable instruction_set;
    /**
     * \brief Таблица наноинструкций
     */
    static const NanoinstructionTable lookup_table;

    /**
     * \brief Получить мнемокод инструкции.
     * \param command опкод инструкции
     * \param formatRF форматирование номера РОН
     * \param formatOp форматирование оператора для операций АЛУ
     * \result мнемокод инструкции в кодировке UTF-8
     */
    static std::string mnemonics(unsigned command, bool formatRF=true, bool formatOp=true);

    virtual int fieldCount() const override {
        return 1;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index is out of range");

        return FieldType::Mnemonic;
    }

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index is out of range");

        return "МИ БМП";
    }

    virtual int mainField() const override {return 0;}

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override;

    virtual int width() const override {
        return 9;
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0] & 0x1FF;
    }

    virtual CodeWord defaultValue() const override {
        return 136;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value & 0x1FF};
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};


#endif // CPUCOMMAND_H
