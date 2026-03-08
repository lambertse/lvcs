#include "lvcs/Command.h"

namespace lvcs {

CommitCommand::~CommitCommand() = default;

CommitCommand::CommitCommand() = default;

LVCS_RC CommitCommand::execute() { return 0; }

LVCS_RC CommitCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

