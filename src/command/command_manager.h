#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

#include "command_interface.h"
#include <unordered_map>
#include <memory>
#include <vector>

namespace commands {

/**
 * @brief Registry and dispatcher for all Discord Slash Commands.
 */
class CommandManager {
public:
    CommandManager() = default;

    /// Register an individual command
    void Register(std::unique_ptr<ICommand> command);

    /// Register all default bot commands
    void RegisterDefaultCommands();

    /// Dispatch slash command event to the appropriate command handler. Returns true if routed.
    bool Route(const CommandContext& ctx);

    /// Bulk register all command definitions with Discord (global or for specific guild)
    void RegisterToDiscord(dpp::cluster& bot, dpp::snowflake guild_id = 0);

    /// Delete all slash commands registered on a specific guild (fixes duplicate commands)
    void ClearGuildCommands(dpp::cluster& bot, dpp::snowflake guild_id);

    /// Delete all globally registered slash commands
    void ClearGlobalCommands(dpp::cluster& bot);

    /// Get all registered commands
    const std::unordered_map<std::string, std::unique_ptr<ICommand>>& GetCommands() const;

private:
    std::unordered_map<std::string, std::unique_ptr<ICommand>> commands_;
};

} // namespace commands

#endif // COMMAND_MANAGER_H
