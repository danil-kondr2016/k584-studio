#ifndef COMMAND_H
#define COMMAND_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "namedvalue.h"

class CommandDecoder
{
private:
    std::uint64_t m_deviceId;
public:
    CommandDecoder(std::uint64_t deviceId) : m_deviceId(deviceId)
    {}

    enum class FieldType {
        Numeric, Boolean, Mnemonic
    };

    std::uint64_t deviceId() const {
        return m_deviceId;
    }

    virtual int width() const = 0;

    virtual int fieldCount() const = 0;
    virtual std::string fieldName(int index) const = 0;
    virtual FieldType fieldType(int index) const = 0;
    virtual int mainField() const = 0;

    enum class RepresentationType {
        Default, Decimal, Binary, Hexadecimal, Mnemonic
    };

    virtual std::string fieldRepresentation(int index, std::uint64_t value, RepresentationType type=RepresentationType::Default) const = 0;
    virtual std::uint64_t value(const std::vector<std::uint64_t> &fieldValues) const = 0;
    virtual std::uint64_t defaultValue() const = 0;

    virtual std::vector<std::uint64_t> fieldValues(std::uint64_t value) const = 0;
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;
};

class BooleanCommandDecoder : public CommandDecoder
{
private:
    std::string m_name;
public:
    BooleanCommandDecoder(std::uint64_t deviceId, std::string name="")
        : CommandDecoder(deviceId), m_name(name)
    {}

    virtual int width() const override {return 1;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return m_name;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Boolean;
    };

    virtual int mainField() const override {return 0;}

    virtual std::string fieldRepresentation(int index, std::uint64_t value, RepresentationType type) const override {
        if (index > 1 && index < 0)
            throw std::out_of_range("field index out of bounds");

        switch (type) {
        case RepresentationType::Default:
        case RepresentationType::Mnemonic:
            return std::to_string(value != 0);
        default:
            return std::to_string((value != 0) ? 1 : 0);
        }
    }

    virtual std::uint64_t value(const std::vector<std::uint64_t> &fieldValues) const override {
        return fieldValues[0];
    }

    virtual std::uint64_t defaultValue() const override {
        return false;
    };

    virtual std::vector<std::uint64_t> fieldValues(std::uint64_t value) const override {
        return {value ? 1 : 0};
    };
    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return std::shared_ptr<CommandTree>(nullptr);
    }
};

class FullMicrocodeCommand
{
private:
    std::vector<std::shared_ptr<CommandDecoder>> m_deviceCommands;
public:
    FullMicrocodeCommand()
    {}

    int width() const {
        int result = 0;
        for (std::shared_ptr<CommandDecoder> field: m_deviceCommands)
            result += field->width();

        return result;
    }

    int fieldCount() const {
        return m_deviceCommands.size();
    }

    std::weak_ptr<CommandDecoder> field(int index) const {
        return m_deviceCommands[index];
    }

    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > 64)
            throw std::runtime_error("command word width will exceed 64 bits");

        m_deviceCommands.push_back(field);
    }

    std::uint64_t value(const std::vector<std::uint64_t> &deviceCommandValues) const
    {
        std::uint64_t result = 0;

        for (int i = 0; i < deviceCommandValues.size() && i < m_deviceCommands.size(); i++) {
            int w = m_deviceCommands[i]->width();
            std::uint64_t mask = (std::uint64_t(1) << w) - 1;

            result <<= w;
            result |= deviceCommandValues[i] & mask;
        }

        return result;
    }

    void decodeValues(std::uint64_t codeword, const std::vector<std::shared_ptr<NamedValue>> &inputValues) const
    {
        int i = 0;

        int totalWidth = width();
        for (int i = 0; i < inputValues.size() && i < m_deviceCommands.size(); i++) {
            int devWidth = m_deviceCommands[i]->width();

            std::uint64_t mask = ((std::uint64_t(1) << (totalWidth - devWidth)) - 1);
            inputValues[i]->setValue((codeword >> (totalWidth - devWidth)) & mask);
            totalWidth -= devWidth;
        }
    }

    std::vector<std::uint64_t> decodeValues(std::uint64_t codeword) const
    {
        int i = 0;

        int totalWidth = width();
        std::vector<std::uint64_t> result;
        for (int i = 0; i < m_deviceCommands.size(); i++) {
            int devWidth = m_deviceCommands[i]->width();
            std::uint64_t codewordMask = (std::uint64_t(1) << totalWidth) - 1;
            std::uint64_t afterMask = (std::uint64_t(1) << (totalWidth - devWidth)) - 1;
            std::uint64_t mask = codewordMask & ~afterMask;

            result.push_back((codeword & mask) >> (totalWidth - devWidth));
            totalWidth -= devWidth;
        }

        return result;
    }
};

#endif // COMMAND_H
