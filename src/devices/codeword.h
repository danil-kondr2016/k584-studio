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
/** \file codeword.h */

#ifndef CODEWORD_H
#define CODEWORD_H

#include <cstddef>
#include <limits>

// Since unsinged long long is at least 64 bits, it will be OK to
// use 64 as a constant.

/** \addtogroup commands
 * @{
 */

/**
 * \brief Кодовое слово.	
 */
typedef unsigned long long CodeWord;

/**
 * \brief Максимальная ширина кодового слова.
 */
constexpr int CODEWORD_WIDTH = 64;

/** @} */

#endif // CODEWORD_H
