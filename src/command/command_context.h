#ifndef COMMAND_CONTEXT_H
#define COMMAND_CONTEXT_H

#include <dpp/dpp.h>

class BotSessionState;
class ServerSessionState;
class UserSessionState;
class ButtonSessionState;

namespace commands {

/**
 * @brief Context data passed to every slash command execution.
 * 
 * Provides unified access to DPP cluster, slash command event,
 * and bot state managers without tight coupling.
 */
struct CommandContext {
    dpp::cluster& bot;
    const dpp::slashcommand_t& event;
    BotSessionState& bot_state;
    ServerSessionState& server_state;
    UserSessionState& user_state;
    ButtonSessionState& button_state;
};

} // namespace commands

#endif // COMMAND_CONTEXT_H
