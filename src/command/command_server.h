#ifndef COMMAND_SERVER_H
#define COMMAND_SERVER_H

#include "command_interface.h"

namespace commands {

class ServerCommand : public ICommand {
public:
    std::string GetName() const override { return "server"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;

private:
    void HandleInfo(const CommandContext& ctx);
    void HandleIcon(const CommandContext& ctx);
};

} // namespace commands

#endif // COMMAND_SERVER_H
