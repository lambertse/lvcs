#include "git/Command.h"

namespace git {

ResetCommand::~ResetCommand() = default;

ResetCommand::ResetCommand() = default;

GIT_RC ResetCommand::execute() { return 0; }

GIT_RC ResetCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

