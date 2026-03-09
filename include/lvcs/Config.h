#pragma once

#include <memory>
#include <nlohmann/json.hpp>

#include "lvcs/Types.h"
#include "nlohmann/json_fwd.hpp"
namespace lvcs {
class Config {
 public:
  Config();
  ~Config() = default;

  LVCS_RC setUserName(const std::string& name);
  LVCS_RC setUserEmail(const std::string& email);

  LVCS_RC exec();

 private:
  LVCS_RC loadConfig();
  LVCS_RC saveConfig() const;
  LVCS_RC exec_internal();

 private:
  nlohmann::json configJson_;
  std::shared_ptr<class User> user_;
};

}  // namespace lvcs
