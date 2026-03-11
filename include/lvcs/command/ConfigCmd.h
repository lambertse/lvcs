#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class ConfigCommand : public LVCSCommand {
 public:
  ConfigCommand();
  ~ConfigCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

  enum class Mode { Local, Global };
};
}  // namespace lvcs
