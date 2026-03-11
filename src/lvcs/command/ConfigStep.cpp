#include "lvcs/command/ConfigStep.h"

#include <fstream>

#include "lvcs/Define.h"
#include "lvcs/Logger.h"
#include "lvcs/Remote.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"
#include "lvcs/utils/FileSystem.h"

namespace lvcs {

ConfigStep::ConfigStep() {}

LVCS_RC ConfigStep::setUser(const std::shared_ptr<User>& user) {
  user_ = user;
  return RC_OK;
}

LVCS_RC ConfigStep::setRemote(const std::shared_ptr<Remote>& remote) {
  remote_ = remote;
  return RC_OK;
}

LVCS_RC ConfigStep::execute() {
  LVCS_RC rc = 0;
  if (RC_FAILURE(rc = loadConfig())) {
    return rc;
  }

  if (RC_FAILURE(rc = save_internal())) {
    return rc;
  }

  if (RC_FAILURE(rc = saveConfig())) {
    return rc;
  }

  return rc;
}

LVCS_RC ConfigStep::loadConfig() {
  if (!fs::exists(LVCS_PATH)) {
    return RC_ERROR_LVCS_FOLDER_NOT_EXISTS;
  }
  if (!fs::exists(LVCS_CONFIG_PATH)) {
    LOG_VERBOSE("ConfigStep file does not exist, creating a new one");
    std::ofstream configFile(LVCS_CONFIG_PATH);
    if (!configFile) {
      LOG_ERROR("Failed to create config file at %s", LVCS_CONFIG_PATH);
      return RC_UNKNOWN_ERROR;
    }
    configFile << "{}";
    configFile.close();
  }
  // read file content into memory
  std::ifstream configFile(LVCS_CONFIG_PATH);
  std::string configContent((std::istreambuf_iterator<char>(configFile)),
                            std::istreambuf_iterator<char>());
  std::string err;
  configJson_ = nlohmann::json::parse(configContent);
  if (!err.empty()) {
    LOG_ERROR("Failed to parse config file: %s", err.c_str());
    return RC_ERROR_PARSER_INVALID_ARGUMENT;
  }

  return RC_OK;
}

LVCS_RC ConfigStep::saveConfig() const {
  std::ofstream configFile(LVCS_CONFIG_PATH);
  if (!configFile) {
    LOG_ERROR("Failed to open config file for writing at %s", LVCS_CONFIG_PATH);
    return RC_UNKNOWN_ERROR;
  }
  configFile << configJson_.dump();
  configFile.close();
  return RC_OK;
}

LVCS_RC ConfigStep::save_internal() {
  LVCS_RC rc = RC_ERROR_MISSING_ARGUMENT;
  if (user_) {
    if (auto userName = user_->getName(); !userName.empty()) {
      configJson_["user"]["name"] = userName;
      LOG_VERBOSE("Current user name: %s", userName.c_str());
      rc = RC_OK;
    }
    if (auto email = user_->getEmail(); !email.empty()) {
      configJson_["user"]["email"] = email;
      LOG_VERBOSE("Current user email: %s", email.c_str());
      rc = RC_OK;
    }
  }

  if (remote_) {
    if (auto url = remote_->getUrl(); !url.empty()) {
      configJson_["remote"]["url"] = url;
      LOG_VERBOSE("Current remote url: %s", url.c_str());
      rc = RC_OK;
    }
    if (auto fetch = remote_->getFetch(); !fetch.empty()) {
      configJson_["remote"]["fetch"] = fetch;
      LOG_VERBOSE("Current remote fetch: %s", fetch.c_str());
      rc = RC_OK;
    }
  }
  return rc;
}

}  // namespace lvcs
