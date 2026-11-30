#include "command_cencus.h"

namespace commands {

dpp::slashcommand CensusCommand::GetDefinition(dpp::snowflake bot_id) const {
    dpp::slashcommand cmd("sensus", "Setting channel sensus jumlah member", bot_id);
    cmd.add_option(
            dpp::command_option(dpp::co_sub_command, "add", "Aktifkan sensus count")
                .add_option(
                    dpp::command_option(dpp::co_string, "mode", "Jenis member yang dihitung", true)
                        .add_choice(dpp::command_option_choice("semua members", "members"))
                        .add_choice(dpp::command_option_choice("human ajah", "human"))
                        .add_choice(dpp::command_option_choice("bot doang", "bot"))
                )
                .add_option(
                    dpp::command_option(dpp::co_string, "nama_channel", "(OPSIONAL) nama custom channel", false)
                )
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "remove", "Nonaktifkan fitur sensus count")
                .add_option(
                    dpp::command_option(dpp::co_string, "mode", "Jenis channel yang mau dihapus", true)
                        .add_choice(dpp::command_option_choice("all members", "members"))
                        .add_choice(dpp::command_option_choice("yg human ajah", "human"))
                        .add_choice(dpp::command_option_choice("bot", "bot"))
                )
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "edit", "Edit nama channel")
                .add_option(
                    dpp::command_option(dpp::co_string, "mode", "Jenis member yang dihitung", true)
                        .add_choice(dpp::command_option_choice("semua members", "members"))
                        .add_choice(dpp::command_option_choice("human ajah", "human"))
                        .add_choice(dpp::command_option_choice("bot doang", "bot"))
                )
                .add_option(dpp::command_option(dpp::co_string, "nama", "Nama barunya", true))
        )
        .add_option(
            dpp::command_option(dpp::co_sub_command, "sync", "Sinkronisasi & update semua channel sensus")
        )
        .set_default_permissions(dpp::p_administrator);
    return cmd;
}

void CensusCommand::Execute(const CommandContext& ctx) {
    ctx.event.reply(
        dpp::message("Fitur sensus sedang dalam perbaikan (WIP).")
        .set_flags(dpp::m_ephemeral)
    );
}

} // namespace commands
