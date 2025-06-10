#ifndef REGISTER_H
#define REGISTER_H

#include <string>
#include <cstdint>

class Register
{
private:
    std::string m_name;
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    Register(std::string name, std::uint64_t defaultValue=0, std::uint64_t value=defaultValue)
        : m_name(name), m_defaultValue(defaultValue), m_value(value)
    {}

    std::string name() const {
        return m_name;
    }

    std::uint64_t value() const {
        return m_value;
    }

    void setValue(std::uint64_t newValue) {
        m_value = newValue;
    }

    void reset() {
        m_value = m_defaultValue;
    }
};

#endif
