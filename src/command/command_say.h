#ifndef COMMAND_SAY_H
#define COMMAND_SAY_H

#include "command_interface.h"

namespace commands {

class SayCommand : public ICommand {
public:
    std::string GetName() const override { return "say"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;
};

} // namespace commands

#endif // COMMAND_SAY_H
