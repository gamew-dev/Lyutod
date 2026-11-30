#include "command_user.h"

namespace commands {

dpp::slashcommand UserCommand::GetDefinition(dpp::snowflake bot_id) const {
  dpp::slashcommand cmd("user", "Command utilitas user", bot_id);
  cmd.add_option(dpp::command_option(dpp::co_sub_command, "info", "Cek info user")
                     .add_option(dpp::command_option(dpp::co_user, "user", "Pilih user (opsional)", false)))
      .add_option(dpp::command_option(dpp::co_sub_command, "avatar", "Cek profil avatar user")
                      .add_option(dpp::command_option(dpp::co_user, "user", "Pilih user (opsional)", false)));
  return cmd;
}

void UserCommand::Execute(const CommandContext& ctx) {
  auto cmd_data = ctx.event.command.get_command_interaction();
  if (cmd_data.options.empty()) {
    ctx.event.reply(dpp::message("Pilih sub-perintah user!").set_flags(dpp::m_ephemeral));
    return;
  }

  const std::string& subcommand = cmd_data.options[0].name;

  if (subcommand == "info") {
    HandleInfo(ctx);
  } else if (subcommand == "avatar") {
    HandleAvatar(ctx);
  } else {
    ctx.event.reply(dpp::message("Sub-perintah tidak dikenali.").set_flags(dpp::m_ephemeral));
  }
}

void UserCommand::HandleInfo(const CommandContext& ctx) {
  dpp::user user = ctx.event.command.usr;
  auto param = ctx.event.get_parameter("user");
  if (param.index() != 0) {
    dpp::snowflake user_id = std::get<dpp::snowflake>(param);
    if (ctx.event.command.resolved.users.find(user_id) != ctx.event.command.resolved.users.end()) {
      user = ctx.event.command.resolved.users.at(user_id);
    }
  }

  uint64_t timestamp = static_cast<uint64_t>(user.get_creation_time());
  std::string created = "<t:" + std::to_string(timestamp) + "> <t:" + std::to_string(timestamp) + ":R>";
  std::string imgURL = user.get_avatar_url(2048, dpp::i_png, true);

  dpp::embed embed = dpp::embed()
                         .set_color(dpp::colors::red_blood)
                         .set_title("User Info")
                         .set_thumbnail(imgURL)
                         .set_author(user.global_name.empty() ? user.username : user.global_name, user.get_url(),
                                     user.get_default_avatar_url())
                         .add_field("User", user.get_mention())
                         .add_field("User ID", std::to_string(user.id))
                         .add_field("Account Creation", created)
                         .set_footer(dpp::embed_footer()
                                         .set_text("Lyudya bot")
                                         .set_icon("https://cdn.discordapp.com/attachments/1270735248472277004/"
                                                   "1370083495313145916/42802-givelove.png"))
                         .set_timestamp(time(nullptr));

  ctx.event.reply(dpp::message(ctx.event.command.channel_id, embed));
}

void UserCommand::HandleAvatar(const CommandContext& ctx) {
  dpp::user user = ctx.event.command.usr;
  auto param = ctx.event.get_parameter("user");
  if (param.index() != 0) {
    dpp::snowflake user_id = std::get<dpp::snowflake>(param);
    if (ctx.event.command.resolved.users.find(user_id) != ctx.event.command.resolved.users.end()) {
      user = ctx.event.command.resolved.users.at(user_id);
    }
  }

  std::string imgURL = user.get_avatar_url(2048, dpp::i_png, true);

  dpp::embed embed = dpp::embed()
                         .set_color(dpp::colors::red_blood)
                         .set_title("Avatar: " + (user.global_name.empty() ? user.username : user.global_name))
                         .set_image(imgURL)
                         .set_timestamp(time(nullptr));

  ctx.event.reply(dpp::message(ctx.event.command.channel_id, embed));
}

}  // namespace commands
