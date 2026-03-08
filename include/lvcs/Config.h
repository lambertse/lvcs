#pragma once

#include <memory>

#include "lvcs/Types.h"
namespace lvcs {
class Config {
 public:
  Config();
  ~Config() = default;

  LVCS_RC setUserName(const std::string& name);
  LVCS_RC setUserEmail(const std::string& email);

  LVCS_RC exec() const;

 private:
  std::shared_ptr<class User> user_;
};

}  // namespace lvcs
