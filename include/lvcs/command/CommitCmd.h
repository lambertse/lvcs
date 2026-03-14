#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class CommitCommand : public LVCSCommand {
 public:
  CommitCommand();
  ~CommitCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;
};

}  // namespace lvcs

