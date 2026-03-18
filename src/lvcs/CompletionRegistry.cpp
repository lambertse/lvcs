#include "lvcs/CompletionRegistry.h"

// ─────────────────────────────────────────────────────────────────────────────
// ADDING A NEW COMMAND
//
// Append one CommandSpec to kCommands:
//   {
//     "name",        // subcommand string typed by user
//     "description", // shown in help / zsh descriptions
//     {"--flag1", "-f", ...},     // all accepted flags
//     {"subcommand1", ...}        // positional words after the command
//                                 // (empty if none)
//   }
//
// ─────────────────────────────────────────────────────────────────────────────

namespace lvcs {

static const std::vector<CommandSpec> kCommands = {
    {
        "init",
        "Initialize a new repository",
        {"-b", "--branch", "-h", "--help"},
        {},
    },
    {
        "add",
        "Stage files for the next commit",
        {"-p", "--path", "-h", "--help"},
        {},
    },
    {
        "commit",
        "Record staged changes as a commit",
        {"-m", "--message", "-t", "--title", "--amend", "--no-edit", "-h",
         "--help"},
        {},
    },
    {
        "status",
        "Show working-tree status",
        {"-h", "--help"},
        {},
    },
    {
        "log",
        "Show commit history",
        {"--size", "-h", "--help"},
        {},
    },
    {
        "config",
        "Get or set configuration values",
        {"--user.name", "--user.email", "--global", "--local", "--list", "-h",
         "--help"},
        {},
    },
    {
        "remote",
        "Manage remote repositories",
        {"-l", "--list", "--add", "--remove", "--name", "--url", "-h",
         "--help"},
        {},
    },
    {
        "clone",
        "Clone a remote repository",
        {"-u", "--url", "-p", "--path", "-b", "--branch", "-h", "--help"},
        {},
    },
};

const std::vector<CommandSpec>& CompletionRegistry::commands() {
  return kCommands;
}

const CommandSpec* CompletionRegistry::find(const std::string& name) {
  for (const auto& spec : kCommands) {
    if (spec.name == name) return &spec;
  }
  return nullptr;
}

}  // namespace lvcs
