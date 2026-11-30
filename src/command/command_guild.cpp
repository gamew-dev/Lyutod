#include "command_guild.h"

namespace commands {

dpp::slashcommand GuildCommand::GetDefinition(dpp::snowflake bot_id) const {
    dpp::slashcommand cmd("guild", "Command untuk guild khusus admin", bot_id);
    cmd.add_option(
            dpp::command_option(dpp::co_sub_command, "sync", "Sinkronisasi database server")
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "logger", "Log debug untuk server")
                .add_option(
                    dpp::command_option(dpp::co_string, "mode", "Mode logger", true)
                        .add_choice(dpp::command_option_choice("add", "add"))
                        .add_choice(dpp::command_option_choice("remove", "remove"))
                )
        )
        .set_default_permissions(dpp::p_administrator);
    return cmd;
}

void GuildCommand::Execute(const CommandContext& ctx) {
    ctx.event.reply(
        dpp::message("Fitur guild sync/logger sedang dalam perbaikan (WIP).")
        .set_flags(dpp::m_ephemeral)
    );
}

} // namespace commands
