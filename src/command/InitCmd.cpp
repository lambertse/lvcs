#include "git/Command.h"

namespace git {

InitCommand::~InitCommand() = default;

InitCommand::InitCommand() = default;

GIT_RC InitCommand::execute() { return 0; }

GIT_RC InitCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

