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

/** \addtogroup commands
 * @{
 */

/**
 * \brief Декодер команды для блока микропрограммного управления.
 *
 * Микрокоманда БМУ состоит из трёх полей: Ф - двухразрядное поле,
 * определяющее один из четырёх режимов работы БМУ, А - поле шириной
 * 10 разрядов, определяющее алгоритм образования адреса, Р -
 * двухразрядное поле, опредляющее приём-выдачу информации в регистре
 * команд БМУ.
 *
 * <table>
 * <caption id="mpc_f">Режим работы блока микропрограммного управления</caption>
 * <tr>
 * <th colspan="4">Сигнал на входах</th>
 * <th rowspan="2">Действия в БИС</th>
 * <th rowspan="2">Режим работы</th>
 * </tr>
 * <tr>
 * <th>Ф1</th>
 * <th>Ф0</th>
 * <th>М1</th>
 * <th>М0</th>
 * </tr>
 * <tr>
 * <td rowspan="2">1</td><td rowspan="2">0</td><td>X</td><td>0</td><td>РАМК := РАМК + 1</td><td rowspan="2">Cчёт (Сч)</td></tr>
 * <tr><td>X</td><td>1</td><td>РАМК := РАМК - 1</td></tr>
 * <tr>
 * <td rowspan="4">0</td><td rowspan="4">0</td><td>0</td><td>0</td><td>РАМК := (C) + 1</td><td rowspan="4">Адресация по РКС, (C) определяется по таблице \ref mpc_cmd "Система микрокоманд БМУ К584ВУ1" с анализом РКС</td></tr>
 * <tr><td>1</td><td>0</td><td>РАМК := (C) + 2</td></tr>
 * <tr><td>0</td><td>1</td><td>РАМК := (C) - 1</td></tr>
 * <tr><td>1</td><td>1</td><td>РАМК := (C)</td></tr>
 * <tr>
 * <td rowspan="4">0</td><td rowspan="4">1</td><td>0</td><td>0</td><td>РАМК := (A) + 1</td><td rowspan="4">Режим принудительной адресации, (A) — A-поле команды</td></tr>
 * <tr><td>1</td><td>0</td><td>РАМК := (A) + 2</td></tr>
 * <tr><td>0</td><td>1</td><td>РАМК := (A) - 1</td></tr>
 * <tr><td>1</td><td>1</td><td>РАМК := (A)</td></tr>
 * <tr>
 * <td rowspan="4">1</td><td rowspan="4">1</td><td>0</td><td>0</td><td>РАМК := (C) + 1</td><td rowspan="4">Адресация по РКМ, (C) определяется по таблице \ref mpc_cmd "Система микрокоманд БМУ К584ВУ1" с анализом РКМ</td></tr>
 * <tr><td>1</td><td>0</td><td>РАМК := (C) + 2</td></tr>
 * <tr><td>0</td><td>1</td><td>РАМК := (C) - 1</td></tr>
 * <tr><td>1</td><td>1</td><td>РАМК := (C)</td></tr>
 * </table>
 *
 * <table>
 * <caption id="mpc_cmd">Система микрокоманд БМУ К584ВУ1</caption>
 * <tr>
 * <th rowspan="2">Мнемоническое обозначение</th>
 * <th colspan="10">Содержимое A-поля</th>
 * <th colspan="10">Генерируемый СОА адрес</th>
 * <th colspan="8">Содержимое РКС или РКМ</th>
 * </tr>
 * <tr><th>A<sub>9</sub></th><th>A<sub>8</sub></th><th>A<sub>7</sub></th><th>A<sub>6</sub></th><th>A<sub>5</sub></th><th>A<sub>4</sub></th><th>A<sub>3</sub></th><th>A<sub>2</sub></th><th>A<sub>1</sub></th><th>A<sub>0</sub></th><th>C<sub>9</sub></th><th>C<sub>8</sub></th><th>C<sub>7</sub></th><th>C<sub>6</sub></th><th>C<sub>5</sub></th><th>C<sub>4</sub></th><th>C<sub>3</sub></th><th>C<sub>2</sub></th><th>C<sub>1</sub></th><th>C<sub>0</sub></th><th>B<sub>7</sub></th><th>B<sub>6</sub></th><th>B<sub>5</sub></th><th>B<sub>4</sub></th><th>B<sub>3</sub></th><th>B<sub>2</sub></th><th>B<sub>1</sub></th><th>B<sub>0</sub></th></tr>
 * <tr><td>АДМ</td><td>X</td><td>X</td><td>0</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>A<sub>5</sub></td><td>A<sub>4</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АДС</td><td>X</td><td>X</td><td>0</td><td>1</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>A<sub>5</sub></td><td>A<sub>4</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АТР</td><td>X</td><td>X</td><td>1</td><td>0</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>A<sub>4</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АТМ</td><td>X</td><td>X</td><td>1</td><td>0</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АТС</td><td>X</td><td>X</td><td>1</td><td>0</td><td>1</td><td>1</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>B<sub>7</sub></td><td>B<sub>6</sub></td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ПТ</td><td>X</td><td>X</td><td>1</td><td>1</td><td>0</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>P<sub>7</sub></td><td>P<sub>6</sub></td><td>P<sub>5</sub></td><td>P<sub>4</sub></td><td>A<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АПС</td><td>X</td><td>X</td><td>1</td><td>1</td><td>0</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>B<sub>7</sub></td><td>B<sub>6</sub></td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>B<sub>3</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr>
 * <td rowspan="3">Выход *</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">1</td><td rowspan="3">1</td><td rowspan="3">0</td><td rowspan="3">1</td><td rowspan="3">1</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td>P<sub>9</sub></td><td>P<sub>8</sub></td><td>P<sub>7</sub></td><td>P<sub>6</sub></td><td>P<sub>5</sub></td><td>P<sub>4</sub></td><td>P<sub>3</sub></td><td>P<sub>2</sub></td><td>P<sub>1</sub></td><td>P<sub>0</sub></td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td><td rowspan="3">X</td></tr>
 * <tr>
 * <td colspan="10">+</td></tr>
 * <tr><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td></tr>
 * <tr><td>ПТР</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>0</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>P<sub>4</sub></td><td>P<sub>3</sub></td><td>P<sub>2</sub></td><td>P<sub>1</sub></td><td>P<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>АБ</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>0</td><td>1</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>B<sub>7</sub></td><td>B<sub>6</sub></td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>1</td><td>1</td><td>1</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>1</td><td>1</td><td>0</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>0</td><td>1</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>1</td><td>1</td><td>0</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>0</td><td>1</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>1</td><td>1</td><td>0</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>1</td><td>1</td><td>0</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>1</td><td>1</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>1</td><td>1</td><td>0</td><td>0</td><td>0</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>0</td><td>0</td><td>0</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>1</td><td>1</td><td>0</td><td>0</td><td>1</td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>1</td><td>0</td><td>0</td><td>1</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>ВМП</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>1</td><td>0</td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>1</td><td>0</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr><td>Вход *</td><td>X</td><td>X</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>X</td><td>X</td><td>X</td><td>A<sub>9</sub></td><td>A<sub>8</sub></td><td>0</td><td>1</td><td>0</td><td>0</td><td>0</td><td>A<sub>2</sub></td><td>A<sub>1</sub></td><td>A<sub>0</sub></td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td><td>X</td></tr>
 * <tr>
 * <td colspan="29">Примечания: 1. C<sub>9</sub>–C<sub>0</sub> — код на выходе СОА. Впоследствии может модифицироваться в БМА. 2. P<sub>9</sub>–P<sub>0</sub> — содержимое рабочего РАМК. 3. A<sub>9</sub>–A<sub>0</sub> — содержимое РМК<sub>11</sub> — РМК<sub>2</sub>. 4. B<sub>7</sub>–B<sub>0</sub> — содержимое РКС или РКМ согласно таблице \ref mpc_f "Режим работы блока микропрограммного управления". 5. X — произвольное значение бита (0 или 1).</td></tr>
 * <tr>
 * <td colspan="29">* — происходит переключение РАМК.</td></tr>
 * </table>
 *
 * <table>
 * <caption id="mpc_r">Управление работой регистра команд БМУ</caption>
 * <tr>
 * <th colspan="2">Содержимое P-поля</th>
 * <th rowspan="2">Функция</th>
 * <th colspan="16">Информация на шине D</th>
 * </tr>
 * <tr><th>P1</th><th>P0</th><th>15</th><th>14</th><th>13</th><th>12</th><th>11</th><th>10</th><th>9</th><th>8</th><th>7</th><th>6</th><th>5</th><th>4</th><th>3</th><th>2</th><th>1</th><th>0</th></tr>
 * <tr><td>0</td><td>0</td><td>Отсутствие действий (<em>NOP</em>)</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td></tr>
 * <tr><td>0</td><td>1</td><td>Запись данных в РКС и РКМ из D (РК:=ШД)</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td><td>1</td></tr>
 * <tr><td>1</td><td>0</td><td>Считывание РКМ в младшие разряды D (ШД7-0 := РКМ)</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>B<sub>7</sub></td><td>B<sub>6</sub></td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td></tr>
 * <tr><td>1</td><td>1</td><td>Считывание РКМ в старшие разряды D (ШД15-8 := РКМ)</td><td>B<sub>7</sub></td><td>B<sub>6</sub></td><td>B<sub>5</sub></td><td>B<sub>4</sub></td><td>B<sub>3</sub></td><td>B<sub>2</sub></td><td>B<sub>1</sub></td><td>B<sub>0</sub></td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td><td>0</td></tr>
 * </table>
 *
 * Пользователю поля Ф, А и Р не представляются именно в таком виде,
 * вместо этого микрокоманда делится на два столбца: мнемонический
 * (непосредственно микрокоманда) и числовой (аргумент микрокоманды
 * или адрес при принудительной адресации).
 */
class MPCCommand : public CommandDecoder
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
public:
    /// Маска поля Р микрокоманды
    static const int R_FIELD_MASK = 3;

    /// Маска поля А микрокоманды
    static const int A_FIELD_MASK = 0x3FF;
    /// Смещение поля А микрокоманды
    static const int A_FIELD_SHIFT = 2;

    /// Маска поля Ф микрокоманды
    static const int F_FIELD_SHIFT = 12;
    /// Смещение поля Ф микрокоманды
    static const int F_FIELD_MASK = 3;

    /// Конструктор декодера команды БМУ.
    /// \param deviceId идентификатор декодера
    MPCCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

    /**
     * \brief Наноинструкция БМУ.
     */
    struct Nanoinstruction {
        /**
         * \brief Тип операции БМУ.
         */
        enum class Operation : std::uint8_t {
            NONE, ///< ничего
            ADM,  ///< АДМ
            ADS,  ///< АДС
            ATR,  ///< АТР
            ATM,  ///< АТМ
            ATS,  ///< АТС
            PT,   ///< ПТ
            APS,  ///< АПС
            OUT,  ///< Вых
            PTR,  ///< ПТР
            AB,   ///< АБ
            MPS,  ///< ВМП
            IN    ///< Вх
        };

        /// Тип операции.
        Operation command;
        /// Смещение аргумента.
        std::uint8_t offset;
        /// Маска аргумента микрокоманды.
        std::uint16_t mask;
        /// Флаг использования регистров.
        bool uses_register;

        /**
         * \brief Получить название операции.
         * \param op операция
         * \return название операции в кодировке UTF-8
         */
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

    /// Таблица наноинструкций БМУ.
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

    /**
     * \brief Получить мнемокод инструкции БМУ.
     * \param command опкод БМУ
     * \result мнемокод инструкции БМУ
     */
    static std::string mnemonics(unsigned command);

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override;

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override;

    virtual CodeWord defaultValue() const override {
        return 0x2000;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override;
};

/** @} */

#endif // MPCCOMMAND_H
