#include "lvcs/command/CommitCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Branch.h"
#include "lvcs/Commit.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class CommitStep : public Step {
 public:
  CommitStep(const std::string& title, const std::string& message,
             bool isAmend = false, bool isNoEdit = false);
  ~CommitStep() override = default;
  LVCS_RC execute() override;

 private:
  LVCS_RC collectCommitInfo(bool isNoEdit, std::string& outTitle,
                            std::string& outMessage);

 private:
  std::string title_;
  std::string message_;

  bool isAmend_;
  bool isNoEdit_;
};

CommitCommand::~CommitCommand() = default;

CommitCommand::CommitCommand() : LVCSCommand(CommandType::COMMIT) {}

LVCS_RC CommitCommand::parse(int argc, const char* argv[]) {
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(LVCSCommand::parse(argc, argv))) {
    return rc;
  }

  std::unique_ptr<cxxopts::Options> allocated(
      new cxxopts::Options(argv[0], " - lvcs clone command"));
  auto& options = *allocated;

  // clang-format off
  options.set_width(70)
      .set_tab_expansion()
      .allow_unrecognised_options()
      .show_positional_help()
      .add_options()
      ("h,help", "Print help")
      ("t,title", "Commit title (optional)", cxxopts::value<std::string>()->default_value(""))
      ("m,message", "Commit message (optional)", cxxopts::value<std::string>()->default_value(""))
      ("amend", "Amend the previous commit (optional)", cxxopts::value<bool>()->implicit_value("true"))
      ("no-edit", "Use the previous commit message when amending (optional)", cxxopts::value<bool>()->implicit_value("true"));
  // clang-format on

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<CommitStep> commitStep = nullptr;
  do {
    auto result = options.parse(argc, argv);
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }
    bool isAmend = result["amend"].as<bool>();
    bool isNoEdit = result["no-edit"].as<bool>();

    if (!result.count("message") && !isAmend) {
      LOG_ERROR("Commit message is required");
      rc = RC_ERROR_MISSING_ARGUMENT;
      break;
    }

    std::string title, message;
    if (result.count("title")) {
      title = result["title"].as<std::string>();
    }
    if (result.count("message")) {
      message = result["message"].as<std::string>();
    }
    commitStep =
        std::make_shared<CommitStep>(title, message, isAmend, isNoEdit);

  } while (false);

  steps_->setNextIf(showHelpStep)->setNextIf(commitStep);
  return RC_OK;
}

// Commit Step ================
CommitStep::CommitStep(const std::string& title, const std::string& message,
                       bool isAmend, bool isNoEdit)
    : title_(title),
      message_(message),
      isAmend_(isAmend),
      isNoEdit_(isNoEdit) {}

LVCS_RC CommitStep::execute() {
  Commit::CommitType type = Commit::CommitType::NORMAL;
  std::unique_ptr<Commit> commit = nullptr;
  if (!isAmend_) {
    commit = std::make_unique<Commit>(Commit::createCommit(title_, message_));
    type = Commit::CommitType::NORMAL;
  } else {
    std::string title, message;
    if (LVCS_RC rc = collectCommitInfo(isNoEdit_, title, message);
        RC_FAILURE(rc)) {
      return rc;
    }
    commit = std::make_unique<Commit>(Commit::createCommit(title, message));
    type = Commit::CommitType::AMEND;
  }
  return commit->commit(type);
}

LVCS_RC CommitStep::collectCommitInfo(bool isNoEdit, std::string& outTitle,
                                      std::string& outMessage) {
  LVCS_RC rc = RC_OK;
  if (!isNoEdit) {
    // Create a temporary file with the commit message template
    // TODO: implement this function
  } else {
    auto branch = Branch::getCurrentBranch();
    std::string lastCommitHash = Branch::getBranchCommit(branch);
    if (lastCommitHash.empty()) {
      LOG_ERROR("No commits found in the current branch, cannot amend");
      return RC_ERROR_PARENT_COMMIT_NOT_FOUND;
    }

    LVCSObject commitObj;
    if (RC_FAILURE(rc = LVCSObject::loadObject(lastCommitHash, commitObj))) {
      LOG_ERROR("Failed to load last commit object %s: %d",
                lastCommitHash.c_str(), rc);
      return rc;
    }
    Commit lastCommit = Commit::fromContent(commitObj.content());
    outTitle = lastCommit.getTitle();
    outMessage = lastCommit.getMessage();
  }
  return rc;
}

}  // namespace lvcs
