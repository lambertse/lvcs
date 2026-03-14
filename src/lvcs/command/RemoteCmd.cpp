#include "lvcs/command/RemoteCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Config.h"
#include "lvcs/Logger.h"
#include "lvcs/Remote.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"
#include "lvcs/step/RemoteConfigStep.h"

namespace lvcs {

class RemoteListStep : public Step {
 public:
  RemoteListStep() {};
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    Config config;
    auto cfgJson = config.getConfigJson();
    if (cfgJson.contains("remote") && !cfgJson["remote"].empty()) {
      auto remotes = cfgJson["remote"];
      for (auto& [name, url] : remotes.items()) {
        LOG_INFO("Remote: %s, URL: %s", name.c_str(),
                 url["url"].get<std::string>().c_str());
      }
    } else {
      LOG_INFO("No remotes configured.");
    }
    return rc;
  }
};

RemoteCommand::~RemoteCommand() = default;

RemoteCommand::RemoteCommand() : LVCSCommand(CommandType::REMOTE) {}

LVCS_RC RemoteCommand::parse(int argc, const char* argv[]) {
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
      ("l,list", "List remote repositories", cxxopts::value<bool>()->default_value("false"))
      ("add", "Add a remote repository", cxxopts::value<bool>()->default_value("false"))
      ("remove", "Remove a remote repository", cxxopts::value<bool>()->default_value("false"))
      ("name", "Remote name", cxxopts::value<std::string>())
      ("url", "Remote URL", cxxopts::value<std::string>());
  // clang-format on
  options.parse_positional({"name", "url"});

  auto result = options.parse(argc, argv);

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<RemoteListStep> remoteListStep = nullptr;
  std::shared_ptr<RemoteConfigStep> remoteCfgStep = nullptr;
  do {
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }

    if (result.count("list")) {
      remoteListStep = std::make_shared<RemoteListStep>();
      rc = RC_OK;
      break;
    }

    if (result.count("add")) {
      std::string name = result["name"].as<std::string>();
      std::string url = result["url"].as<std::string>();
      LOG_VERBOSE("Adding remote %s with URL %s", name.c_str(), url.c_str());
      remoteCfgStep = std::make_shared<RemoteConfigStep>();
      remoteCfgStep->setRemote(std::make_shared<Remote>(name, url));
    } else if (result.count("remove")) {
      std::string name = result["name"].as<std::string>();
      LOG_VERBOSE("Removing remote %s",
                  result["name"].as<std::string>().c_str());
      remoteCfgStep = std::make_shared<RemoteConfigStep>();
      remoteCfgStep->setRemote(std::make_shared<Remote>(name, ""));
    } else {
      LOG_ERROR("Either --add or --remove must be specified");
      rc = RC_ERROR_MISSING_ARGUMENT;
    }
  } while (false);

  steps_->setNextIf(showHelpStep)
      ->setNextIf(remoteListStep)
      ->setNextIf(remoteCfgStep);
  return rc;
}

}  // namespace lvcs
