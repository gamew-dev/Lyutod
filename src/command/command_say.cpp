#include "command_say.h"

namespace commands {

dpp::slashcommand SayCommand::GetDefinition(dpp::snowflake bot_id) const {
    dpp::slashcommand cmd("say", "Bot says icixiwir echo", bot_id);
    cmd.add_option(dpp::command_option(dpp::co_string, "pesan", "Pesan yang akan dikirim", true))
       .add_option(dpp::command_option(dpp::co_channel, "channel", "Channel tujuan", true));
    return cmd;
}

void SayCommand::Execute(const CommandContext& ctx) {
    std::string pesan = std::get<std::string>(ctx.event.get_parameter("pesan"));
    dpp::snowflake channel_id = std::get<dpp::snowflake>(ctx.event.get_parameter("channel"));

    ctx.bot.message_create(dpp::message(channel_id, pesan).set_allowed_mentions(true, false, false, true));

    ctx.event.reply(
        dpp::message("don, coba cek <#" + std::to_string(channel_id) + ">.")
        .set_flags(dpp::m_ephemeral)
    );
}

} // namespace commands
