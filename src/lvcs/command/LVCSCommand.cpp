#include "lvcs/Command.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {

LVCSCommand::LVCSCommand(CommandType commandType) : commandType_(commandType) {
  steps_ = std::make_shared<Step>();
}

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

LVCS_RC LVCSCommand::parse(int argc, const char* argv[]) {
  if (commandType_ != CommandType::INIT &&
      commandType_ != CommandType::COMPLETION &&
      commandType_ != CommandType::INTERNAL_COMPLETE) {
    if (!fs::exists(PathDefinition::getInstance().LVCSDir())) {
      LOG_ERROR("Not a lvcs repository (or any of the parent directories)");
      return RC_ERROR_LVCS_FOLDER_NOT_EXISTS;
    }
  }
  return RC_OK;
}

}  // namespace lvcs
