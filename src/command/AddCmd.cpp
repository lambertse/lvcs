#include "git/Command.h"
#include "git/Logger.h"

namespace git {

AddCommand::~AddCommand() = default;

AddCommand::AddCommand() = default;

GIT_RC AddCommand::execute() {
  LOG_INFO("Executing 'git add' command");
  return 0;
}

GIT_RC AddCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git
