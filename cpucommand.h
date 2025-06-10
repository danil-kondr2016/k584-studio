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

    virtual std::string representation() const override;
};

class CPUCommand : public Command<2>
{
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

    using InstructionDescriptionTable = std::array<InstructionDescription, instruction_kinds>;

    class NanoinstructionTable : public std::array<Nanoinstruction, 512>
    {
    private:
        void alu(InstructionDescription &descr);
        void sum(InstructionDescription &descr);
        void set(InstructionDescription &descr);
        void lsl(InstructionDescription &descr);
        void lsr(InstructionDescription &descr);
        void asl(InstructionDescription &descr);
        void asr(InstructionDescription &descr);
        void rsl(InstructionDescription &descr);
        void rsr(InstructionDescription &descr);
    public:
        NanoinstructionTable(InstructionDescriptionTable &table);
    };

    static InstructionDescriptionTable instruction_set;
    static const NanoinstructionTable lookup_table;

    CPUCommand();
    virtual std::uint64_t commandWord() const = 0;
};


#endif // CPUCOMMAND_H
