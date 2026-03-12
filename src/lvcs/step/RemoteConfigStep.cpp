#include "lvcs/step/RemoteConfigStep.h"

#include <memory>

#include "lvcs/Config.h"
#include "lvcs/Remote.h"
#include "lvcs/Types.h"
#include "lvcs/utils/FileSystem.h"

namespace lvcs {

RemoteConfigStep::RemoteConfigStep() { config_ = std::make_shared<Config>(); }

LVCS_RC RemoteConfigStep::execute() {
  LVCS_RC rc = 0;
  return config_->save();
  return rc;
}

LVCS_RC RemoteConfigStep::setRemote(std::shared_ptr<Remote> remote) {
  return config_->setRemote(remote);
}

}  // namespace lvcs
