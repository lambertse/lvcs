#include "lvcs/Config.h"

#include <fstream>
#include <memory>

#include "lvcs/Define.h"
#include "lvcs/FileSystem.h"
#include "lvcs/Logger.h"
#include "lvcs/Remote.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"

namespace lvcs {

Config::Config() : user_(nullptr), remote_(nullptr) {
  if (RC_FAILURE(loadConfig())) {
    LOG_ERROR("Failed to load config, using default configuration");
    configJson_ = nlohmann::json::object();
  }
}

LVCS_RC Config::loadConfig() {
  if (!fs::exists(LVCS_PATH)) {
    return RC_ERROR_LVCS_FOLDER_NOT_EXISTS;
  }
  if (!fs::exists(LVCS_CONFIG_PATH)) {
    LOG_VERBOSE("ConfigStep file does not exist, creating a new one");
    std::ofstream configFile(LVCS_CONFIG_PATH);
    if (!configFile) {
      LOG_ERROR("Failed to create config file at %s", LVCS_CONFIG_PATH);
      return RC_ERROR_UNKNOWN;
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

  auto userJson = configJson_["user"];
  if (userJson.is_object()) {
    if (userJson.contains("name") && userJson["name"].is_string() &&
        userJson.contains("email") && userJson["email"].is_string()) {
      std::string name = userJson["name"].get<std::string>();
      std::string email = userJson["email"].get<std::string>();
      user_ = std::make_shared<User>(name, email);
    }
  }

  // auto remotesJson = configJson_["remote"];
  // if (remotesJson.is_object()) {
  //   for (auto& [remoteName, remoteInfo] : remotesJson.items()) {
  //     std::string url = remoteInfo["url"].get<std::string>();
  //     auto remote = std::make_shared<Remote>(remoteName, url);
  //     remote->setUrl(url);
  //   }
  // }
  // TODO: Need to update remote_ to remotes_

  return RC_OK;
}

LVCS_RC Config::writeConfig() const {
  std::ofstream configFile(LVCS_CONFIG_PATH);
  if (!configFile) {
    LOG_ERROR("Failed to open config file for writing at %s", LVCS_CONFIG_PATH);
    return RC_ERROR_UNKNOWN;
  }
  configFile << configJson_.dump();
  configFile.close();
  return RC_OK;
}

LVCS_RC Config::updateConfig() {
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
    std::string remoteName = remote_->getName();
    std::string url = remote_->getUrl();
    if (url.empty()) {
      configJson_["remote"].erase(remoteName);
      LOG_VERBOSE("Remote %s removed", remoteName.c_str());
    } else {
      std::string fetch = remote_->getFetch();
      configJson_["remote"][remoteName]["url"] = url;
      LOG_VERBOSE("Current remote url: %s", url.c_str());
      configJson_["remote"][remoteName]["fetch"] = fetch;
      LOG_VERBOSE("Current remote fetch: %s", fetch.c_str());
    }
    rc = RC_OK;
  }
  return rc;
}

LVCS_RC Config::setUser(const std::shared_ptr<User>& user) {
  user_ = user;
  return RC_OK;
}

LVCS_RC Config::setRemote(const std::shared_ptr<Remote>& remote) {
  remote_ = remote;
  return RC_OK;
}

std::shared_ptr<User> Config::getUser() const { return user_; }

std::shared_ptr<Remote> Config::getRemote() const { return remote_; }

nlohmann::json Config::getConfigJson() const { return configJson_; }

LVCS_RC Config::save() {
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(rc = updateConfig())) {
    LOG_ERROR("Failed to update config: %d", rc);
    return rc;
  }
  if (RC_FAILURE(rc = writeConfig())) {
    LOG_ERROR("Failed to write config: %d", rc);
    return rc;
  }
  return rc;
}

}  // namespace lvcs
