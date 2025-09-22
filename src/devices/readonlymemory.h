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
/** \file readonlymemory.h
 */

#ifndef READONLYMEMORY_H
#define READONLYMEMORY_H

#include <array>
#include <bitset>
#include <set>
#include <string>
#include <vector>

#include "codeword.h"
#include "fullmicrocodeworddecoder.h"
#include "objectid.h"

#include "data/instruction.h"

/** \addtogroup devices
 * @{
 */

/// Максимальное количество инструкций
const int N_INSTRUCTIONS = 1024;

/**
 * \brief Постоянное запоминающее устройство микроЭВМ.
 *
 * ПЗУ микроЭВМ рассчитано на хранение 1024 кодовых слов, каждое из
 * которых может сопровождаться комментарием для других разработчиков
 * и точкой останова для целей отладки.
 */
class ReadOnlyMemory
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
    
    /// Массив кодовых слов
    std::array<CodeWord, N_INSTRUCTIONS> m_microcode;
    /// Массив комментариев
    std::array<std::string, N_INSTRUCTIONS> m_comments;
    /// Массив точек останова
    std::bitset<N_INSTRUCTIONS> m_breakPoints;
public:
    /**
     * \brief Получить кодовое слово по заданному адресу.
     * \param address адрес
     * \result кодовое слово
     */
    CodeWord microcodeWord(int address) const;
    /**
     * \brief Получить комментарий по заданному адресу.
     * \param address адрес
     * \result комментарий в кодировке UTF-8
     */
    std::string comment(int address) const;
    /**
     * \brief Получить наличие точки останова по заданному адресу.
     * \param address адрес
     * \result true, если на заданном адресе стоит точка останова,
     * false - если нет
     */
    bool breakpoint(int address) const;

    /**
     * \brief Получить количество кодовых слов с комментариями.
     */
    int commentedWordsCount() const;
    /**
     * \brief Получить количество точек останова.
     */
    int breakpointsCount() const;

    /**
     * \brief Заменить кодовое слово по заданному адресу.
     * \param address адрес
     * \param word новое кодовое слово
     */
    void setMicrocodeWord(int address, CodeWord word);
    /**
     * \brief Заменить комментарий по заданному адресу.
     * \param address адрес
     * \param comment комментарий
     */
    void setComment(int address, std::string comment);
    /**
     * \brief Установить или снять точку останова по заданному адресу.
     * \param address адрес
     * \param breakpoint наличие/отсутствие точки останова
     */
    void setBreakpoint(int address, bool breakpoint=true);
    /**
     * \brief Очистить ПЗУ, заполнив его значением по умолчанию.
     * \details При удалении удаляются все комментарии и точки останова,
     * а значения кодовых слов заполняются переданным значением
     * по умолчанию.
     * \param defaultCodeWord кодовое слово по умолчанию
     */
    void clearCode(CodeWord defaultCodeWord);

    /**
     * \brief Получить значение опкода для заданного декодера микрокоманд.
     * \param address адрес
     * \param decoder декодер полного кодового слова
     * \param id идентификатор декодера команды
     * \result опкод для заданного устройства
     */
    CodeWord opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id) const;
    /**
     * \brief Получить значение поля микрокоманды для заданного декодера микрокоманд.
     * \param address адрес
     * \param decoder декодер полного кодового слова
     * \param id идентификатор декодера команды
     * \param subfield номер поля микрокоманды
     * \result значение заданного поля микрокоманды
     */
    CodeWord opcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield) const;
    /**
     * \brief Изменить значение опкода для заданного декодера микрокоманд.
     * \param address адрес
     * \param decoder декодер полного кодового слова
     * \param id идентификатор декодера команды
     * \param word новый опкод для заданного устройства
     */
    void setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, CodeWord word);
    /**
     * \brief Изменить значение поля микрокоманды для заданного декодера микрокоманд.
     * \param address адрес
     * \param decoder декодер полного кодового слова
     * \param id идентификатор декодера команды
     * \param subfield номер поля микрокоманды
     * \param word новый опкод для заданного устройства
     */
    void setOpcode(int address, FullMicrocodeWordDecoder *decoder, ObjID id, int subfield, CodeWord word);

    /**
     * \brief Стереть инструкцию по заданному адресу и заменить
     * её значением по умолчанию.
     * \details При удалении удаляются все комментарии и точки останова,
     * а значения кодовых слов заполняются переданным значением
     * по умолчанию.
     * \param address адрес удаляемой инструкции
     * \param defaultCodeWord кодовое слово по умолчанию
     */
    void cleanInstruction(int address, CodeWord defaultCodeWord);
    /**
     * \brief Удалить инструкцию по заданному адресу со сдвигом вверх.
     * \details При удалении инструкции с использованием этого метода
     * все инструкции ниже удаляемой уходят вверх, а последняя
     * инструкция (по адресу 1023) заменяется инструкцией по умолчанию.
     * \param address адрес удаляемой инструкции
     * \param defaultCodeWord кодовое слово по умолчанию
     */
    void deleteInstruction(int address, CodeWord defaultCodeWord);

    /**
     * \brief Стереть заданные инструкции и заменить их значением
     * по умолчанию.
     * \details При удалении удаляются все комментарии и точки останова,
     * а значения кодовых слов заполняются переданным значением
     * по умолчанию.
     * \param addresses адреса удаляемых инструкций
     * \param defaultCodeWord кодовое слово по умолчанию
     */
    void cleanInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord);
    /**
     * \brief Удалить заданные инструкции со сдвигом вверх.
     * \details При удалении инструкции с использованием этого метода все
     * инструкции ниже удаляемых идут вверх, а последние инструкции заменяются
     * инструкцией по умолчанию.
     * \param addresses адреса удаляемых инструкций
     * \param defaultCodeWord кодовое слово по умолчанию
     */
    void deleteInstructions(const std::set<int> &addresses, CodeWord defaultCodeWord);

    /**
     * \brief Заменить инструкцию по заданному адресу.
     * \param address адрес заменяемой инструкции
     * \param instruction инструкция
     */
    void replaceInstruction(int address, const Instruction &instruction);
    /**
     * \brief Вставить инструкцию по заданному адресу.
     * \details При вставке инструкции все инструкции ниже адреса вставки
     * уходят вниз, а на освободившееся место вставляется инструкция,
     * хранимая в аргументе \p instruction.
     * \param address адрес вставки инструкции
     * \param instruction инструкция
     */
    void insertInstruction(int address, const Instruction &instruction);

    /**
     * \brief Заменить инструкции по заданному адресу на указанные.
     * \details От адреса \p address будет заменено инструкций столько, сколько
     * хранится в массиве \p instruction.
     * \param address адрес первой заменяемой инструкции
     * \param instruction инструкции
     */
    void replaceInstructions(int address, const std::vector<Instruction> &instruction);
    /**
     * \brief Вставить инструкции по заданному адресу.
     * \details При вставке инструкции все инструкции ниже адреса вставки
     * уходят вниз, а на освободившееся место вставляются инструкции,
     * заданные в аргументе \p instruction.
     * \param address адрес вставки инструкций
     * \param instruction инструкции
     */
    void insertInstructions(int address, const std::vector<Instruction> &instruction);
};

/** @} */

#endif // READONLYMEMORY_H
