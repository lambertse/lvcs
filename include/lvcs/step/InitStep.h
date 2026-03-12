#pragma once
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {
class InitStep : public Step {
 public:
  InitStep(const std::string& branchName);
  ~InitStep() override = default;
  LVCS_RC execute() override ;
private:
  LVCS_RC createDirectories();
  LVCS_RC createConfigFile();

 private:
  std::string branchName_;
};

}  // namespace lvcs
