#include <iostream>

#include "lvcs/Command.h"
#include "lvcs/ReturnCode.h"

namespace lvcs {

LVCSCommand::LVCSCommand() { steps_ = std::make_shared<Step>(); }

LVCS_RC LVCSCommand::execute() {
  if (!steps_) {
    return RC_ERROR_MISSING_ARGUMENT;
  }
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(rc = steps_->execute())) {
    return rc;
  }
  return rc;
}

LVCS_RC LVCSCommand::parse(int argc, const char* argv[]) { return RC_OK; }

}  // namespace lvcs
