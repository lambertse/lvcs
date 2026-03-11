#pragma once

#include <memory>
#include <nlohmann/json.hpp>

#include "lvcs/Types.h"
#include "lvcs/Step.h"
namespace lvcs {

class User;
class Remote;
class ConfigStep : public Step {
 public:
  ConfigStep();
  ~ConfigStep() = default;
  LVCS_RC execute() override;

  LVCS_RC setUser(const std::shared_ptr<User>& user);
  LVCS_RC setRemote(const std::shared_ptr<Remote>& remote);

 private:
  LVCS_RC loadConfig();
  LVCS_RC saveConfig() const;
  LVCS_RC save_internal();

 private:
  nlohmann::json configJson_;
  std::shared_ptr<User> user_;
  std::shared_ptr<Remote> remote_;
};

}  // namespace lvcs
