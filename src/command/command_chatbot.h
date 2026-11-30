#ifndef COMMAND_CHATBOT_H
#define COMMAND_CHATBOT_H

#include "command_interface.h"

namespace commands {

class ChatbotCommand : public ICommand {
public:
    std::string GetName() const override { return "chatbot"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;
};

} // namespace commands

#endif // COMMAND_CHATBOT_H
