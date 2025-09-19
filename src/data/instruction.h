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

/**
 * \brief Структура, описывающая одну инструкцию. 
 *
 * Используется при передаче инструкций между буфером обмена и 
 * приложением.
 */
struct Instruction {
    /**
     * Кодовое слово.
     */
    CodeWord code;
    
    /**
     * Комментарий в кодировке UTF-8.
     */
    std::string comment;
    
    /**
     * Флаг останова.
     */
    bool breakpoint;

    /**
     * Конструктор структуры.
     */
    Instruction(CodeWord code, std::string comment, bool breakpoint)
    : code(code), comment(comment), breakpoint(breakpoint)
    {}
};

#endif // INSTRUCTION_H


