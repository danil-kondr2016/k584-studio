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

#include "lmcommand.h"

#include <map>

using ArgumentType = LMCommand::ArgumentType;

static std::map<ArgumentType, std::string> names
{
    {ArgumentType::Zero, "0"},
    {ArgumentType::One, "1"},
    {ArgumentType::InvCO3, "!ПАЛУ3"},
    {ArgumentType::InvCO2, "!ПАЛУ2"},
    {ArgumentType::InvCO1, "!ПАЛУ1"},
    {ArgumentType::InvCO0, "!ПАЛУ0"},
    {ArgumentType::InvWRLFT, "!СДЛ1"},
    {ArgumentType::InvWRRT, "!СДП1"},
    {ArgumentType::InvXWRLFT, "!СДЛ2"},
    {ArgumentType::InvXWRRT, "!СДП2"},
    {ArgumentType::InvXWR0, "!РРР0"},
    {ArgumentType::InvXWR3, "!РРР3"},
    {ArgumentType::InvA15,  "!A15"},
    {ArgumentType::InvB15,  "!B15"},
    {ArgumentType::InvDTM,   "!СД"},
    {ArgumentType::InvDRA,   "!ППД"}
};

std::string LMCommand::mnemonics(unsigned int opcode, bool formatM1)
{
    int m0 = (opcode >> 5) & 0x1F;
    int m1 = (opcode) & 0x1F;

    if (m0 > ArgumentTypeCount || m1 > ArgumentTypeCount)
        return "???";

    std::string result = "К" + names[static_cast<ArgumentType>(m0)];
    if (formatM1) {
        if (!(m0 <= One && m1 <= One))
            result += ", ";
        result += names[static_cast<ArgumentType>(m1)];
    }

    return result;
}

std::shared_ptr<CommandTree> LMCommand::commandTree() const
{
    std::shared_ptr<CommandTree> result(new CommandTree("МЛУ", objectId()));

    CommandTree::Node *root = result->root();
    for (int i = Zero; i < ArgumentTypeCount; i++) {
        std::string title = mnemonics(i << 5, false);
        std::unique_ptr<CommandTree::Group> group(new CommandTree::Group(title, objectId(), root));
        for (int j = Zero; j < ArgumentTypeCount; j++) {
            unsigned opcode = (i << 5) | j;
            std::string title = mnemonics(opcode);
            std::unique_ptr<CommandTree::Leaf> cmd(new CommandTree::Leaf(title, opcode, objectId(), group.get()));
            group->addChild(std::move(cmd));
        }
        root->addChild(std::move(group));
    }

    return result;
}
