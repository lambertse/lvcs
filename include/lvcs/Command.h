#pragma once
#include <memory>

#include "lvcs/Step.h"
#include "lvcs/Types.h"
namespace lvcs {

using ICommandPtr = std::shared_ptr<class ICommand>;
class ICommand {
 public:
  virtual ~ICommand() = default;
  virtual LVCS_RC execute() = 0;
  virtual LVCS_RC parse(int argc, const char* argv[]) = 0;
};

class LVCSCommand : public ICommand {
 public:
  LVCSCommand();
  ~LVCSCommand() override = default;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* argv[]) override;

 protected:
  StepSharedPtr steps_;
};
}  // namespace lvcs
