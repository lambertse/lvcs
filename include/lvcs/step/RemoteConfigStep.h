#pragma once

#include <memory>

#include "lvcs/Step.h"
#include "lvcs/Types.h"
namespace lvcs {

class RemoteConfigStep : public Step {
 public:
  RemoteConfigStep();
  ~RemoteConfigStep() = default;
  LVCS_RC execute() override;
  LVCS_RC setRemote(std::shared_ptr<class Remote> remote);

 private:
  std::shared_ptr<class Config> config_;
};

}  // namespace lvcs

