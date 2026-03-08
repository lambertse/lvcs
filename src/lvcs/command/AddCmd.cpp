#include "lvcs/Command.h"
#include "lvcs/Logger.h"

namespace lvcs {

AddCommand::~AddCommand() = default;

AddCommand::AddCommand() = default;

LVCS_RC AddCommand::execute() {
  LOG_INFO("Executing 'lvcs add' command");
  return 0;
}

LVCS_RC AddCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs
