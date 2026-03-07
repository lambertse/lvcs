#include "git/Command.h"

namespace git {

CommitCommand::~CommitCommand() = default;

CommitCommand::CommitCommand() = default;

GIT_RC CommitCommand::execute() { return 0; }

GIT_RC CommitCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

