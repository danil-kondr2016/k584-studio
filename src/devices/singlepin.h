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

#ifndef SINGLEPIN_H
#define SINGLEPIN_H

#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "namedvalue.h"

/** \addtogroup devparts
 * @{
 */

class PinGroup;

/**
 * \brief Одиночный вывод (пин).
 */
class SinglePin : public NamedValue
{
    bool m_defaultValue : 1; ///< значение по умолчанию
    bool m_value        : 1; ///< текущее значение
public:
    /**
     * Конструктор одиночного вывода.
     *
     * \param name название вывода
     * \param defaultValue значение по умолчанию
     * \param value текущее значение вывода
     */
    SinglePin(std::string name, bool defaultValue, bool value)
        : NamedValue(name), m_defaultValue(defaultValue), m_value(value)
    {}

    /**
     * Конструктор одиночного вывода.
     *
     * \param name название вывода
     * \param defaultValue значение по умолчанию
     */
    SinglePin(std::string name, bool defaultValue=false)
        : NamedValue(name), m_defaultValue(defaultValue), m_value(defaultValue)
    {}

    virtual void reset() override {
        m_value = m_defaultValue;
    }

    virtual BaseValue value() const override {
        return m_value ? 1 : 0;
    }

    virtual int width() const override {
        return 1;
    }

    virtual Type type() const override {
        return Type::Boolean;
    }

    /**
     * \brief Добавить вывод.
     */
    virtual void addPin(std::shared_ptr<SinglePin>) {
        throw std::runtime_error("you cannot add a pin to single pin");
    }

    virtual void setValue(BaseValue newValue) override {
        m_value = newValue != 0;
    }
};

/**
 * \brief Выходной вывод устройства.
 */
class OutputFlag : public SinglePin
{
public:
    /**
     * Конструктор выходного вывода.
     *
     * \param name название вывода
     * \param defaultValue значение по умолчанию
     * \param value текущее значение вывода
     */
    OutputFlag(std::string name, bool defaultValue, bool value)
        : SinglePin(name, defaultValue, value)
    {}

    /**
     * Конструктор выходного вывода.
     *
     * \param name название вывода
     * \param defaultValue значение по умолчанию
     */
    OutputFlag(std::string name, bool defaultValue=false)
        : SinglePin(name, defaultValue)
    {}

    virtual Type type() const override {
        return Type::OutFlag;
    }
};

/**
 * \brief Группа выводов или шина.
 *
 * Максимальная ширина группы выводов - 64 бита.
 */
class PinGroup : public SinglePin
{
    /// выводы или группы выводов
    std::vector<std::shared_ptr<SinglePin>> m_pins;
public:
    /**
     * Конструктор группы выводов. Создаёт группу из \p width одиночных
     * выводов.
     *
     * \param name название группы выводов
     * \param width ширина группы выводов
     * \param defaultValue значение по умолчанию
     * \param value значение группы выводов
     */
    PinGroup(std::string name, int width, BaseValue defaultValue, BaseValue value)
        : SinglePin(name, false)
    {
        if (width < 1)
            return;

        if (width > MAX_NAMED_VALUE_WIDTH)
            throw std::out_of_range("pin group cannot be wider than 64 bits");

        for (int i = 0; i < width; i++) {
            BaseValue mask = (BaseValue(1) << width);
            std::shared_ptr<SinglePin> pin(new SinglePin("", defaultValue&mask, value&mask));
            m_pins.push_back(pin);
        }
    }

    /**
     * Конструктор группы выводов. Создаёт группу из \p width одиночных
     * выводов.
     *
     * \param name название группы выводов
     * \param width ширина группы выводов
     * \param defaultValue значение по умолчанию
     */
    PinGroup(std::string name, int width=0, BaseValue defaultValue=0)
        : PinGroup(name, width, defaultValue, defaultValue)
    {

    }

    virtual Type type() const override {
        return Type::PinGroup;
    }

    virtual void reset() override {
        for (std::shared_ptr<SinglePin> pin : m_pins)
            pin->reset();
    }

    virtual BaseValue value() const override {
        BaseValue result = 0;

        for (std::shared_ptr<SinglePin> pin : m_pins) {
            result <<= pin->width();
            result |= pin->value();
        }

        return result;
    }

    virtual int width() const override {
        int width = 0;

        for (std::shared_ptr<SinglePin> pin : m_pins) {
            width += pin->width();
        }

        return width;
    }

    /**
     * \brief Добавить вывод в группу.
     * \param pin одиночный вывод или группа выводов
     */
    virtual void addPin(std::shared_ptr<SinglePin> pin) override {
        if (width() + pin->width() > 64)
            throw std::runtime_error("width of pin group should not exceed 64");

        m_pins.push_back(pin);
    }

    virtual void setValue(BaseValue newValue) override {
        BaseValue mask = 0;

        for (auto iter = m_pins.rbegin(); iter != m_pins.rend(); iter++) {
            auto pin = *iter;
            mask = (BaseValue(1) << pin->width()) - 1;
            pin->setValue(newValue & mask);
            newValue >>= pin->width();
        }
    }
};

/** @} */

#endif // SINGLEPIN_H
