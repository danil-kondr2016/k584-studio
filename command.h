#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "namedvalue.h"

class Command : public NamedValue
{
public:
    enum class FieldType {
        Numeric, Boolean, Mnemonic
    };
    Command(std::string name) : NamedValue(name)
    {}

    virtual Type type() const override {
        return Type::Command;
    }

    virtual int fieldCount() const = 0;
    virtual std::string fieldName(int index) const = 0;
    virtual FieldType fieldType(int index) const = 0;
    virtual std::uint64_t fieldValue(int index) const = 0;
    virtual void setFieldValue(int index, std::uint64_t value) = 0;
    virtual std::string fieldRepresentation(int index) const = 0;
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;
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
