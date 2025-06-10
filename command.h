#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <memory>

class CommandField
{
public:
    enum class Type {
        Boolean,
        Numeric,
        Mnemonics,
    };
private:
    std::string m_name;
    bool m_enabled;
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    CommandField(std::string name, std::uint64_t defaultValue=0, std::uint64_t value=defaultValue)
        : m_name(name), m_enabled(true), m_defaultValue(defaultValue), m_value(value)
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
    virtual std::string representation() const = 0;

    virtual void reset() {
        m_value = m_defaultValue;
    }
};

class NumericCommandField : public CommandField
{
public:
    NumericCommandField(std::string name, std::uint64_t defaultValue=0, std::uint64_t value=defaultValue)
        : CommandField(name, defaultValue, value)
    {}

    virtual Type type() const override final {
        return Type::Numeric;
    }

    virtual std::string representation() const override final {
        return std::to_string(m_value);
    }
};

class BooleanCommandField : public CommandField
{
public:
    BooleanCommandField(std::string name, std::uint64_t defaultValue=0, std::uint64_t value=defaultValue)
        : CommandField(name, defaultValue, value)
    {}

    virtual Type type() const override final {
        return Type::Boolean;
    }

    virtual std::string representation() const override final {
        return std::to_string((m_value != 0) ? 1 : 0);
    }
};

class MnemonicCommandField : public CommandField
{
public:
    MnemonicCommandField(std::string name, std::uint64_t defaultValue=0, std::uint64_t value=defaultValue)
        : CommandField(name, defaultValue, value)
    {}

    virtual Type type() const override {
        return Type::Mnemonics;
    }
};

template <int CommandFieldCount>
class Command
{
private:
    std::array<std::shared_ptr<CommandField>, CommandFieldCount> m_fields;
public:
    int fieldCount() const { return CommandFieldCount; }
    std::weak_ptr<CommandField> field(int index) {
        return m_fields[index];
    }

    void reset() {
        for (std::shared_ptr<CommandField> field: m_fields)
            field->reset();
    }

    virtual std::uint64_t commandWord() const = 0;
};

#endif // COMMAND_H
