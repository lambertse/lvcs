#include "lvcs/Command.h"

namespace lvcs {

FetchCommand::~FetchCommand() = default;

FetchCommand::FetchCommand() = default;

LVCS_RC FetchCommand::execute() { return 0; }

LVCS_RC FetchCommand::parse(int argc, const char* argv[]) { return 0; }

}  // namespace lvcs

