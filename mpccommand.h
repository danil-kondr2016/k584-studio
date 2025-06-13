#ifndef MPCCOMMAND_H
#define MPCCOMMAND_H

#include <vector>
#include <string>

#include "command.h"

class MPCMnemonicCommandField : public MnemonicCommandField
{
private:
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    MPCMnemonicCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : MnemonicCommandField(name), m_defaultValue(defaultValue & 0x1FF), m_value(value & 0x1FF)
    {}

    MPCMnemonicCommandField(std::string name, std::uint64_t defaultValue=0)
        : MPCMnemonicCommandField(name, defaultValue, defaultValue)
    {}

    static std::string mnemonics(unsigned command);

    virtual int width() const override final {
        return 9;
    }

    virtual std::uint64_t value() const override final {
        return m_value;
    }

    virtual void setValue(std::uint64_t newValue) override final {
        m_value = newValue & 0x1FF;
    }

    virtual void reset() override final {
        m_value = m_defaultValue;
    }

    virtual std::string representation() const override final;
    virtual std::shared_ptr<CommandTree> commandTree() const override;
};


class MPCCommand : public Command
{
private:
    std::array<std::shared_ptr<CommandField>, 2> m_cmdFields;
public:
    struct Nanoinstruction {
        enum class Operation : std::uint8_t {
            NONE, ADM, ADS, ATR, ATM, ATS, PT, APS,
            OUT, PTR, AB, MPS, IN
        };

        Operation command;
        std::uint8_t offset;
        std::uint16_t mask;
    };

    static const int address_mask = 0x3FF;
    static const int address_mask_2 = 0xFFC;
    static const int address_shift = 2;
    static const std::array<Nanoinstruction, 32> lookup_table;

    MPCCommand() : Command("МИ БМУ")
    {
        m_cmdFields[0] = std::shared_ptr<CommandField>(new MPCMnemonicCommandField("МИ БМУ", 0x2000));
        m_cmdFields[1] = std::shared_ptr<CommandField>(new NumericCommandField("Адрес БМУ", 0));
    }

    virtual int width() const {
        return 14;
    }

    virtual std::uint64_t value() const override;
    virtual void setValue(std::uint64_t newValue) override;
    virtual void reset() override;

    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return m_cmdFields[0]->commandTree();
    }

    virtual int fieldCount() const override {
        return m_cmdFields.size();
    }

    virtual std::weak_ptr<CommandField> field(int index) const override {
        return m_cmdFields[index];
    }
};

#endif // MPCCOMMAND_H
