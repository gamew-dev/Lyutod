#ifndef COMMAND_AUTOROLE_H
#define COMMAND_AUTOROLE_H

#include "command_interface.h"

namespace commands {

class AutoRoleCommand : public ICommand {
public:
    std::string GetName() const override { return "autorole"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;
};

} // namespace commands

#endif // COMMAND_AUTOROLE_H
