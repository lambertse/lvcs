#include "lvcs/command/LogCmd.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/Log.h"

namespace lvcs {

class PrintLogStep : public Step {
 public:
  PrintLogStep(int logSize) : logSize_(logSize) {};
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    Log::printLog(logSize_);
    return rc;
  }

 private:
  int logSize_;
};

LogCommand::~LogCommand() = default;

LogCommand::LogCommand() : LVCSCommand(CommandType::LOG) {}

LVCS_RC LogCommand::parse(int argc, const char* argv[]) {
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
      ("size", "Number of commits to show", cxxopts::value<int>()->default_value("10"));
  // clang-format on
  auto result = options.parse(argc, argv);

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<PrintLogStep> printLogStep = nullptr;
  do {
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }

    int logSize = result["size"].as<int>();
    printLogStep = std::make_shared<PrintLogStep>(logSize);
  } while (false);
  steps_->setNextIf(showHelpStep)->setNextIf(printLogStep);
  return rc;
}

}  // namespace lvcs
