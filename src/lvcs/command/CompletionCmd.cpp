#include "lvcs/command/CompletionCmd.h"

#include <iostream>
#include <string>
#include <vector>

#include "lvcs/CompletionRegistry.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"

namespace lvcs {

// ─── Steps ───────────────────────────────────────────────────────────────────

class PrintCompletionScriptStep : public Step {
 public:
  explicit PrintCompletionScriptStep(const std::string& shell)
      : shell_(shell) {}
  ~PrintCompletionScriptStep() override = default;
  LVCS_RC execute() override;

 private:
  std::string shell_;
};

class PrintCompletionsStep : public Step {
 public:
  explicit PrintCompletionsStep(std::vector<std::string> words)
      : words_(std::move(words)) {}
  ~PrintCompletionsStep() override = default;
  LVCS_RC execute() override;

 private:
  std::vector<std::string> words_;
};

// ─── CompletionCommand ────────────────────────────────────────────────

CompletionCommand::CompletionCommand() : LVCSCommand(CommandType::COMPLETION) {}

LVCS_RC CompletionCommand::parse(int argc, const char* argv[]) {
  // argv[0] = "completion", argv[1] = shell type (optional, default "bash")
  std::string shell = "bash";
  if (argc >= 2) {
    shell = argv[1];
  }

  if (shell != "bash" && shell != "zsh" && shell != "fish") {
    std::cerr << "Unknown shell: " << shell << "\n"
              << "Supported: bash, zsh, fish\n";
    return RC_ERROR_MISSING_ARGUMENT;
  }

  steps_->setNextIf(std::make_shared<PrintCompletionScriptStep>(shell));
  return RC_OK;
}

// ─── InternalCompleteCommand ────────────────────────────────────────────────

InternalCompleteCommand::InternalCompleteCommand()
    : LVCSCommand(CommandType::INTERNAL_COMPLETE) {}

LVCS_RC InternalCompleteCommand::parse(int argc, const char* argv[]) {
  // argv layout: "lvcs", "_complete", "--", <word0> <word1> ...
  std::vector<std::string> words;
  for (int i = 2; i < argc; ++i) {
    words.push_back(argv[i]);
  }

  steps_->setNextIf(std::make_shared<PrintCompletionsStep>(std::move(words)));
  return RC_OK;
}

LVCS_RC PrintCompletionScriptStep::execute() {
  // clang-format off
  if (shell_ == "bash") {
    std::cout <<

R"SCRIPT( 
  _lvcs_completion() {
      local cur="${COMP_WORDS[COMP_CWORD]}"
      local IFS=$'\n'
      COMPREPLY=( $(compgen -W "$(lvcs _complete -- ${COMP_WORDS[@]} 2>/dev/null)" -- "$cur") )
  }
  complete -F _lvcs_completion lvcs
)SCRIPT";

  } else if (shell_ == "zsh") {
    std::cout << 

R"SCRIPT(
  _lvcs() {
      local -a completions
      completions=("${(@f)$(lvcs _complete -- ${words[@]} 2>/dev/null)}")
      compadd -a completions
  }
  compdef _lvcs lvcs
)SCRIPT";

  } else if (shell_ == "fish") {
    std::cout << 

R"SCRIPT(
  function __lvcs_complete
      set -l tokens (commandline -opc)
      lvcs _complete -- $tokens 2>/dev/null
  end
  complete -c lvcs -f -a '(__lvcs_complete)'
)SCRIPT";

  }
  return RC_OK;
  // clang-format on
}

LVCS_RC PrintCompletionsStep::execute() {
  // words_[0] = "lvcs"
  // words_[1] = subcommand (may be partial or absent)
  // words_[2+] = flags / subcommand args

  if (words_.size() <= 1) {
    for (const auto& spec : CompletionRegistry::commands()) {
      std::cout << spec.name << "\n";
    }
    return RC_OK;
  }

  const CommandSpec* spec = CompletionRegistry::find(words_[1]);
  if (!spec) {
    for (const auto& cmd : CompletionRegistry::commands()) {
      std::cout << cmd.name << "\n";
    }
    return RC_OK;
  }

  for (const auto& f : spec->flags) {
    std::cout << f << "\n";
  }
  for (const auto& s : spec->subcommands) {
    std::cout << s << "\n";
  }
  return RC_OK;
}

}  // namespace lvcs
