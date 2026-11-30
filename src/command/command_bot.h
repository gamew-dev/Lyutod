#ifndef COMMAND_BOT_H
#define COMMAND_BOT_H

#include "command_interface.h"

namespace commands {

class BotCommand : public ICommand {
public:
    std::string GetName() const override { return "bot"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;

private:
    void HandleStatus(const CommandContext& ctx);
    void HandleInvite(const CommandContext& ctx);
    void HandleInfo(const CommandContext& ctx);
};

} // namespace commands

#endif // COMMAND_BOT_H
