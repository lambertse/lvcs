#include "git/Command.h"

namespace git {

DiffCommand::~DiffCommand() = default;

DiffCommand::DiffCommand() = default;

GIT_RC DiffCommand::execute() { return 0; }

GIT_RC DiffCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

