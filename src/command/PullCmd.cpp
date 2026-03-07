#include "git/Command.h"

namespace git {

PullCommand::~PullCommand() = default;

PullCommand::PullCommand() = default;

GIT_RC PullCommand::execute() { return 0; }

GIT_RC PullCommand::parse(const char* argv[]) { return 0; }

}  // namespace git

