#pragma once
#include "lvcs/Command.h"

namespace lvcs {

class RemoteCommand : public LVCSCommand {
 public:
  RemoteCommand();
  ~RemoteCommand() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

  enum class Mode { Local, Global };
};
}  // namespace lvcs

