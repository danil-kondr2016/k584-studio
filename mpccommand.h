#ifndef MPCCOMMAND_H
#define MPCCOMMAND_H

#include <vector>
#include <string>

#include "commanddecoder.h"

#include <map>

class MPCCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    static const int R_FIELD_MASK = 3;

    static const int A_FIELD_MASK = 0x3FF;
    static const int A_FIELD_SHIFT = 2;

    static const int F_FIELD_SHIFT = 12;
    static const int F_FIELD_MASK = 3;

    MPCCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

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

    virtual int width() const override {
        return 14;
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

    virtual int mainField() const override {return 0;}

    virtual std::string fieldName(int index) const override {
        if (index > fieldCount() || index < 0)
            throw std::out_of_range("field index is out of range");

        switch (index) {
        case 0: return "МИ БМУ";
        case 1: return "Адрес БМУ";
        }

        return "";
    }

    static std::string mnemonics(unsigned command);

    virtual std::string fieldRepresentation(int index, std::uint64_t value, RepresentationType type) const override;

    virtual std::uint64_t value(const std::vector<std::uint64_t> &fieldValues) const override;

    virtual std::uint64_t defaultValue() const override {
        return 0x2000;
    }

    virtual std::vector<std::uint64_t> fieldValues(std::uint64_t value) const override;
};

#endif // MPCCOMMAND_H
