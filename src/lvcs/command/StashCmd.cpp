#include "lvcs/Command.h"

namespace lvcs {

StashCommand::~StashCommand() = default;

StashCommand::StashCommand() = default;

LVCS_RC StashCommand::execute() { return 0; }

LVCS_RC StashCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

