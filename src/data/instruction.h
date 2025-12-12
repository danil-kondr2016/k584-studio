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

#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>

#include "devices/codeword.h"

/** \addtogroup data
 * @{
 */

/**
 * \brief Структура, описывающая одну микрокоманду. 
 *
 * Используется при передаче микрокоманд между буфером обмена и 
 * приложением.
 */
struct Instruction {
    CodeWord code; ///< кодовое слово
    std::string comment; ///< комментарий в кодировке UTF-8
    bool breakpoint; ///< флаг останова

    /**
     * Конструктор структуры.
     * \param code кодовое слово
     * \param comment комментарий в кодировке UTF-8
     * \param breakpoint флаг останова
     */
    Instruction(CodeWord code, std::string comment, bool breakpoint)
    : code(code), comment(comment), breakpoint(breakpoint)
    {}
};

/** @} */

#endif // INSTRUCTION_H


