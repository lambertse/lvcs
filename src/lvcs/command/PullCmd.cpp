#include "lvcs/Command.h"

namespace lvcs {

PullCommand::~PullCommand() = default;

PullCommand::PullCommand() = default;

LVCS_RC PullCommand::execute() { return 0; }

LVCS_RC PullCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

