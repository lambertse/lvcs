#pragma once
#include <memory.h>

#include "lvcs/Types.h"

namespace lvcs {
using StepSharedPtr = std::shared_ptr<class Step>;
class Step : public std::enable_shared_from_this<Step> {
 public:
  Step();
  virtual ~Step();
  virtual LVCS_RC execute();
  StepSharedPtr setNext(std::shared_ptr<Step> nextStep);
  StepSharedPtr setNextIf(std::shared_ptr<Step> nextStep);
  StepSharedPtr getNext() const;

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
