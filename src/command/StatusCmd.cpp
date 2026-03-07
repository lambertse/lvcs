#include "git/Command.h"

namespace git {

StatusCommand::~StatusCommand() = default;

StatusCommand::StatusCommand() = default;

GIT_RC StatusCommand::execute() { return 0; }

GIT_RC StatusCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

