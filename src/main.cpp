#include "lvcs/Command.h"
#include "lvcs/CommandParser.h"

int main(int argc, const char* argv[]) {
  lvcs::ICommandPtr command = lvcs::command_parser::parseCommand(argc, argv);
  command->execute();
  return 0;
}
