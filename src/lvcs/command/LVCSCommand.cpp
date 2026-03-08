#include <iostream>

#include "lvcs/Command.h"
#include "lvcs/ReturnCode.h"

namespace lvcs {

LVCS_RC LVCSCommand::execute() {
  if (!helpString_.empty()) {
    std::cout << helpString_ << std::endl;
    return RC_OK_SHOW_HELP;
  }
  return RC_ERROR_MISSING_ARGUMENT;
}

LVCS_RC LVCSCommand::parse(int argc, const char* argv[]) { return RC_OK; }

}  // namespace lvcs
