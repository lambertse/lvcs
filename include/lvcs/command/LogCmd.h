#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class LogCommand : public LVCSCommand {
 public:
  LogCommand();
  ~LogCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;
};

}  // namespace lvcs
