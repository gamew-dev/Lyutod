#include "command_bot.h"
#include "../core/utils.h"
#include "../state/bot_state.h"
#include <dpp/unicode_emoji.h>

namespace commands {

dpp::slashcommand BotCommand::GetDefinition(dpp::snowflake bot_id) const {
  dpp::slashcommand cmd("bot", "Info dan utilitas bot", bot_id);
  cmd.add_option(dpp::command_option(dpp::co_sub_command, "status", "Cek status dan performa bot"))
      .add_option(dpp::command_option(dpp::co_sub_command, "invite", "Dapatkan link invite bot"))
      .add_option(dpp::command_option(dpp::co_sub_command, "info", "Informasi mengenai bot"));
  return cmd;
}

void BotCommand::Execute(const CommandContext& ctx) {
  auto cmd_data = ctx.event.command.get_command_interaction();
  if (cmd_data.options.empty()) {
    ctx.event.reply(dpp::message("Pilih sub-perintah yang tersedia!").set_flags(dpp::m_ephemeral));
    return;
  }

  const std::string& subcommand = cmd_data.options[0].name;

  if (subcommand == "status") {
    HandleStatus(ctx);
  } else if (subcommand == "invite") {
    HandleInvite(ctx);
  } else if (subcommand == "info") {
    HandleInfo(ctx);
  } else {
    ctx.event.reply(dpp::message("Sub-perintah tidak dikenali.").set_flags(dpp::m_ephemeral));
  }
}

void BotCommand::HandleStatus(const CommandContext& ctx) {
  std::string title = "Lyudya";
  std::string version = ctx.bot_state.GetBotVersion();
  if (version.empty()) version = "0.8";

  dpp::embed status =
      dpp::embed()
          .set_color(dpp::colors::red_blood)
          .set_title(title)
          .set_thumbnail("https://cdn.discordapp.com/attachments/1270735248472277004/1370083493148889210/29605-omg.gif")
          .set_description("Bot random gabut over engineered")
          .add_field("Status", utils::GetStatus())
          .add_field("Uptime Bot", utils::GetTime(ctx.bot_state.start_time_))
          .add_field("Latency", utils::GetPing(ctx.bot), true)
          .add_field("Memory", utils::GetRam(), true)
          .set_footer(dpp::embed_footer()
                          .set_text("Lyudya v" + version)
                          .set_icon("https://cdn.discordapp.com/attachments/1270735248472277004/1370083495313145916/"
                                    "42802-givelove.png"))
          .set_timestamp(time(nullptr));

  dpp::message msg(ctx.event.command.channel_id, status);

  msg.add_component(dpp::component()
                        .add_component(dpp::component()
                                           .set_emoji(dpp::unicode_emoji::left_arrow)
                                           .set_type(dpp::cot_button)
                                           .set_id("cmd_status|left")
                                           .set_style(dpp::cos_primary))
                        .add_component(dpp::component()
                                           .set_emoji(dpp::unicode_emoji::right_arrow)
                                           .set_type(dpp::cot_button)
                                           .set_id("cmd_status|right")
                                           .set_style(dpp::cos_primary)));

  ctx.event.reply(msg);
}

void BotCommand::HandleInvite(const CommandContext& ctx) {
  ctx.event.reply("ga bowleh <:hehe:1367132706663698503>");
}

void BotCommand::HandleInfo(const CommandContext& ctx) {
  ctx.event.reply("Lyudya - Discord multipurpose bot written in C++ (D++).");
}

}  // namespace commands
