#include "lvcs/Command.h"

namespace lvcs {

StatusCommand::~StatusCommand() = default;

StatusCommand::StatusCommand() = default;

LVCS_RC StatusCommand::execute() { return 0; }

LVCS_RC StatusCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

