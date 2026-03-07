#pragma once
#include "git/Command.h"

namespace git::command_parser {

ICommandPtr parseCommand(const int argc, const char* argv[]);

}  // namespace git::command_parser
