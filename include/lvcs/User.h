#pragma once

#include <string>

#include "lvcs/Types.h"
namespace lvcs {

class User {
 public:
  User(const std::string& name, const std::string& email);
  User() = default;
  ~User() = default;

  LVCS_RC setName(const std::string& name);
  LVCS_RC setEmail(const std::string& email);

  std::string getName() const;
  std::string getEmail() const;

  std::string toString() const;

 private:
  std::string name_;
  std::string email_;
  // TBD
};

}  // namespace lvcs
