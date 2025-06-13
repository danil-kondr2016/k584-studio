#ifndef MPCCOMMAND_H
#define MPCCOMMAND_H

#include <vector>
#include <string>

#include "command.h"

#include <map>

class MPCCommand : public Command
{
private:
    std::uint16_t m_opcode, m_argument;

    static const int R_FIELD_MASK = 3;

    static const int A_FIELD_MASK = 0x3FF;
    static const int A_FIELD_SHIFT = 2;

    static const int F_FIELD_SHIFT = 12;
    static const int F_FIELD_MASK = 3;
public:
    struct Nanoinstruction {
        enum class Operation : std::uint8_t {
            NONE, ADM, ADS, ATR, ATM, ATS, PT, APS,
            OUT, PTR, AB, MPS, IN
        };

        Operation command;
        std::uint8_t offset;
        std::uint16_t mask;
        bool uses_register;

        static std::string operationToString(Operation op) {
            static std::map<Operation, std::string> operationNames = {
                {Operation::NONE, ""},
                {Operation::ADM,  "АДМ"},
                {Operation::ADS,  "АДС"},
                {Operation::ATR,  "АТР"},
                {Operation::ATM,  "АТМ"},
                {Operation::ATS,  "АТС"},
                {Operation::PT,   "ПТ"},
                {Operation::APS,  "АПС"},
                {Operation::OUT,  "Вых"},
                {Operation::PTR,  "ПТР"},
                {Operation::AB,   "АБ"},
                {Operation::MPS,  "ВМП"},
                {Operation::IN,   "Вх"}
            };

            return operationNames[op];
        }
    };

    static const std::array<Nanoinstruction, 32> lookup_table;

    MPCCommand()
        : Command("МИ БМУ"), m_opcode(0x2000), m_argument(0)
    {

    }

    virtual int width() const {
        return 14;
    }

    virtual std::uint64_t value() const override;
    virtual void setValue(std::uint64_t newValue) override;
    virtual void reset() override {
        m_opcode = 0x2000;
        m_argument = 0;
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;

    virtual int fieldCount() const override {
        return 2;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return FieldType::Mnemonic;
        case 1:;
        }

        return FieldType::Numeric;
    }

    virtual std::string fieldName(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return "МИ БМУ";
        case 1: return "Адрес БМУ";
        }
    }

    virtual std::uint64_t fieldValue(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return m_opcode;
        case 1: return m_argument;
        }

        return -1;
    }

    virtual void setFieldValue(int index, std::uint64_t value) override;

    static std::string mnemonics(unsigned command);

    virtual std::string fieldRepresentation(int index) const override;
};

#endif // MPCCOMMAND_H
