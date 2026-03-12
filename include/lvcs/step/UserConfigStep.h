#pragma once

#include <memory>

#include "lvcs/Step.h"
#include "lvcs/Types.h"
namespace lvcs {

class UserConfigStep : public Step {
 public:
  UserConfigStep();
  ~UserConfigStep() = default;
  LVCS_RC execute() override;
  LVCS_RC setUser(std::shared_ptr<class User> user);

 private:
  std::shared_ptr<class Config> config_;
};

}  // namespace lvcs
