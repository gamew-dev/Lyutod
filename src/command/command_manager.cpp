#include "command_manager.h"

#include "command_bot.h"
#include "command_say.h"
#include "command_server.h"
#include "command_user.h"
#include "command_autorole.h"
#include "command_cencus.h"
#include "command_guild.h"
#include "command_chatbot.h"

#include <iostream>

namespace commands {

void CommandManager::Register(std::unique_ptr<ICommand> command) {
    if (!command) return;
    std::string name = command->GetName();
    commands_[name] = std::move(command);
}

void CommandManager::RegisterDefaultCommands() {
    Register(std::make_unique<BotCommand>());
    Register(std::make_unique<SayCommand>());
    Register(std::make_unique<ServerCommand>());
    Register(std::make_unique<UserCommand>());
    Register(std::make_unique<AutoRoleCommand>());
    Register(std::make_unique<CensusCommand>());
    Register(std::make_unique<GuildCommand>());
    Register(std::make_unique<ChatbotCommand>());
}

bool CommandManager::Route(const CommandContext& ctx) {
    std::string command_name = ctx.event.command.get_command_name();
    auto it = commands_.find(command_name);
    if (it != commands_.end()) {
        it->second->Execute(ctx);
        return true;
    }
    return false;
}

void CommandManager::RegisterToDiscord(dpp::cluster& bot, dpp::snowflake guild_id) {
    std::vector<dpp::slashcommand> slash_commands;
    slash_commands.reserve(commands_.size());

    for (const auto& [name, cmd] : commands_) {
        dpp::slashcommand def = cmd->GetDefinition(bot.me.id);
        slash_commands.push_back(def);
    }

    if (guild_id != 0) {
        // Guild-specific registration (instant update, good for testing)
        bot.guild_bulk_command_create(slash_commands, guild_id, [](const dpp::confirmation_callback_t& result) {
            if (result.is_error()) {
                std::cerr << "[CommandManager] Gagal mendaftarkan guild commands: "
                          << result.get_error().message << "\n";
            } else {
                std::cout << "[CommandManager] Berhasil mendaftarkan semua guild commands!\n";
            }
        });
    } else {
        // Global registration
        bot.global_bulk_command_create(slash_commands, [](const dpp::confirmation_callback_t& result) {
            if (result.is_error()) {
                std::cerr << "[CommandManager] Gagal mendaftarkan global commands: "
                          << result.get_error().message << "\n";
            } else {
                std::cout << "[CommandManager] Berhasil mendaftarkan semua global commands!\n";
            }
        });
    }
}

void CommandManager::ClearGuildCommands(dpp::cluster& bot, dpp::snowflake guild_id) {
    std::cout << "[CommandManager] Menghapus semua slash command lokal di server " << guild_id << "...\n";
    bot.guild_bulk_command_delete(guild_id, [guild_id](const dpp::confirmation_callback_t& result) {
        if (result.is_error()) {
            std::cerr << "[CommandManager] Gagal menghapus guild commands untuk " << guild_id
                      << ": " << result.get_error().message << "\n";
        } else {
            std::cout << "[CommandManager] Berhasil membersihkan semua slash command lokal di server "
                      << guild_id << "!\n";
        }
    });
}

void CommandManager::ClearGlobalCommands(dpp::cluster& bot) {
    std::cout << "[CommandManager] Menghapus semua slash command global...\n";
    bot.global_bulk_command_delete([](const dpp::confirmation_callback_t& result) {
        if (result.is_error()) {
            std::cerr << "[CommandManager] Gagal menghapus global commands: "
                      << result.get_error().message << "\n";
        } else {
            std::cout << "[CommandManager] Berhasil membersihkan semua slash command global!\n";
        }
    });
}

const std::unordered_map<std::string, std::unique_ptr<ICommand>>& CommandManager::GetCommands() const {
    return commands_;
}

} // namespace commands
