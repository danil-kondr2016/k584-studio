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

#ifndef NAMEDVALUE_H
#define NAMEDVALUE_H

#include <cstdint>
#include <string>

typedef unsigned long long BaseValue;
const int MAX_NAMED_VALUE_WIDTH = 64;

class NamedValue
{
private:
    std::string m_name;
public:
    enum class Type {
        Numeric, Boolean, OutFlag, PinGroup, Mnemonics, Command
    };

    NamedValue(std::string name) : m_name(name)
    {}

    std::string name() const {
        return m_name;
    }

    virtual Type type() const = 0;
    virtual int width() const = 0;
    virtual BaseValue value() const = 0;
    virtual void setValue(BaseValue newValue) = 0;
    virtual void reset() = 0;
    virtual ~NamedValue() = default;
};

#endif // NAMEDVALUE_H
