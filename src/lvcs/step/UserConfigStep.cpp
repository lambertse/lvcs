#include "lvcs/step/UserConfigStep.h"
#include "lvcs/Types.h"
#include "lvcs/utils/FileSystem.h"
#include "lvcs/User.h"
#include <memory>
#include "lvcs/Config.h"

namespace lvcs {

UserConfigStep::UserConfigStep() {
  config_ = std::make_shared<Config>();
}

LVCS_RC UserConfigStep::execute() {
  LVCS_RC rc = 0;
  return config_->save();
  return rc;
}

LVCS_RC UserConfigStep::setUser(std::shared_ptr<User> user) {
  return config_->setUser(user);
}

}  // namespace lvcs
