#include "git/Command.h"

namespace git {

BranchCommand::~BranchCommand() = default;

BranchCommand::BranchCommand() = default;

GIT_RC BranchCommand::execute() { return 0; }

GIT_RC BranchCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

