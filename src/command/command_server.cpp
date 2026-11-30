#include "command_server.h"

namespace commands {

dpp::slashcommand ServerCommand::GetDefinition(dpp::snowflake bot_id) const {
  dpp::slashcommand cmd("server", "Command umum untuk server", bot_id);
  cmd.add_option(dpp::command_option(dpp::co_sub_command, "info", "Informasi server ini"))
      .add_option(dpp::command_option(dpp::co_sub_command, "icon", "Gambar icon server ini"));
  return cmd;
}

void ServerCommand::Execute(const CommandContext& ctx) {
  auto cmd_data = ctx.event.command.get_command_interaction();
  if (cmd_data.options.empty()) {
    ctx.event.reply(dpp::message("Pilih sub-perintah server!").set_flags(dpp::m_ephemeral));
    return;
  }

  const std::string& subcommand = cmd_data.options[0].name;

  if (subcommand == "info") {
    HandleInfo(ctx);
  } else if (subcommand == "icon") {
    HandleIcon(ctx);
  } else {
    ctx.event.reply(dpp::message("Sub-perintah tidak dikenali.").set_flags(dpp::m_ephemeral));
  }
}

void ServerCommand::HandleInfo(const CommandContext& ctx) {
  auto guild = ctx.event.command.get_guild();
  std::string owner = dpp::user().get_mention(guild.owner_id);
  std::string id = std::to_string(ctx.event.command.guild_id);

  uint64_t timestamp = static_cast<uint64_t>(guild.get_creation_time());
  std::string created = "<t:" + std::to_string(timestamp) + "> <t:" + std::to_string(timestamp) + ":R>";

  dpp::embed status = dpp::embed()
                          .set_color(dpp::colors::antique_bronze)
                          .set_title(guild.name)
                          .set_description(guild.description)
                          .add_field("Server Owner", owner, true)
                          .add_field("Server ID", id, true)
                          .add_field("Member", std::to_string(guild.member_count))
                          .add_field("Created", created)
                          .set_footer(dpp::embed_footer()
                                          .set_text("Lyudya bot")
                                          .set_icon("https://cdn.discordapp.com/attachments/1270735248472277004/"
                                                    "1370083495313145916/42802-givelove.png"))
                          .set_timestamp(time(nullptr));

  dpp::message msg(ctx.event.command.channel_id, status);
  ctx.event.reply(msg);
}

void ServerCommand::HandleIcon(const CommandContext& ctx) {
  auto guild = ctx.event.command.get_guild();
  std::string icon_url = guild.get_icon_url();
  if (icon_url.empty()) {
    ctx.event.reply("Server ini tidak memiliki icon kustom.");
    return;
  }

  dpp::embed embed =
      dpp::embed().set_color(dpp::colors::antique_bronze).set_title("Icon Server: " + guild.name).set_image(icon_url);

  ctx.event.reply(dpp::message(ctx.event.command.channel_id, embed));
}

}  // namespace commands
