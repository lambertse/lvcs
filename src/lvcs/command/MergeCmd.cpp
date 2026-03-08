#include "lvcs/Command.h"

namespace lvcs {

MergeCommand::~MergeCommand() = default;

MergeCommand::MergeCommand() = default;

LVCS_RC MergeCommand::execute() { return 0; }

LVCS_RC MergeCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

