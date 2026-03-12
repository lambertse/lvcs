#include "lvcs/Step.h"

#include <lvcs/ReturnCode.h>

#include <iostream>

#include "lvcs/Types.h"

namespace lvcs {

Step::Step() = default;

Step::~Step() = default;

StepSharedPtr Step::getNext() const { return nextStep_; }

StepSharedPtr Step::setNext(StepSharedPtr nextStep) {
  nextStep_ = nextStep;
  return nextStep_;
}

StepSharedPtr Step::setNextIf(StepSharedPtr nextStep) {
  if (nextStep) {
    nextStep_ = nextStep;
  }
  return shared_from_this();
}

LVCS_RC Step::execute() {
  if (nextStep_) {
    return nextStep_->execute();
  }
  return RC_OK;
}

ShowHelpStep::ShowHelpStep(const std::string& helpInfo) : helpInfo_(helpInfo) {}

LVCS_RC ShowHelpStep::execute() {
  std::cout << helpInfo_ << std::endl;
  return RC_OK;
}

}  // namespace lvcs
