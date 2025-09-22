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

/** \defgroup devparts Составные части устройств
 *
 * Устройства могут содержать внутри себя регистры, принимать
 * на вход сигналы и значения с шин данных и выдавать значения
 * на шины и одиночные пины.
 *
 * Каждый регистр, пин и группа пинов имеет своё название и
 * является объектом класса NamedValue или класса-потомка.
 * @{
 */

/// Базовое значение.
typedef unsigned long long BaseValue;
/// Максимальная ширина базового значения.
const int MAX_NAMED_VALUE_WIDTH = 64;

/**
 * \brief Именованное значение.
 */
class NamedValue
{
private:
    std::string m_name; ///< название значения
public:
    /// Тип именованного значения.
    enum class Type {
        Numeric, ///< числовое значение
        Boolean, ///< булево значение
        OutFlag, ///< выходной флаг
        PinGroup, ///< шина
        Mnemonics,
        Command
    };

    /**
     * Конструктор именованного значения.
     * \param name название
     */
    NamedValue(std::string name) : m_name(name)
    {}

    /**
     * \brief Получить название именованного значения.
     */
    std::string name() const {
        return m_name;
    }

    /**
     * \brief Тип именованного значения.
     */
    virtual Type type() const = 0;
    /**
     * \brief Ширина именованного значения.
     */
    virtual int width() const = 0;
    /**
     * \brief Получить значение.
     */
    virtual BaseValue value() const = 0;
    /**
     * \brief Установить значение.
     * \param newValue новое значение
     */
    virtual void setValue(BaseValue newValue) = 0;
    /**
     * \brief Сбросить значение.
     */
    virtual void reset() = 0;
    /**
     * Виртуальный деструктор по умолчанию.
     */
    virtual ~NamedValue() = default;
};

/** @} */

#endif // NAMEDVALUE_H
