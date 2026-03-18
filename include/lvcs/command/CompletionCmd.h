#pragma once
#include "lvcs/Command.h"

namespace lvcs {

// lvcs completion [bash|zsh|fish]
// Prints the shell integration script to stdout.
// Users run: eval "$(lvcs completion bash)"
class CompletionCommand : public LVCSCommand {
 public:
  CompletionCommand();
  ~CompletionCommand() override = default;
  LVCS_RC parse(int argc, const char* argv[]) override;
};

// lvcs _complete -- <words...>
// Internal endpoint called by shell scripts; prints one candidate per line.
// Not intended to be called directly by users.
class InternalCompleteCommand : public LVCSCommand {
 public:
  InternalCompleteCommand();
  ~InternalCompleteCommand() override = default;
  LVCS_RC parse(int argc, const char* argv[]) override;
};

}  // namespace lvcs
