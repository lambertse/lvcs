#include "lvcs/Command.h"

namespace lvcs {

CleanCommand::~CleanCommand() = default;

CleanCommand::CleanCommand() = default;

LVCS_RC CleanCommand::execute() { return 0; }

LVCS_RC CleanCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

