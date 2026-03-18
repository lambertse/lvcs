#pragma once
#include <memory>

#include "lvcs/Step.h"
#include "lvcs/Types.h"
namespace lvcs {

enum class CommandType {
  UNDEFINED,
  INIT,
  CLONE,
  ADD,
  COMMIT,
  LOG,
  STATUS,
  CONFIG,
  REMOTE,

  // Bash/Zsh/Fish completion commands (not intended to be called directly by users)
  COMPLETION,
  INTERNAL_COMPLETE
  //
};

using ICommandPtr = std::shared_ptr<class ICommand>;
class ICommand {
 public:
  virtual ~ICommand() = default;
  virtual LVCS_RC execute() = 0;
  virtual LVCS_RC parse(int argc, const char* argv[]) = 0;
};

class LVCSCommand : public ICommand {
 public:
  LVCSCommand(CommandType type = CommandType::UNDEFINED);
  ~LVCSCommand() override = default;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* argv[]) override;

 protected:
  CommandType commandType_;
  StepSharedPtr steps_;
};
}  // namespace lvcs
