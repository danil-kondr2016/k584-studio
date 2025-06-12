#ifndef CPUCOMMAND_H
#define CPUCOMMAND_H

#include "command.h"

class CPUMnemonicsCommandField : public MnemonicCommandField
{
private:

public:
    CPUMnemonicsCommandField(std::string name, std::uint64_t defaultValue, std::uint64_t value)
        : MnemonicCommandField(name, defaultValue, value)
    {}

    CPUMnemonicsCommandField(std::string name, std::uint64_t defaultValue=0)
        : MnemonicCommandField(name, defaultValue)
    {}

    static std::string mnemonics(unsigned command, bool formatCarry=true, bool carry=false, bool formatRF=true, bool formatOp=true);

    virtual int width() const override {
        return 9;
    }

    virtual std::string representation() const override;
};

class CPUCommand : public Command
{
private:
    std::array<std::shared_ptr<CommandField>, 2> m_fields;
    std::shared_ptr<CommandTree> m_commandTree;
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

    CPUCommand();
    virtual int fieldCount() const override {
        return m_fields.size();
    }

    virtual std::weak_ptr<CommandField> field(int index) const override {
        return m_fields[index];
    }

    virtual void reset() override {
        for (std::shared_ptr<CommandField> field: m_fields)
            field->reset();
    }

    virtual std::uint64_t commandWord() const override;

    virtual int width() const override;
    virtual void setCommandWord(std::uint64_t word) override;

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};


#endif // CPUCOMMAND_H
