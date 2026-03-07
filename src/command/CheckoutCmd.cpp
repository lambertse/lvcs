#include "git/Command.h"

namespace git {

CheckoutCommand::~CheckoutCommand() = default;

CheckoutCommand::CheckoutCommand() = default;

GIT_RC CheckoutCommand::execute() { return 0; }

GIT_RC CheckoutCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace git

