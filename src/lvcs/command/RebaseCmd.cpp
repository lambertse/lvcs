#include "lvcs/Command.h"

namespace lvcs {

RebaseCommand::~RebaseCommand() = default;

RebaseCommand::RebaseCommand() = default;

LVCS_RC RebaseCommand::execute() { return 0; }

LVCS_RC RebaseCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

