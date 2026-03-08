#include "lvcs/User.h"
#include "lvcs/ReturnCode.h"

namespace lvcs {

User::User(const std::string& name, const std::string& email)
    : name_(name), email_(email) {}

LVCS_RC User::setName(const std::string& name) {
  name_ = name;
  return RC_OK;
}

LVCS_RC User::setEmail(const std::string& email) {
  email_ = email;
  return RC_OK;
}

}
