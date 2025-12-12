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

/** \addtogroup devparts
 * @{
 */

/**
 * \brief Регистр устройства.
 */
class Register: public NamedValue
{
private:
    int m_width; ///< ширина регистра
    BaseValue m_mask; ///< маска значения регистра
    BaseValue m_defaultValue; ///< значение регистра по умолчанию
    BaseValue m_value; ///< текущее значение регистра
public:
    /**
     * Конструктор регистра.
     * \param name название регистра
     * \param width ширина регистра
     * \param defaultValue значение по умолчанию
     * \param value значение регистра
     */
    Register(std::string name, int width, BaseValue defaultValue, BaseValue value)
        : NamedValue(name), m_width(width), m_mask((1 << width) - 1),
        m_defaultValue(defaultValue & m_mask), m_value(value & m_mask)
    {}

    /**
     * Конструктор регистра.
     * \param name название регистра
     * \param width ширина регистра
     * \param defaultValue значение по умолчанию
     */
    Register(std::string name, int width, BaseValue defaultValue=0)
        : Register(name, width, defaultValue, defaultValue)
    {}

    Type type() const override {
        return Type::Numeric;
    }

    /// Получить ширину регистра.
    int width() const override {
        return m_width;
    }

    /// Получить значение регистра.
    BaseValue value() const override {
        return m_value;
    }

    /**
     * \brief Установить значение регистра.
     * \param newValue новое значение регистра
     */
    void setValue(BaseValue newValue) override {
        m_value = newValue & m_mask;
    }

    /// Сбросить регистр.
    void reset() override {
        m_value = m_defaultValue;
    }
};

/** @} */

#endif
