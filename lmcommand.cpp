#include "lmcommand.h"

#include <map>

using ArgumentType = LMCommand::ArgumentType;

static const std::map<ArgumentType, std::string> names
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
    {ArgumentType::InvDT,   "!СД"},
    {ArgumentType::InvDR,   "!ППД"}
};

std::string LMCommand::mnemonics(unsigned int opcode, bool formatM1)
{
    int m0 = (opcode >> 5) & 0x1F;
    int m1 = (opcode) & 0x1F;

    if (m0 > ArgumentTypeCount || m1 > ArgumentTypeCount)
        return "???";

    std::string result = "К" + names[m0];
    if (formatM1) {
        if (!(m0 <= One && m1 <= One))
            result += ", ";
        result += names[m1];
    }

    return result;
}

std::shared_ptr<CommandTree> LMCommand::commandTree() const
{
    std::shared_ptr<CommandTree> result(new CommandTree("МЛУ", deviceId()));

    CommandTree::Node *root = result->root();
    for (ArgumentType i = Zero; i < ArgumentTypeCount; i++) {
        std::string title = mnemonics(i << 5, false);
        std::unique_ptr<CommandTree::Group> group(new CommandTree::Group(title, deviceId(), root));
        for (ArgumentType j = Zero; j < ArgumentTypeCount; j++) {
            unsigned opcode = (i << 5) | j;
            std::unique_ptr<CommandTree::Leaf> cmd(new CommandTree::Leaf(title, opcode, deviceId(), group.get()));
            group->addChild(cmd);
        }
        root->addChild(group);
    }

    return result;
}
