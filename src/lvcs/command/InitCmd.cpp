#include "lvcs/command/InitCmd.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/FileSystem.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/step/InitStep.h"

namespace lvcs {

InitCommand::~InitCommand() = default;

InitCommand::InitCommand() : LVCSCommand(CommandType::INIT) {}

LVCS_RC InitCommand::parse(int argc, const char* argv[]) {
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
      ("b,branch", "Initial branch name (default: master)", cxxopts::value<std::string>()->default_value("master"));
  // clang-format on
  auto result = options.parse(argc, argv);

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<InitStep> initStep = nullptr;
  do {
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK_SHOW_HELP;
      break;
    }

    std::string branchName = result["branch"].as<std::string>();
    initStep = std::make_shared<InitStep>(branchName);
    // TODO:
  } while (false);
  steps_->setNextIf(showHelpStep)->setNextIf(initStep);
  return rc;
}

}  // namespace lvcs
