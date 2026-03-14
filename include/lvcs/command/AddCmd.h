#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class AddCommand : public LVCSCommand {
 public:
  AddCommand();
  ~AddCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;
};

}  // namespace lvcs

