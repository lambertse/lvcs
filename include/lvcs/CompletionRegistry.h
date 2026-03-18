#pragma once
#include <string>
#include <vector>

namespace lvcs {

// Describes a command's completion metadata.
// To add a new command, add one entry to the static list in
// src/lvcs/CompletionRegistry.cpp — that is the only file you need to touch.
struct CommandSpec {
  std::string name;
  std::string description;
  std::vector<std::string> flags;       // e.g. {"--amend", "-m", "--message"}
  std::vector<std::string> subcommands; // e.g. {"list", "--add"} for remote
};

class CompletionRegistry {
 public:
  static const std::vector<CommandSpec>& commands();
  static const CommandSpec* find(const std::string& name);
};

}  // namespace lvcs
