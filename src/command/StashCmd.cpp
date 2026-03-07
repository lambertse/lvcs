#include "git/Command.h"

namespace git {

StashCommand::~StashCommand() = default;

StashCommand::StashCommand() = default;

GIT_RC StashCommand::execute() { return 0; }

GIT_RC StashCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

