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
