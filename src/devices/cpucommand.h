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
    /// Сокращение для ObjectID::ObjectID.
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
            NOP, ///< нет операции
            SET_NC, ///< установка всех битов в инверсный входной перенос
            ADD, ///< сложение (инструкции АЛУ)
            AND, ///< побитовое И
            OR, ///< побитовое ИЛИ 
            XOR, ///< побитовое Исключающее ИЛИ
            NXOR, ///< побитовое Исключающее ИЛИ-НЕ
            SUM, ///< сложение (прочие инструкции)
            SET, ///< запись значения
            LSL, ///< сдвиг логический левый
            LSR, ///< сдвиг логический правый
            ASL, ///< сдвиг арифметический левый
            ASR, ///< сдвиг арифметический правый
            RSL, ///< сдвиг циклический левый
            RSR, ///< сдвиг циклический правый
        };

        /**
         * \brief Переменная (регистр, шина).
         */
        enum class Variable : std::uint8_t {
            NONE, ///< ничего
            RF0,  ///< РОН0
            RF1,  ///< РОН1
            RF2,  ///< РОН2
            RF3,  ///< РОН3
            RF4,  ///< РОН4
            RF5,  ///< РОН5
            RF6,  ///< РОН6
            RF7,  ///< РОН7
            WR,   ///< РР
            XWR,  ///< РРР
            DO,   ///< шина выхода (ШИНвх)
            WR_XWR, ///< (РР,РРР)
        };

        /**
         * \brief Аргумент (регистр, шина).
         */
        enum class Argument : std::uint8_t {
            NONE, ///< ничего
            RF0,  ///< РОН0
            RF1,  ///< РОН1
            RF2,  ///< РОН2
            RF3,  ///< РОН3
            RF4,  ///< РОН4
            RF5,  ///< РОН5
            RF6,  ///< РОН6
            RF7,  ///< РОН7
            WR,   ///< РР
            XWR,  ///< РРР
            DI    ///< шина входа (ШИНвх)
        };

        /// Операция
        Operation operation;
        /// Приёмник
        Variable target;
        /// Аргумент 1
        Argument arg1 : 4;
        /// Аргумент 2
        Argument arg2 : 4;
        /// Инверсия аргумента 1
        bool inv_arg1 : 1;
        /// Инверсия аргумента 2
        bool inv_arg2 : 1;
        /// Запись РР или РРР на шину адреса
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
        /**
         * \brief Операция.
         */
        enum class Operation  {
            ALU, ///< инструкция АЛУ
            SUM, ///< сумма
            SET, ///< запись значения
            LSL, ///< сдвиг логический левый
            LSR, ///< сдвиг логический правый
            ASL, ///< сдвиг арифметический левый
            ASR, ///< сдвиг арифметический правый
            RSL, ///< сдвиг циклический левый
            RSR, ///< сдвиг циклический правый
        };

        /**
         * \brief Аргумент.
         */
        enum class Argument {
            NONE, ///< ничего
            REG, ///< регистр общего назначения
            WR,  ///< рабочий регистр (РР)
            XWR, ///< расширенный рабочий регистр (РРР)
            DI   ///< шина входа (ШИНвх)
        };

        /**
         * \brief Переменная (регистр-приёмник).
         */
        enum class Variable {
            REG, ///< регистр общего назначения
            WR,  ///< рабочий регистр (РР)
            XWR, ///< расширенный рабочий регистр (РРР)
            DO,  ///< шина выхода (ШИНвых)
            WR_XWR ///< (РР,РРР)
        };

        /// Операция.
        Operation operation;
        /// Аргумент 1.
        Argument arg1;
        /// Аргумент 2.
        Argument arg2;
        /// Переменная.
        Variable target;
        /// Инверсия аргумента 1.
        bool inv_arg1;
        /// Инверсия аргумента 1.
        bool inv_arg2;
        /// Битовое поле в текстовом виде.
        wchar_t bit_field[10];
        /// Запись РР или РРР на шину адреса
        bool wr_to_da;
	/// Описание команды
        wchar_t help[128];
        /// Значение опкода инструкции.
        unsigned bit_value = 0;
        /// Битовая маска инструкции.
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
        /**
         * Конструктор таблицы.
         * \param array инициализатор
         */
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
        /**
         * Конструктор таблицы наноинструкций.
         * \param table таблица описания инструкций
         */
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
