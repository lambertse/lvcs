#include "lvcs/Config.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/User.h"
#include "lvcs/utils/FileSystem.h"

namespace lvcs {

Config::Config() {}

LVCS_RC Config::setUserName(const std::string& name) {
  if (!user_) {
    user_ = std::make_shared<User>(name, "");
  } else {
    user_->setName(name);
  }
  return RC_OK;
}

LVCS_RC Config::setUserEmail(const std::string& email) {
  if (!user_) {
    user_ = std::make_shared<User>("", email);
  } else {
    user_->setEmail(email);
  }
  return RC_OK;
}

LVCS_RC Config::exec() const { 
  if(!fs::exists(".lvcs")) {
    return RC_ERROR_LVCS_FOLDER_NOT_EXISTS;
  }

  return RC_OK; }

}  // namespace lvcs
