#include "lvcs/Command.h"

namespace lvcs {

LogCommand::~LogCommand() = default;

LogCommand::LogCommand() = default;

LVCS_RC LogCommand::execute() { return 0; }

LVCS_RC LogCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

