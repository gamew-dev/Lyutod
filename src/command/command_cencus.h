#ifndef COMMAND_CENSUS_H
#define COMMAND_CENSUS_H

#include "command_interface.h"

namespace commands {

class CensusCommand : public ICommand {
public:
    std::string GetName() const override { return "sensus"; }
    dpp::slashcommand GetDefinition(dpp::snowflake bot_id) const override;
    void Execute(const CommandContext& ctx) override;
};

} // namespace commands

#endif // COMMAND_CENSUS_H
