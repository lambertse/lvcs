#pragma once
#include "lvcs/Command.h"
#include <memory>

namespace lvcs {

class ConfigCommand : public LVCSCommand {
 public:
  ConfigCommand();
  ~ConfigCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

  enum class Mode { Local, Global };

 private:
  Mode mode_;
  std::shared_ptr<class Config> config_;
};
}  // namespace lvcs
