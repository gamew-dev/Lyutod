#ifndef COMMAND_GUILD_H
#define COMMAND_GUILD_H

#include "command_interface.h"

namespace commands {

class GuildCommand : public ICommand {
public:
    std::string GetName() const override { return "guild"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;
};

} // namespace commands

#endif // COMMAND_GUILD_H
