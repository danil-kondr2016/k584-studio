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

#ifndef REGISTER_H
#define REGISTER_H

#include <string>
#include <cstdint>

#include "namedvalue.h"

class Register: public NamedValue
{
private:
    int m_width;
    BaseValue m_mask;
    BaseValue m_defaultValue;
    BaseValue m_value;
public:
    Register(std::string name, int width, BaseValue defaultValue, std::uint64_t value)
        : NamedValue(name), m_width(width), m_mask((1 << width) - 1),
        m_defaultValue(defaultValue & m_mask), m_value(value & m_mask)
    {}

    Register(std::string name, int width, BaseValue defaultValue=0)
        : Register(name, width, defaultValue, defaultValue)
    {}

    Type type() const override {
        return Type::Numeric;
    }

    int width() const override {
        return m_width;
    }

    BaseValue value() const override {
        return m_value;
    }

    void setValue(BaseValue newValue) override {
        m_value = newValue & m_mask;
    }

    void reset() override {
        m_value = m_defaultValue;
    }
};

#endif
