#pragma once
#include <memory>
#include <nlohmann/json.hpp>
#include <string>

#include "lvcs/Types.h"

namespace lvcs {

class User;
class Remote;

class Config {
 public:
  Config();
  ~Config() = default;

  nlohmann::json getConfigJson() const;

  LVCS_RC setUser(const std::shared_ptr<User>& user);
  LVCS_RC setRemote(const std::shared_ptr<Remote>& remote);
  std::shared_ptr<User> getUser() const;
  std::shared_ptr<Remote> getRemote() const;
  LVCS_RC save();

 private:
  LVCS_RC loadConfig();
  LVCS_RC writeConfig() const;
  LVCS_RC updateConfig();

 private:
  nlohmann::json configJson_;
  std::shared_ptr<User> user_;
  std::shared_ptr<Remote> remote_;
};

}  // namespace lvcs
