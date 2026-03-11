#include "lvcs/command/InitCmd.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/Define.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/command/InitStep.h"
#include "lvcs/utils/FileSystem.h"

namespace lvcs {

InitCommand::~InitCommand() = default;

InitCommand::InitCommand() = default;

LVCS_RC InitCommand::parse(int argc, const char* argv[]) {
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
  if (result.count("help")) {
    steps_ = std::make_shared<ShowHelpStep>(options.help());
    return RC_OK_SHOW_HELP;
  }

  StepSharedPtr lastStep = std::make_shared<Step>();
  steps_ = lastStep;
  LVCS_RC rc = RC_OK;
  std::string branchName = result["branch"].as<std::string>();
  lastStep->setNextStep(std::make_shared<InitStep>(branchName));

  return rc;
}

}  // namespace lvcs
