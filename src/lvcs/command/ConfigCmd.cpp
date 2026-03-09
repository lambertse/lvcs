#include "lvcs/command/ConfigCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Config.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"

namespace lvcs {

class UserConfigStep : public Step {
 public:
  UserConfigStep(std::shared_ptr<Config> config, std::shared_ptr<User> user)
      : config_(config), user_(user) {}
  ~UserConfigStep() override = default;
  LVCS_RC execute() override {
    if (!config_ || !user_) {
      return RC_ERROR_MISSING_ARGUMENT;
    }
    config_->setUser(user_);
    return config_->save();
  }
  void setUser(const std::shared_ptr<User>& user) { user_ = user; }

 private:
  std::shared_ptr<Config> config_;
  std::shared_ptr<User> user_;
};

ConfigCommand::~ConfigCommand() = default;

ConfigCommand::ConfigCommand() = default;

LVCS_RC ConfigCommand::parse(int argc, const char* argv[]) {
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
  if (result.count("help")) {
    steps_ = std::make_shared<ShowHelpStep>(options.help());
    return RC_OK_SHOW_HELP;
  }

  config_ = std::make_shared<lvcs::Config>();
  StepSharedPtr lastStep = std::make_shared<Step>();
  steps_ = lastStep;
  LVCS_RC rc = RC_ERROR_MISSING_ARGUMENT;
  {
    std::shared_ptr<User> user = nullptr;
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
      auto userConfigStep = std::make_shared<UserConfigStep>(config_, user);
      lastStep = lastStep->setNextStep(userConfigStep);
      rc = RC_OK;
    }
  }

  return rc;
}

}  // namespace lvcs
