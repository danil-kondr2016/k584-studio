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

/** \addtogroup commands
 * @{
 */

/**
 * \brief Декодер микрокоманды блока микропроцессоров.
 *
 * Управление блоком микропроцессоров осуществляется девятиразрядными
 * кодами микрокоманд, содержащими три поля:
 * \li 4-разрядное поле OP, задающее арифметические или логические
 * операции АЛУ (см. таблицу \ref cpu_op "кодировки поля OP").
 * \li 2-разрядное поле D, служащее для расширения числа возможных
 * микрокоманд;
 * \li 3-разрядное поле S, определяющее номер используемого регистра
 * общего назначения (см. таблицу \ref cpu_s "выбора регистра общего назначения").
 * 
 * <table>
 * <caption id="cpu_op">Кодировка поля управления АЛУ БИС К584ВМ1</caption>
 * <tr>
 *  <th rowspan="2" colspan="3">Код микрокоманды</th>
 *  <th colspan="2">Арифметические операции</th>
 *  <th>Логические операции</th>
 * </tr>
 * <tr>
 *  <th colspan="2">OP3=0</th>
 *  <th>OP3=1</th>
 * </tr>
 * <tr>
 *  <th>OP2</th>
 *  <th>OP1</th>
 *  <th>OP0</th>
 *  <th>CI=1</th>
 *  <th>CI=0</th>
 *  <th>CI=X</th>
 * </tr>
 *  <tr><td>0</td><td>0</td><td>0</td><td>0000</td><td>1111</td><td>A and B</td></tr>
 *  <tr><td>0</td><td>0</td><td>1</td><td>B - A</td><td>B - A - 1</td><td>A xor B</td></tr>
 *  <tr><td>0</td><td>1</td><td>0</td><td>A - B</td><td>A - B - 1</td><td>!(A xor B)</td></tr>
 *  <tr><td>0</td><td>1</td><td>1</td><td>A + B + 1</td><td>A + B</td><td>!A and B</td></tr>
 *  <tr><td>1</td><td>0</td><td>0</td><td>B + 1</td><td>B</td><td>A and !B</td></tr>
 *  <tr><td>1</td><td>0</td><td>1</td><td>!B + 1</td><td>!B</td><td>A or !B</td></tr>
 *  <tr><td>1</td><td>1</td><td>0</td><td>A + 1</td><td>A</td><td>!A or B</td></tr>
 *  <tr><td>1</td><td>1</td><td>1</td><td>!A + 1</td><td>!A</td><td>A or B</td></tr>
 * <tr>
 * <td colspan="6"><p>Примечание: X принимает значение 0 или 1</p></td>
 * </tr>
 * </table>
 *
 * <table>
 * <caption id="cpu_s">Выбор регистров общего назначения</caption>
 *  <tr>
 *   <th colspan="3">Кодировка S-поля</th>
 *   <th rowspan="2">Используемый РОНX</th>
 *  </tr>
 *  <tr>
 *   <th>0</th>
 *   <th>1</th>
 *   <th>2</th>
 *  </tr>
 *  <tr><td>0</td><td>0</td><td>0</td><td>РОН0</td></tr>
 *  <tr><td>0</td><td>0</td><td>1</td><td>РОН1</td></tr>
 *  <tr><td>0</td><td>1</td><td>0</td><td>РОН2</td></tr>
 *  <tr><td>0</td><td>1</td><td>1</td><td>РОН3</td></tr>
 *  <tr><td>1</td><td>0</td><td>0</td><td>РОН4</td></tr>
 *  <tr><td>1</td><td>0</td><td>1</td><td>РОН5</td></tr>
 *  <tr><td>1</td><td>1</td><td>0</td><td>РОН6</td></tr>
 *  <tr><td>1</td><td>1</td><td>1</td><td>РОН7</td></tr>
 * </table>
 *
 * <table>
 * <caption id="cpu_commands">Система микрокоманд ЦПЭ К584ВМ1</caption>
 *  <tr>
 *   <th>Группа</th>
 *   <th>Номер</th>
 *   <th>9-разрядный код микрооперации</th>
 *   <th>Операция</th>
 *  </tr>
 *  <tr><td rowspan="8">1</td><td>1</td><td>**** 00 РОН</td><td>РОН := РОН н РР</td></tr>
 *  <tr><td>2</td><td>**** 01 РОН</td><td>РР := РОН н РР</td></tr>
 *  <tr><td>3</td><td>**** 11 000</td><td>ШИНвых := ШИНвх н РР</td></tr>
 *  <tr><td>4</td><td>**** 11 001</td><td>РР := ШИНвх н РР</td></tr>
 *  <tr><td>5</td><td>**** 11 011</td><td>РР := ШИНвх н РРР</td></tr>
 *  <tr><td>6</td><td>**** 11 100</td><td>РРР := ШИНвх н РР</td></tr>
 *  <tr><td>7</td><td>**** 11 110</td><td>РРР := ШИНвх н РРР</td></tr>
 *  <tr><td>8</td><td>**** 11 111</td><td>ШИНвых := ШИНвх н РРР</td></tr>
 *  <tr><td rowspan="12">2</td><td>9</td><td>0011 10 РОН</td><td>РРР := РОН + РР + П</td></tr>
 *  <tr><td>10</td><td>0100 10 РОН</td><td>РР := РОН + ШИНвх + П</td></tr>
 *  <tr><td>11</td><td>0101 10 РОН</td><td>РРР := РОН + ШИНвх + П</td></tr>
 *  <tr><td>12</td><td>0111 10 РОН</td><td>РОН := РОН + ШИНвх + П</td></tr>
 *  <tr><td>13</td><td>1100 10 РОН</td><td>РР := РОН + РРР + П</td></tr>
 *  <tr><td>14</td><td>1101 10 РОН</td><td>РРР := РОН + РРР + П</td></tr>
 *  <tr><td>15</td><td>1110 10 РОН</td><td>РОН := РРР + П</td></tr>
 *  <tr><td>16</td><td>0011 11 010</td><td>РРР := РР + ШИНвх + П</td></tr>
 *  <tr><td>17</td><td>0111 11 010</td><td>ШИНвых := РР + ШИНвх + П</td></tr>
 *  <tr><td>18</td><td>1100 11 010</td><td>РР := РРР + ШИНвх + П</td></tr>
 *  <tr><td>19</td><td>1101 11 010</td><td>РРР := РРР + ШИНвх + П</td></tr>
 *  <tr><td>20</td><td>1110 11 010</td><td>ШИНвых := РРР + П</td></tr>
 *  <tr><td rowspan="8">3</td><td>21</td><td>1111 10 РОН</td><td>РОН := ШИНвх</td></tr>
 *  <tr><td>22</td><td>0000 10 РОН</td><td>ШИНвых := РОН</td></tr>
 *  <tr><td>23</td><td>0001 10 РОН</td><td>РРР := РОН</td></tr>
 *  <tr><td>24</td><td>0110 10 ХХХ</td><td>РР := ШИНвх</td></tr>
 *  <tr><td>25</td><td>0110 11 010</td><td>РР := ШИНвх</td></tr>
 *  <tr><td>26</td><td>0001 11 010</td><td>РРР := ШИНвх</td></tr>
 *  <tr><td>27</td><td>1111 11 010</td><td>ШИНвых := ШИНвх</td></tr>
 *  <tr><td>28</td><td>0000 11 010</td><td>ШИНвых := ШИНвх</td></tr>
 *  <tr><td rowspan="10">4</td><td>29</td><td>1000 11 010</td><td>(РР, РРР) := СЦЛ(РР - ШИНвх - 1 + П, РРР)</td></tr>
 *  <tr><td>30</td><td>1001 11 010</td><td>(РР, РРР) := СЦЛ(РР + ШИНвх + П, РРР)</td></tr>
 *  <tr><td>31</td><td>1000 10 РОН</td><td>(РР, РРР) := СЦЛ(РР - РОН - 1 + П, РРР)</td></tr>
 *  <tr><td>32</td><td>1001 10 РОН</td><td>(РР, РРР) := СЦЛ(РР + РОН + П, РРР)</td></tr>
 *  <tr><td>33</td><td>1010 10 ХХХ</td><td>(РР, РРР) := САП(РР + П, РРР)</td></tr>
 *  <tr><td>34</td><td>1010 11 010</td><td>(РР, РРР) := САП(РР + П, РРР)</td></tr>
 *  <tr><td>35</td><td>0010 11 010</td><td>(РР, РРР) := САП(РР - ШИНвх - 1 + П, РРР)</td></tr>
 *  <tr><td>36</td><td>1011 11 010</td><td>(РР, РРР) := САП(РР + ШИНвх + П, РРР)</td></tr>
 *  <tr><td>37</td><td>0010 10 РОН</td><td>(РР, РРР) := САП(РР - РОН - 1 + П, РРР)</td></tr>
 *  <tr><td>38</td><td>1011 10 РОН</td><td>(РР, РРР) := САП(РР + РОН + П, РРР)</td></tr>
 *  <tr><td rowspan="8">5</td><td>39</td><td>0000 11 101</td><td>РР := САП(РР + П)</td></tr>
 *  <tr><td>40</td><td>0001 11 101</td><td>РР := СЦП(РР + П)</td></tr>
 *  <tr><td>41</td><td>1001 11 101</td><td>РР := СЦП(РР + П)</td></tr>
 *  <tr><td>42</td><td>0010 11 101</td><td>РР := САЛ(РР + П)</td></tr>
 *  <tr><td>43</td><td>0011 11 101</td><td>РР := СЦЛ(РР + П)</td></tr>
 *  <tr><td>44</td><td>1011 11 101</td><td>РР := СЦЛ(РР + П)</td></tr>
 *  <tr><td>45</td><td>1000 11 101</td><td>РР := СЛП(РР + П)</td></tr>
 *  <tr><td>46</td><td>1010 11 101</td><td>РР := СЛЛ(РР + П)</td></tr>
 *  <tr><td rowspan="8">6</td><td>47</td><td>0100 11 101</td><td>(РР, РРР) := САП(РР + П, РРР)</td></tr>
 *  <tr><td>48</td><td>0101 11 101</td><td>(РР, РРР) := СЦП(РР + П, РРР)</td></tr>
 *  <tr><td>49</td><td>1101 11 101</td><td>(РР, РРР) := СЦП(РР + П, РРР)</td></tr>
 *  <tr><td>50</td><td>0110 11 101</td><td>(РР, РРР) := САЛ(РР + П, РРР)</td></tr>
 *  <tr><td>51</td><td>0111 11 101</td><td>(РР, РРР) := СЦЛ(РР + П, РРР)</td></tr>
 *  <tr><td>52</td><td>1111 11 101</td><td>(РР, РРР) := СЦЛ(РР + П, РРР)</td></tr>
 *  <tr><td>53</td><td>1100 11 101</td><td>(РР, РРР) := СЛП(РР + П, РРР)</td></tr>
 *  <tr><td>54</td><td>1110 11 101</td><td>(РР, РРР) := СЛЛ(РР + П, РРР)</td></tr>
 * </table>
 * \note
 * \li н - арифметическая или логическая операция над операндами A и B, 
 * зависит от поля **** (см. \ref cpu_op "кодировку поля OP").
 * \li РОН — двоичный номер регистра общего назначения (см. \ref cpu_s "Выбор регистров общего назначения");
 * \li САП — сдвиг арифметический правый;
 * \li САЛ — сдвиг арифметический левый;
 * \li СЛП — сдвиг логический правый;
 * \li СЛЛ — сдвиг логический левый;
 * \li СЦП — сдвиг циклический правый;
 * \li СЦЛ — сдвиг циклический левый;
 * \li ШИНвх — входная шина данных;
 * \li ШИНвых — выходная шина данных;
 * \li XXX — любая комбинация из 0 и 1.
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

/** @} */

#endif // CPUCOMMAND_H
