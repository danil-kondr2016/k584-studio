#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "namedvalue.h"

// не слишком ли жирно создавать классы полей команды?
// можно ж ведь всё это запаковать в один класс Command

/*
 * class Command : public NamedValue
 * {
 *     Command(std::string name) : NamedValue(name)
 *     {}
 *
 *     virtual Type type() const override {
 *         return Type::Command;
 *     }
 *
 *     virtual int fieldCount() const = 0;
 *     virtual FieldType fieldType(int index) const = 0;
 *     virtual std::uint64_t fieldValue(int index) const = 0;
 *     virtual void setFieldValue(int index, std::uint64_t value) = 0;
 *     virtual std::shared_ptr<CommandTree> commandTree() const = 0;
 * };
 */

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

class BooleanCommand : public Command
{
private:
    std::shared_ptr<BooleanCommandField> m_cmdField;
public:
    BooleanCommand(std::string name, bool defaultValue, bool value)
        : Command(name)
        , m_cmdField(new BooleanCommandField(name, defaultValue, value))
    {}

    BooleanCommand(std::string name, bool defaultValue=false)
        : BooleanCommand(name, defaultValue, defaultValue)
    {}

    virtual int fieldCount() const override {
        return 1;
    }

    virtual std::weak_ptr<CommandField> field(int index) const override {
        if (index < 0 || index > 1)
            throw std::out_of_range("field index out of range");
        return m_cmdField;
    }

    virtual std::uint64_t value() const override {
        return m_cmdField->value();
    }

    virtual void setValue(std::uint64_t newValue) override {
        m_cmdField->setValue(newValue);
    }

    virtual void reset() override {
        m_cmdField->reset();
    }

    virtual int width() const override {
        return m_cmdField->width();
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return m_cmdField->commandTree();
    }
};

class FullMicrocodeCommand
{
private:
    std::vector<std::shared_ptr<NamedValue>> m_deviceCommands;
public:
    FullMicrocodeCommand()
    {}

    int width() const {
        int result = 0;
        for (std::shared_ptr<NamedValue> field: m_deviceCommands)
            result += field->width();

        return result;
    }

    int fieldCount() const {
        return m_deviceCommands.size();
    }

    std::weak_ptr<NamedValue> field(int index) const {
        return m_deviceCommands[index];
    }

    void addField(std::shared_ptr<NamedValue> field) {
        if (width() + field->width() > 64)
            throw std::runtime_error("command word width will exceed 64 bits");

        m_deviceCommands.push_back(field);
    }

    std::uint64_t value() const {
        std::uint64_t result = 0;
        for (std::shared_ptr<NamedValue> field : m_deviceCommands) {
            std::uint64_t mask = (1 << field->width()) - 1;
            result = (result << field->width()) | (field->value() & mask);
        }

        return result;
    }

    void setValue(std::uint64_t newValue) {
        std::uint64_t mask = 0;
        int shift = width();

        for (std::shared_ptr<NamedValue> field: m_deviceCommands) {
            shift -= field->width();
            mask = ((1 << field->width()) - 1);

            field->setValue((newValue >> shift) & mask);
        }
    }
};

#endif // COMMAND_H
