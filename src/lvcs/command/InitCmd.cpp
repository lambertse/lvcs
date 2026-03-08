#include "lvcs/Command.h"

namespace lvcs {

InitCommand::~InitCommand() = default;

InitCommand::InitCommand() = default;

LVCS_RC InitCommand::execute() { return 0; }

LVCS_RC InitCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

