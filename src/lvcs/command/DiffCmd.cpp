#include "lvcs/Command.h"

namespace lvcs {

DiffCommand::~DiffCommand() = default;

DiffCommand::DiffCommand() = default;

LVCS_RC DiffCommand::execute() { return 0; }

LVCS_RC DiffCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

