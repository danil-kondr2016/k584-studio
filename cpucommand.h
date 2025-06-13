#ifndef CPUCOMMAND_H
#define CPUCOMMAND_H

#include "command.h"

#include <map>

class CPUMnemonicCommandField : public MnemonicCommandField
{
private:
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    CPUMnemonicCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : MnemonicCommandField(name), m_defaultValue(defaultValue & 0x1FF), m_value(value & 0x1FF)
    {}

    CPUMnemonicCommandField(std::string name, std::uint64_t defaultValue=0)
        : CPUMnemonicCommandField(name, defaultValue, defaultValue)
    {}

    static std::string mnemonics(unsigned command, bool formatRF=true, bool formatOp=true);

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

class CPUCommand : public Command
{
private:
    std::shared_ptr<CPUMnemonicCommandField> m_cmdField;
public:
    struct Nanoinstruction {
        enum class Operation : std::uint8_t {
            NOP, SET_NC, ADD, AND, OR, XOR, NXOR,
            SUM, SET,
            LSL, LSR, ASL, ASR, RSL, RSR,
        };

        enum class Variable : std::uint8_t {
            NONE, RF0, RF1, RF2,
            RF3, RF4, RF5, RF6,
            RF7, WR, XWR, DO,
            WR_XWR,
        };

        enum class Argument : std::uint8_t {
            NONE, RF0, RF1, RF2,
            RF3, RF4, RF5, RF6,
            RF7, WR, XWR, DI
        };

        Operation operation;
        Variable target;
        Argument arg1 : 4;
        Argument arg2 : 4;
        bool inv_arg1 : 1;
        bool inv_arg2 : 1;
        bool wr_to_da : 1;

        static std::string argumentToString(Argument arg, bool formatRF=true) {
            static const std::map<Argument, std::string> argumentNames = {
                {Argument::NONE, ""},
                {Argument::RF0,  "РОН0"},
                {Argument::RF1,  "РОН1"},
                {Argument::RF2,  "РОН2"},
                {Argument::RF3,  "РОН3"},
                {Argument::RF4,  "РОН4"},
                {Argument::RF5,  "РОН5"},
                {Argument::RF6,  "РОН6"},
                {Argument::RF7,  "РОН7"},
                {Argument::WR,   "РР"},
                {Argument::XWR,  "РРР"},
                {Argument::DI,   "ШИНвх"}
            };

            static const std::map<Argument, std::string> argumentNamesNoRFNumber = {
                {Argument::NONE, ""},
                {Argument::RF0,  "РОН"},
                {Argument::RF1,  "РОН"},
                {Argument::RF2,  "РОН"},
                {Argument::RF3,  "РОН"},
                {Argument::RF4,  "РОН"},
                {Argument::RF5,  "РОН"},
                {Argument::RF6,  "РОН"},
                {Argument::RF7,  "РОН"},
                {Argument::WR,   "РР"},
                {Argument::XWR,  "РРР"},
                {Argument::DI,   "ШИНвх"}
            };

            return formatRF ? argumentNames[arg] : argumentNamesNoRFNumber[arg];
        }

        static std::stirng variableToString(Variable var, bool formatRF=true) {
            static const std::map<Variable, std::string> variableNames = {
                {Variable::NONE, ""},
                {Variable::RF0,  "РОН0"},
                {Variable::RF1,  "РОН1"},
                {Variable::RF2,  "РОН2"},
                {Variable::RF3,  "РОН3"},
                {Variable::RF4,  "РОН4"},
                {Variable::RF5,  "РОН5"},
                {Variable::RF6,  "РОН6"},
                {Variable::RF7,  "РОН7"},
                {Variable::WR,   "РР"},
                {Variable::XWR,  "РРР"},
                {Variable::DO,   "ШИНвых"},
                {Variable::WR_XWR, "(РР,РРР)"}
            };

            static const std::map<Variable, std::string> variableNamesNoRFNumber = {
                {Variable::NONE, ""},
                {Variable::RF0,  "РОН"},
                {Variable::RF1,  "РОН"},
                {Variable::RF2,  "РОН"},
                {Variable::RF3,  "РОН"},
                {Variable::RF4,  "РОН"},
                {Variable::RF5,  "РОН"},
                {Variable::RF6,  "РОН"},
                {Variable::RF7,  "РОН"},
                {Variable::WR,   "РР"},
                {Variable::XWR,  "РРР"},
                {Variable::DO,   "ШИНвых"},
                {Variable::WR_XWR, "(РР,РРР)"}
            };

            return formatRF ? variableNames[var] : variableNamesNoRFNumber[var];
        }
    };

    struct InstructionDescription {
        enum class Operation  {
            ALU, SUM, SET, LSL, LSR, ASL, ASR, RSL, RSR
        };

        enum class Argument {
            NONE, REG, WR, XWR, DI
        };

        enum class Variable {
            REG, WR, XWR, DO, WR_XWR
        };

        Operation operation;
        Argument arg1, arg2;
        Variable target;
        bool inv_arg1, inv_arg2;
        wchar_t bit_field[10];
        bool wr_to_da;
        wchar_t help[128];
        unsigned bit_value, bit_mask;
    };

    static const int instruction_kinds = 50;

    class InstructionDescriptionTable : public std::array<InstructionDescription, instruction_kinds>
    {
    public:
        InstructionDescriptionTable(std::initializer_list<InstructionDescription> array);
    };

    class NanoinstructionTable : public std::array<Nanoinstruction, 512>
    {
    private:
        void generateNanoinstruction(InstructionDescription &descr);
    public:
        NanoinstructionTable(InstructionDescriptionTable &table);
    };

    static InstructionDescriptionTable instruction_set;
    static const NanoinstructionTable lookup_table;

    CPUCommand() : Command("МИ БМП"), m_cmdField(new CPUMnemonicCommandField("МИ БМП", 136))
    {}

    virtual int fieldCount() const override {
        return 1;
    }

    virtual std::weak_ptr<CommandField> field(int index) const override {
        if (index < 0 || index > 1)
            throw std::out_of_range("field index out of range");

        return m_cmdField;
    }

    virtual int width() const override {
        return 9;
    }

    virtual void reset() override {
        m_cmdField->reset();
    }

    virtual std::uint64_t value() const override {
        return m_cmdField->value();
    }

    virtual void setValue(std::uint64_t newValue) override {
        m_cmdField->setValue(newValue);
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return m_cmdField->commandTree();
    }
};


#endif // CPUCOMMAND_H
