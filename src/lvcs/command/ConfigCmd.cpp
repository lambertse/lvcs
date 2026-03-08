#include <cxxopts/cxxopts.hpp>
#include <iostream>

#include "lvcs/Command.h"
#include "lvcs/Config.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"

namespace lvcs {

ConfigCommand::~ConfigCommand() = default;

ConfigCommand::ConfigCommand() = default;

LVCS_RC ConfigCommand::execute() {
  LVCS_RC rc = 0;
  if (RC_SUCCESS(rc = LVCSCommand::execute())) {
    return rc;
  }

  if (!config_) {
    return RC_ERROR_MISSING_ARGUMENT;
  }
  return config_->exec();
}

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
    helpString_ = options.help();
    return RC_OK_SHOW_HELP;
  }

  config_ = std::make_shared<lvcs::Config>();
  LVCS_RC rc = RC_ERROR_MISSING_ARGUMENT;
  {
    std::string username = "", email = "";
    if (result.count("user.name")) {
      username = result["user.name"].as<std::string>();
      LOG_VERBOSE("User name: %s", username.c_str());
    }
    if (result.count("user.email")) {
      email = result["user.email"].as<std::string>();
      LOG_VERBOSE("User email: %s", email.c_str());
    }
    if (!username.empty()) {
      rc = RC_OK;
      config_->setUserName(username);
    }
    if (!email.empty()) {
      rc = RC_OK;
      config_->setUserEmail(email);
    }
  }

  return rc;
}

}  // namespace lvcs
