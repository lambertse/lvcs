#pragma once
#include "lvcs/Types.h"
#include "lvcs/Command.h"

namespace lvcs {

class InitCommand : public LVCSCommand {
 public:
  InitCommand();
  ~InitCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;
};

}  // namespace lvcs
