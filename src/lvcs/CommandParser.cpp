#include "lvcs/CommandParser.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/Command.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/command/CloneCmd.h"
#include "lvcs/command/ConfigCmd.h"
#include "lvcs/command/InitCmd.h"
#include "lvcs/command/RemoteCmd.h"
#include "lvcs/command/LogCmd.h"

namespace lvcs::command_parser {
// --- Internal helper functions ---
namespace {
ICommandPtr parseCommandType(const std::string& commandType);
}

ICommandPtr parseCommand(const int argc, const char* argv[]) {
  ICommandPtr command = nullptr;

  command = parseCommandType(std::string(argv[1]));
  if (!command) {
    return nullptr;
  }
  argv += 1;
  LVCS_RC rc = command->parse(argc - 1, argv);

  if (RC_FAILURE(rc)) {
    return nullptr;
  }
  return command;
}

namespace {

ICommandPtr parseCommandType(const std::string& commandType) {
  if (commandType == "init") {
    return std::make_shared<InitCommand>();
  } else if (commandType == "clone") {
    return std::make_shared<CloneCommand>();
  } else if (commandType == "status") {
    return std::make_shared<StatusCommand>();
  } else if (commandType == "add") {
    return std::make_shared<AddCommand>();
  } else if (commandType == "reset") {
    return std::make_shared<ResetCommand>();
  } else if (commandType == "commit") {
    return std::make_shared<CommitCommand>();
  } else if (commandType == "log") {
    return std::make_shared<LogCommand>();
  } else if (commandType == "diff") {
    return std::make_shared<DiffCommand>();
  } else if (commandType == "branch") {
    return std::make_shared<BranchCommand>();
  } else if (commandType == "switch" || commandType == "checkout") {
    return std::make_shared<CheckoutCommand>();
  } else if (commandType == "merge") {
    return std::make_shared<MergeCommand>();
  } else if (commandType == "cherry-pick") {
    return std::make_shared<CherryPickCommand>();
  } else if (commandType == "fetch") {
    return std::make_shared<FetchCommand>();
  } else if (commandType == "pull") {
    return std::make_shared<PullCommand>();
  } else if (commandType == "push") {
    return std::make_shared<PushCommand>();
  } else if (commandType == "stash") {
    return std::make_shared<StashCommand>();
  } else if (commandType == "clean") {
    return std::make_shared<CleanCommand>();
  } else if (commandType == "config") {
    return std::make_shared<ConfigCommand>();
  } else if (commandType == "remote") {
    return std::make_shared<RemoteCommand>();
  }
  return nullptr;
}

}  // namespace
}  // namespace lvcs::command_parser
