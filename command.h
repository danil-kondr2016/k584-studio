#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "namedvalue.h"

class CommandField : public NamedValue
{
public:
    CommandField(std::string name) : NamedValue(name) {}

    virtual std::string representation() const = 0;
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;
};

class NumericCommandField : public CommandField
{
private:
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    NumericCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : CommandField(name), m_defaultValue(defaultValue), m_value(value)
    {}

    NumericCommandField(std::string name, std::uint64_t defaultValue=0)
        : NumericCommandField(name, defaultValue, defaultValue)
    {}

    virtual Type type() const override final {
        return Type::Numeric;
    }

    virtual int width() const override final {
        return -1;
    }

    virtual std::uint64_t value() const override final {
        return m_value;
    }

    virtual void setValue(std::uint64_t newValue) override final {
        m_value = newValue;
    }

    virtual void reset() override final {
        m_value = m_defaultValue;
    }

    virtual std::string representation() const override final {
        return std::to_string(m_value);
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override final {
        return std::shared_ptr<CommandTree>(nullptr);
    }
};

class BooleanCommandField : public CommandField
{
private:
    bool m_defaultValue;
    bool m_value;
public:
    BooleanCommandField(std::string name, bool defaultValue, bool value)
        : CommandField(name), m_defaultValue(defaultValue), m_value(value)
    {}

    BooleanCommandField(std::string name, bool defaultValue=false)
        : BooleanCommandField(name, defaultValue, defaultValue)
    {}

    virtual Type type() const override final {
        return Type::Boolean;
    }

    virtual int width() const override final {
        return 1;
    }

    virtual std::uint64_t value() const override final {
        return m_value;
    }

    virtual void setValue(std::uint64_t newValue) override final {
        m_value = newValue;
    }

    virtual void reset() override final {
        m_value = m_defaultValue;
    }

    virtual std::string representation() const override final {
        return std::to_string(m_value ? 1 : 0);
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override final {
        return std::shared_ptr<CommandTree>(nullptr);
    }
};

class MnemonicCommandField : public CommandField
{
public:
    MnemonicCommandField(std::string name)
        : CommandField(name)
    {}

    virtual Type type() const override {
        return Type::Mnemonics;
    }
};

class Command : public NamedValue
{
public:
    Command(std::string name) : NamedValue(name)
    {}

    virtual Type type() const override {
        return Type::Command;
    }

    virtual int fieldCount() const = 0;
    virtual std::weak_ptr<CommandField> field(int index) const = 0;
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;
};

#endif // COMMAND_H
