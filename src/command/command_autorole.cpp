#include "command_autorole.h"

namespace commands {

dpp::slashcommand AutoRoleCommand::GetDefinition(dpp::snowflake bot_id) const {
    dpp::slashcommand cmd("autorole", "Setting autorole server", bot_id);
    cmd.add_option(dpp::command_option(dpp::co_sub_command, "set", "Aktifkan autorole")
            .add_option(dpp::command_option(dpp::co_role, "role", "Pilih role", true))
        )
        .add_option(dpp::command_option(dpp::co_sub_command, "edit", "Edit role autorole")
            .add_option(dpp::command_option(dpp::co_role, "role", "Pilih role", true))
        )
        .add_option(dpp::command_option(dpp::co_sub_command, "disable", "Matiin autorole"))
        .set_default_permissions(dpp::p_administrator);
    return cmd;
}

void AutoRoleCommand::Execute(const CommandContext& ctx) {
    ctx.event.reply(
        dpp::message("Fitur autorole sedang dalam perbaikan (WIP) untuk migrasi struktur konfigurasi baru.")
        .set_flags(dpp::m_ephemeral)
    );
}

} // namespace commands
