#include "git/Command.h"

namespace git {

LogCommand::~LogCommand() = default;

LogCommand::LogCommand() = default;

GIT_RC LogCommand::execute() { return 0; }

GIT_RC LogCommand::parse(const char* argv[]) { return 0; }

}  // namespace git

