#pragma once
#include "lvcs/Command.h"

namespace lvcs::command_parser {

ICommandPtr parseCommand(const int argc, const char* argv[]);

}  // namespace lvcs::command_parser
