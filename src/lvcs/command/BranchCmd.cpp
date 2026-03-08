#include "lvcs/Command.h"

namespace lvcs {

BranchCommand::~BranchCommand() = default;

BranchCommand::BranchCommand() = default;

LVCS_RC BranchCommand::execute() { return 0; }

LVCS_RC BranchCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

