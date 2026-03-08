#include "lvcs/Command.h"

namespace lvcs {

PushCommand::~PushCommand() = default;

PushCommand::PushCommand() = default;

LVCS_RC PushCommand::execute() { return 0; }

LVCS_RC PushCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

