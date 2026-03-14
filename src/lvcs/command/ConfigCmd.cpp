#include "lvcs/command/ConfigCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"
#include "lvcs/step/UserConfigStep.h"

namespace lvcs {

ConfigCommand::~ConfigCommand() = default;

ConfigCommand::ConfigCommand() : LVCSCommand(CommandType::CONFIG) {}

LVCS_RC ConfigCommand::parse(int argc, const char* argv[]) {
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
      ("global", "Set as global config", cxxopts::value<bool>()->default_value("false"))
      ("local", "Set as local config", cxxopts::value<bool>()->default_value("true"))
      ("user.name", "User name", cxxopts::value<std::string>())
      ("user.email", "User email", cxxopts::value<std::string>());
  // clang-format on
  auto result = options.parse(argc, argv);

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<UserConfigStep> userCfgStep = nullptr;
  do {
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }

    std::shared_ptr<User> user = nullptr;
    {
      if (result.count("user.name")) {
        if (!user) {
          user = std::make_shared<User>();
        }
        user->setName(result["user.name"].as<std::string>());
      }
      if (result.count("user.email")) {
        if (!user) {
          user = std::make_shared<User>();
        }
        user->setEmail(result["user.email"].as<std::string>());
      }
      if (user) {
        userCfgStep = std::make_shared<UserConfigStep>();
        userCfgStep->setUser(user);
        rc = RC_OK;
      }
    }

  } while (false);

  steps_->setNextIf(showHelpStep)->setNextIf(userCfgStep);
  return rc;
}

}  // namespace lvcs
