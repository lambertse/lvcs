#pragma once
#include <memory.h>

#include "lvcs/Types.h"

namespace lvcs {
using StepSharedPtr = std::shared_ptr<class Step>;
class Step {
 public:
  Step();
  virtual ~Step();
  virtual LVCS_RC execute();
  StepSharedPtr setNextStep(std::shared_ptr<Step> nextStep);
  StepSharedPtr getNextStep() const;

 private:
  StepSharedPtr nextStep_;
};

class ShowHelpStep : public Step {
 public:
  ShowHelpStep(const std::string& helpInfo);
  ~ShowHelpStep() override = default;
  LVCS_RC execute() override;

 private:
  std::string helpInfo_;
};

}  // namespace lvcs
