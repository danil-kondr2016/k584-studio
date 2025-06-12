#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"

class CommandField
{
public:
    enum class Type {
        Boolean,
        Numeric,
        Mnemonics,
    };
protected:
    std::string m_name;
    bool m_enabled;
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    CommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : m_name(name), m_enabled(true), m_defaultValue(defaultValue), m_value(value)
    {}

    CommandField(std::string name, std::uint64_t defaultValue=0)
        : m_name(name), m_enabled(true), m_defaultValue(defaultValue), m_value(defaultValue)
    {}

    std::string name() const {
        return m_name;
    }

    std::uint64_t value() const {
        return m_value;
    }

    bool enabled() const {
        return m_enabled;
    }

    void enable(bool enabled=true) {
        m_enabled = enabled;
    }

    void setValue(std::uint64_t newValue) {
        m_value = newValue;
    }

    virtual Type type() const = 0;
    virtual int width() const = 0;
    virtual std::string representation() const = 0;

    virtual void reset() {
        m_value = m_defaultValue;
    }
};

class NumericCommandField : public CommandField
{
public:
    NumericCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : CommandField(name, defaultValue, value)
    {}

    NumericCommandField(std::string name, std::uint64_t defaultValue=0)
        : CommandField(name, defaultValue)
    {}

    virtual Type type() const override final {
        return Type::Numeric;
    }

    virtual int width() const override final {
        return -1;
    }

    virtual std::string representation() const override final {
        return std::to_string(m_value);
    }
};

class BooleanCommandField : public CommandField
{
public:
    BooleanCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : CommandField(name, defaultValue, value)
    {}

    BooleanCommandField(std::string name, std::uint64_t defaultValue=0)
        : CommandField(name, defaultValue)
    {}

    virtual Type type() const override final {
        return Type::Boolean;
    }

    virtual int width() const override final {
        return 1;
    }

    virtual std::string representation() const override final {
        return std::to_string((m_value != 0) ? 1 : 0);
    }
};

class MnemonicCommandField : public CommandField
{
public:
    MnemonicCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : CommandField(name, defaultValue, value)
    {}

    MnemonicCommandField(std::string name, std::uint64_t defaultValue)
        : CommandField(name, defaultValue)
    {}

    virtual Type type() const override {
        return Type::Mnemonics;
    }
};

class Command
{
public:
    virtual int fieldCount() const = 0;
    virtual std::weak_ptr<CommandField> field(int index) const = 0;
    virtual void reset() = 0;

    virtual std::uint64_t commandWord() const = 0;
    virtual int width() const = 0;
    virtual void setCommandWord(std::uint64_t word) = 0;

    virtual std::shared_ptr<CommandTree> commandTree() const = 0;
};

#endif // COMMAND_H
