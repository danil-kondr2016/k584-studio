/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef CPUCOMMAND_H
#define CPUCOMMAND_H

#include "commanddecoder.h"
#include "objectid.h"

#include <map>

class CPUCommand : public CommandDecoder
{
    using ObjID = ObjectID::ObjectID;
public:
    CPUCommand(ObjID deviceId) : CommandDecoder(deviceId)
    {}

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
            static std::map<Argument, std::string> argumentNames = {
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

            static std::map<Argument, std::string> argumentNamesNoRFNumber = {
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

        static std::string variableToString(Variable var, bool formatRF=true) {
            static std::map<Variable, std::string> variableNames = {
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

            static std::map<Variable, std::string> variableNamesNoRFNumber = {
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
        unsigned bit_value = 0, bit_mask = 0;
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

    static std::string mnemonics(unsigned command, bool formatRF=true, bool formatOp=true);

    virtual int fieldCount() const override {
        return 1;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index is out of range");

        return FieldType::Mnemonic;
    }

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index is out of range");

        return "МИ БМП";
    }

    virtual int mainField() const override {return 0;}

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override;

    virtual int width() const override {
        return 9;
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0] & 0x1FF;
    }

    virtual CodeWord defaultValue() const override {
        return 136;
    }

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value & 0x1FF};
    }

    virtual std::shared_ptr<CommandTree> commandTree() const override;
};


#endif // CPUCOMMAND_H
