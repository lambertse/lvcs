#include "lvcs/Command.h"

namespace lvcs {

CherryPickCommand::~CherryPickCommand() = default;

CherryPickCommand::CherryPickCommand() = default;

LVCS_RC CherryPickCommand::execute() { return 0; }

LVCS_RC CherryPickCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

