#ifndef NAMEDVALUE_H
#define NAMEDVALUE_H

#include <cstdint>
#include <string>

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
    virtual std::uint64_t value() const = 0;
    virtual void setValue(std::uint64_t newValue) = 0;
    virtual void reset() = 0;
};

#endif // NAMEDVALUE_H
