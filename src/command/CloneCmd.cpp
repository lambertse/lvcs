#include "git/Command.h"

namespace git {

CloneCommand::~CloneCommand() = default;

CloneCommand::CloneCommand() = default;

GIT_RC CloneCommand::execute() { return 0; }

GIT_RC CloneCommand::parse(const char* argv[]) { return 0; }

}  // namespace git

