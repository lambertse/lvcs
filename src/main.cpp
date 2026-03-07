#include "git/Command.h"
#include "git/CommandParser.h"

int main(int argc, const char* argv[]) {
  git::ICommandPtr command = git::command_parser::parseCommand(argc, argv);
  command->execute();
  return 0;
}
