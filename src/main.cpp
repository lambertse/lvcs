#include "lvcs/Command.h"
#include "lvcs/CommandParser.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"

int main(int argc, const char* argv[]) {
  lvcs::ICommandPtr command = lvcs::command_parser::parseCommand(argc, argv);
  if (command == nullptr) {
    LOG_ERROR("Failed to parse command");
    return 1;
  }
  LVCS_RC rc = 0;
  rc = command->execute();
  if (RC_SUCCESS(rc)) {

    LOG_INFO("Command executed successfully");
  } else {
    LOG_ERROR("Command execution failed with code %d", rc);
  }
}
