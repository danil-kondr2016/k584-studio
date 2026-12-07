/*
 * Copyright (c) 2026 Danila A. Kondratenko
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

#include "format.h"

#include <climits>

std::string format_hex(CodeWord word, size_t width)
{
    static const char hex[] = "0123456789ABCDEF";
    std::string result;
    bool zero_width = false;

    if (width >= (sizeof(word) * CHAR_BIT / 4)) {
        width = sizeof(word) * CHAR_BIT / 4;
    }
    if (width == 0) {
        zero_width = true;
        width = sizeof(word) * CHAR_BIT / 4;
    }

    for (int i = width - 1; i >= 0; i--) {
        int digit = (word >> (i * 4)) & 0xF;
        if (i > 0 && zero_width && !digit)
            continue;
        result += hex[digit];
    }

    return result;
}

std::string format_bin(CodeWord word, size_t width)
{
    std::string result;
    bool zero_width = false;

    if (width >= (sizeof(word) * CHAR_BIT)) {
        width = sizeof(word) * CHAR_BIT;
    }
    if (width == 0) {
        zero_width = true;
        width = sizeof(word) * CHAR_BIT;
    }

    for (int i = width - 1; i >= 0; i--) {
        int digit = (word >> i) & 1;
        if (i > 0 && zero_width && !digit)
            continue;
        result += (digit + '0');
    }

    return result;
}
