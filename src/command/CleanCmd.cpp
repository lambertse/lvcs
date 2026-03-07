#include "git/Command.h"

namespace git {

CleanCommand::~CleanCommand() = default;

CleanCommand::CleanCommand() = default;

GIT_RC CleanCommand::execute() { return 0; }

GIT_RC CleanCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

