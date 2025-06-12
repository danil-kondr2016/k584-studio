#ifndef CPUCOMMAND_H
#define CPUCOMMAND_H

#include "command.h"

class CPUCommand : public MnemonicCommandField
{
private:
    std::uint64_t m_defaultValue;
    std::uint64_t m_value;
public:
    CPUCommand(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : MnemonicCommandField(name), m_defaultValue(defaultValue & 0x1FF), m_value(value & 0x1FF)
    {}

    CPUCommand(std::string name, std::uint64_t defaultValue=0)
        : CPUCommand(name, defaultValue, defaultValue)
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
};


#endif // CPUCOMMAND_H
