#include "lvcs/command/RemoteCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"
#include "lvcs/command/ConfigStep.h"

namespace lvcs {

RemoteCommand::~RemoteCommand() = default;

RemoteCommand::RemoteCommand() = default;

LVCS_RC RemoteCommand::parse(int argc, const char* argv[]) {
  std::unique_ptr<cxxopts::Options> allocated(
      new cxxopts::Options(argv[0], " - lvcs clone command"));
  auto& options = *allocated;

  // clang-format off
  options.set_width(70)
      .set_tab_expansion()
      .allow_unrecognised_options()
      .show_positional_help()
      .add_options()
      ("h,help", "Print help");
  // clang-format on
  auto result = options.parse(argc, argv);
  if (result.count("help")) {
    steps_ = std::make_shared<ShowHelpStep>(options.help());
    return RC_OK_SHOW_HELP;
  }

  auto lastStep = std::make_shared<ConfigStep>();
  steps_ = lastStep;

  LVCS_RC rc = RC_ERROR_MISSING_ARGUMENT;
  std::shared_ptr<Remote> remote = nullptr;
  {
  }

  return rc;
}

}  // namespace lvcs
