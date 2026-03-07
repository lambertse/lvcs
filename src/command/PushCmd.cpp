#include "git/Command.h"

namespace git {

PushCommand::~PushCommand() = default;

PushCommand::PushCommand() = default;

GIT_RC PushCommand::execute() { return 0; }

GIT_RC PushCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

