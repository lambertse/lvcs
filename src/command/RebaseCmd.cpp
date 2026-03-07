#include "git/Command.h"

namespace git {

RebaseCommand::~RebaseCommand() = default;

RebaseCommand::RebaseCommand() = default;

GIT_RC RebaseCommand::execute() { return 0; }

GIT_RC RebaseCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

