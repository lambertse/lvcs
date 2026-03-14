#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class StatusCommand : public LVCSCommand {
 public:
  StatusCommand();
  ~StatusCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;
};

}  // namespace lvcs

