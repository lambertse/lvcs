#include "lvcs/Command.h"

namespace lvcs {

ResetCommand::~ResetCommand() = default;

ResetCommand::ResetCommand() = default;

LVCS_RC ResetCommand::execute() { return 0; }

LVCS_RC ResetCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

