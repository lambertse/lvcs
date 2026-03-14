#include "lvcs/command/CommitCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Commit.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class CommitStep : public Step {
 public:
  CommitStep(const std::string& title, const std::string& message)
      : title_(title), message_(message) {}
  ~CommitStep() override = default;
  LVCS_RC execute() override {
    Commit commit = Commit::createCommit(title_, message_);
    return commit.commit();
  }

 private:
  std::string title_;
  std::string message_;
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
      ("m,message", "Commit message (required)", cxxopts::value<std::string>());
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

    if (!result.count("message")) {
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
    commitStep = std::make_shared<CommitStep>(title, message);

  } while (false);

  steps_->setNextIf(showHelpStep)->setNextIf(commitStep);
  return RC_OK;
}

}  // namespace lvcs
