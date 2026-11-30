#include "command_chatbot.h"
#include "../state/server_sessions.h"
#include "../state/user_sessions.h"

namespace commands {

dpp::slashcommand ChatbotCommand::GetDefinition(dpp::snowflake bot_id) const {
    dpp::slashcommand cmd("chatbot", "Command untuk chatbot AI", bot_id);
    cmd.add_option(
            dpp::command_option(dpp::co_sub_command, "check_memory", "Cek isi memori Anda di Database")
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "clear_memory", "Hapus memori Anda di Database")
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "history", "Cek histori percakapan server")
        );
    return cmd;
}

void ChatbotCommand::Execute(const CommandContext& ctx) {
    auto cmd_data = ctx.event.command.get_command_interaction();
    if (cmd_data.options.empty()) {
        ctx.event.reply(dpp::message("Pilih subcommand chatbot.").set_flags(dpp::m_ephemeral));
        return;
    }

    const std::string& subcommand = cmd_data.options[0].name;

    if (subcommand == "check_memory") {
        std::string user_id_str = std::to_string(ctx.event.command.usr.id);
        std::string memory = ctx.user_state.Get(user_id_str).memory;
        if (memory.empty()) {
            ctx.event.reply(dpp::message("Memori Anda masih kosong.").set_flags(dpp::m_ephemeral));
        } else {
            ctx.event.reply(dpp::message("Memori Anda: " + memory).set_flags(dpp::m_ephemeral));
        }
    } else if (subcommand == "clear_memory") {
        std::string user_id_str = std::to_string(ctx.event.command.usr.id);
        ctx.user_state.Get(user_id_str).memory = "";
        ctx.event.reply(dpp::message("Memori Anda telah dikosongkan.").set_flags(dpp::m_ephemeral));
    } else if (subcommand == "history") {
        uint64_t guild_id = ctx.event.command.guild_id;
        const auto& history = ctx.server_state.Get(guild_id).history;
        if (history.empty()) {
            ctx.event.reply(dpp::message("Histori percakapan server masih kosong.").set_flags(dpp::m_ephemeral));
        } else {
            std::string text = "Histori Chatbot Server:\n";
            for (const auto& line : history) {
                text += line + "\n";
            }
            ctx.event.reply(dpp::message(text).set_flags(dpp::m_ephemeral));
        }
    } else {
        ctx.event.reply(dpp::message("Subcommand tidak dikenal.").set_flags(dpp::m_ephemeral));
    }
}

} // namespace commands
