#include "git/Command.h"

namespace git {

CherryPickCommand::~CherryPickCommand() = default;

CherryPickCommand::CherryPickCommand() = default;

GIT_RC CherryPickCommand::execute() { return 0; }

GIT_RC CherryPickCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

