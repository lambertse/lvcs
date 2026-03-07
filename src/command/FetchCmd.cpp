#include "git/Command.h"

namespace git {

FetchCommand::~FetchCommand() = default;

FetchCommand::FetchCommand() = default;

GIT_RC FetchCommand::execute() { return 0; }

GIT_RC FetchCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

