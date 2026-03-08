#include "lvcs/Command.h"

namespace lvcs {

CheckoutCommand::~CheckoutCommand() = default;

CheckoutCommand::CheckoutCommand() = default;

LVCS_RC CheckoutCommand::execute() { return 0; }

LVCS_RC CheckoutCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

