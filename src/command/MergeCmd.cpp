#include "git/Command.h"

namespace git {

MergeCommand::~MergeCommand() = default;

MergeCommand::MergeCommand() = default;

GIT_RC MergeCommand::execute() { return 0; }

GIT_RC MergeCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

