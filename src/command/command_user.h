#ifndef COMMAND_USER_H
#define COMMAND_USER_H

#include "command_interface.h"

namespace commands {

class UserCommand : public ICommand {
public:
    std::string GetName() const override { return "user"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;

private:
    void HandleInfo(const CommandContext& ctx);
    void HandleAvatar(const CommandContext& ctx);
};

} // namespace commands

#endif // COMMAND_USER_H
