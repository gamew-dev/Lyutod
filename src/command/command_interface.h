#ifndef COMMAND_INTERFACE_H
#define COMMAND_INTERFACE_H

#include "command_context.h"
#include <string>

namespace commands {

/**
 * @brief Interface for Discord Slash Commands.
 * 
 * Each command implements its name, its Discord slashcommand definition,
 * and its execution handler.
 */
class ICommand {
public:
    virtual ~ICommand() = default;

    /// Unique command name (e.g. "bot", "say", "server")
    virtual std::string GetName() const = 0;

    /// Generates the dpp::slashcommand definition for Discord API registration
    virtual dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const = 0;

    /// Executes the command interaction
    virtual void Execute(const CommandContext& ctx) = 0;
};

} // namespace commands

#endif // COMMAND_INTERFACE_H
