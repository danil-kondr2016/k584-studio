#ifndef REGISTER_H
#define REGISTER_H

#include <string>
#include <cstdint>

#include "namedvalue.h"

class Register: public NamedValue
{
private:
    int m_width;
    std::uint64_t m_mask;
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    Register(std::string name, int width, std::uint64_t defaultValue, std::uint64_t value)
        : NamedValue(name), m_width(width), m_mask((1 << width) - 1),
        m_defaultValue(defaultValue & m_mask), m_value(value & m_mask)
    {}

    Register(std::string name, int width, std::uint64_t defaultValue=0)
        : Register(name, width, defaultValue, defaultValue)
    {}

    Type type() const override {
        return Type::Register;
    }

    int width() const override {
        return m_width;
    }

    std::uint64_t value() const override {
        return m_value;
    }

    void setValue(std::uint64_t newValue) override {
        m_value = newValue & m_mask;
    }

    void reset() override {
        m_value = m_defaultValue;
    }
};

#endif
