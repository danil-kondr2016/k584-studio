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

#include "btcommand.h"

using Nanoinstruction = BTCommand::Nanoinstruction;
using Bus = Nanoinstruction::Bus;

std::array<Nanoinstruction, 16> BTCommand::lookup_table_1 {
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M1,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::M1},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::M1},
    Nanoinstruction{Bus::M1,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::M1,   Bus::NONE, Bus::M2},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::R1},
    Nanoinstruction{Bus::R1,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::R1,   Bus::NONE, Bus::M1},
    Nanoinstruction{Bus::M1,   Bus::NONE, Bus::R1},
    Nanoinstruction{Bus::M3,   Bus::R1,   Bus::M1},
    Nanoinstruction{Bus::M1,   Bus::R1,   Bus::M3},
    Nanoinstruction{Bus::R2,   Bus::NONE, Bus::M1},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
};

std::array<Nanoinstruction, 16> BTCommand::lookup_table_2 {
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M2,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::M2},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::M2},
    Nanoinstruction{Bus::M2,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::M2,   Bus::NONE, Bus::M1},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
    Nanoinstruction{Bus::M3,   Bus::NONE, Bus::R2},
    Nanoinstruction{Bus::R2,   Bus::NONE, Bus::M3},
    Nanoinstruction{Bus::R2,   Bus::NONE, Bus::M2},
    Nanoinstruction{Bus::M2,   Bus::NONE, Bus::R2},
    Nanoinstruction{Bus::M3,   Bus::R2,   Bus::M2},
    Nanoinstruction{Bus::M2,   Bus::R2,   Bus::M3},
    Nanoinstruction{Bus::R1,   Bus::NONE, Bus::M2},
    Nanoinstruction{Bus::NONE, Bus::NONE, Bus::NONE},
};

std::map<std::uint8_t, std::vector<std::uint8_t>> BTCommand::tree_gen = {
    {0x00, {0x00}},
    {0x01, {0x01, 0x11, 0x21, 0x61, 0x81, 0x91, 0xA1, 0xB1, 0xC1, 0xD1, 0xE1}},
    {0x02, {0x02, 0x12, 0x22, 0x62, 0x82, 0x92, 0xA2, 0xB2, 0xC2, 0xD2, 0xE2}},
    {0x06, {0x06, 0x16, 0x26, 0x86, 0x96, 0xA6, 0xB6, 0xC6, 0xD6, 0xE6}},
    {0x08, {0x08, 0x18, 0x28, 0x68, 0x88, 0x98, 0xA8, 0xB8, 0xC8, 0xD8, 0xE8}},
    {0x09, {0x09, 0x19, 0x29, 0x69, 0x89, 0x99, 0xA9, 0xB9, 0xC9, 0xD9, 0xE9}},
    {0x0A, {0x0A, 0x1A, 0x2A, 0x6A, 0x8A, 0x9A, 0xAA, 0xBA, 0xCA, 0xDA, 0xEA}},
    {0x0B, {0x0B, 0x1B, 0x2B, 0x6B, 0x8B, 0x9B, 0xAB, 0xBB, 0xCB, 0xDB, 0xEB}},
    {0x0C, {0x0C, 0x1C, 0x2C, 0x6C, 0x8C, 0x9C, 0xAC, 0xBC, 0xCC, 0xDC, 0xEC}},
    {0x0D, {0x0D, 0x1D, 0x2D, 0x6D, 0x8D, 0x9D, 0xAD, 0xBD, 0xCD, 0xDD, 0xED}},
    {0x0E, {0x0E, 0x1E, 0x2E, 0x6E, 0x8E, 0x9E, 0xAE, 0xBE, 0xCE, 0xDE, 0xEE}},
    {0x10, {0x10}},
    {0x20, {0x20}},
    {0x60, {0x60}},
    {0x80, {0x80}},
    {0x90, {0x90}},
    {0xA0, {0xA0}},
    {0xB0, {0xB0}},
    {0xC0, {0xC0}},
    {0xD0, {0xD0}},
    {0xE0, {0xE0}},
};

std::string BTCommand::mnemonics(unsigned int opcode)
{
    int sc2 = (opcode >> 4) & 0x0F;
    int sc1 = (opcode & 0x0F);

    Nanoinstruction instr2 = lookup_table_2[sc2];
    Nanoinstruction instr1 = lookup_table_1[sc1];

    if ((opcode & 0xFF) == FORBIDDEN_OPCODE)
        return "???";

    if (instr1.source == Bus::NONE && instr2.source == Bus::NONE)
        return "НОП";

    std::string result;

    if (instr1.source != Bus::NONE) {
        result = Nanoinstruction::busToString(instr1.dest);
        if (instr1.temp != Bus::NONE) {
            result += " := " + Nanoinstruction::busToString(instr1.temp);
        }
        result += " := " + Nanoinstruction::busToString(instr1.source);

        if (instr2.source != Bus::NONE)
            result += ", ";
    }

    if (instr2.source != Bus::NONE) {
        result += Nanoinstruction::busToString(instr2.dest);
        if (instr2.temp != Bus::NONE) {
            result += " := " + Nanoinstruction::busToString(instr2.temp);
        }
        result += " := " + Nanoinstruction::busToString(instr2.source);
    }

    return result;
}

std::shared_ptr<CommandTree> BTCommand::commandTree() const
{
    std::shared_ptr<CommandTree> result(new CommandTree("БМПП", objectId()));
    CommandTree::Node *root = result->root();

    for (const std::pair<const std::uint8_t, std::vector<std::uint8_t>> &tree_entry : tree_gen) {
        if (tree_entry.second.size() == 1) {
            std::string title = mnemonics(tree_entry.second[0]);
            std::unique_ptr<CommandTree::Node> cmd(new CommandTree::Leaf(title, tree_entry.second[0], objectId(), root));
            root->addChild(std::move(cmd));
        }
        else if (tree_entry.second.size() > 1) {
            std::string title = mnemonics(tree_entry.first);
            std::unique_ptr<CommandTree::Node> group(new CommandTree::Group(title, objectId(), root));

            for (std::uint8_t opcode : tree_entry.second) {
                std::string title = mnemonics(opcode);
                std::unique_ptr<CommandTree::Node> cmd(new CommandTree::Leaf(title, opcode, objectId(), group.get()));
                group->addChild(std::move(cmd));
            }

            root->addChild(std::move(group));
        }
    }

    return result;
}
