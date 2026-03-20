#include "lvcs/CommandParser.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/Command.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/command/AddCmd.h"
#include "lvcs/command/CloneCmd.h"
#include "lvcs/command/CommitCmd.h"
#include "lvcs/command/CompletionCmd.h"
#include "lvcs/command/ConfigCmd.h"
#include "lvcs/command/InitCmd.h"
#include "lvcs/command/LogCmd.h"
#include "lvcs/command/RemoteCmd.h"
#include "lvcs/command/StatusCmd.h"

namespace lvcs::command_parser {
// --- Internal helper functions ---
namespace {
ICommandPtr parseCommandType(const char* commandType);
}

ICommandPtr parseCommand(const int argc, const char* argv[]) {
  ICommandPtr command = nullptr;

  command = parseCommandType(argv[1]);
  if (!command) {
    return nullptr;
  }
  LVCS_RC rc = command->parse(argc - 1, argv + 1);

  if (RC_FAILURE(rc)) {
    return nullptr;
  }
  return command;
}

namespace {

ICommandPtr parseCommandType(const char* commandType) {
  if (strcmp(commandType, "init") == 0) {
    return std::make_shared<InitCommand>();
  } else if (strcmp(commandType, "clone") == 0) {
    return std::make_shared<CloneCommand>();
  } else if (strcmp(commandType, "log") == 0) {
    return std::make_shared<LogCommand>();
  } else if (strcmp(commandType, "config") == 0) {
    return std::make_shared<ConfigCommand>();
  } else if (strcmp(commandType, "remote") == 0) {
    return std::make_shared<RemoteCommand>();
  } else if (strcmp(commandType, "status") == 0) {
    return std::make_shared<StatusCommand>();
  } else if (strcmp(commandType, "add") == 0) {
    return std::make_shared<AddCommand>();
  } else if (strcmp(commandType, "commit") == 0) {
    return std::make_shared<CommitCommand>();
  } else if (strcmp(commandType, "completion") == 0) {
    Logger::setLevel(LogLevel::NONE);
    return std::make_shared<CompletionCommand>();
  } else if (strcmp(commandType, "_complete") == 0) {
    Logger::setLevel(LogLevel::NONE);
    return std::make_shared<InternalCompleteCommand>();
  }
  return nullptr;
}

}  // namespace
}  // namespace lvcs::command_parser
