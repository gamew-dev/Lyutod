/**
 *  BotHandler.h
 *
 *  @brief Declaration of the BotHandler class
 *
 *  This class is designed to be the main controller for the program/bot flow,
 *  in which it handles the inputs it receives and processes them for later use.
 *  The BotHandler class is responsible for creating messages, reacting
 *  to messages, and handling various commands.
 *
 *  @author Hissats
 */

#ifndef BOTHANDLER_H
#define BOTHANDLER_H

#include <cstdint>
#include "../command/command_manager.h"

namespace dpp {

struct cluster;
struct ready_t;
struct log_t;
struct message_create_t;
struct slashcommand_t;
struct button_click_t;
struct guild_member_add_t;
struct guild_member_remove_t;
struct guild_create_t;

}

class BotSessionState;
class ButtonSessionState;
class ServerSessionState;
class UserSessionState;

struct BotStartupOptions {
    dpp::snowflake clean_guild_id = 0;
    dpp::snowflake dev_guild_id = 0;
    bool clean_global = false;
    bool no_register = false;
    bool exit_after_sync = false;
};

class BotHandler
{
    public:

    /// ctor
    BotHandler(BotSessionState& bot_state,
               ButtonSessionState& button_state,
               ServerSessionState& server_state,
               UserSessionState& user_state,
               const BotStartupOptions& options = {});

    void OnReady(dpp::cluster& bot, const dpp::ready_t& event);
    void OnLog(dpp::cluster& bot, const dpp::log_t& event);
    void OnMessageCreate(dpp::cluster& bot, const dpp::message_create_t& event);
    void OnSlashCommand(dpp::cluster& bot, const dpp::slashcommand_t& event);
    void OnButtonClick(dpp::cluster& bot, const dpp::button_click_t& event);
    void OnGuildMemberAdd(dpp::cluster& bot, const dpp::guild_member_add_t& event);
    void OnGuildMemberRemove(dpp::cluster& bot, const dpp::guild_member_remove_t& event);
    void OnGuildCreate(dpp::cluster& bot, const dpp::guild_create_t& event);
    void OnTimer();


    private:

    BotSessionState& bot_state_;
    ButtonSessionState& button_state_;
    ServerSessionState& server_state_;
    UserSessionState& user_state_;

    BotStartupOptions options_;
    commands::CommandManager command_manager_;

};

#endif // BOTHANDLER_H
