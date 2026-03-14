#include "lvcs/command/CloneCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class CloneStep : public Step {
 public:
  CloneStep(const std::string& url, const std::string& path,
            const std::string& branch)
      : url_(url), path_(path), branch_(branch) {}
  ~CloneStep() override = default;
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    // TODO: Handle clone logic here
    LOG_VERBOSE("Cloning branch %s on repository from %s to %s",
                branch_.c_str(), url_.c_str(), path_.c_str());
    return rc;
  }

 private:
  std::string url_;
  std::string path_;
  std::string branch_;
};

CloneCommand::~CloneCommand() = default;

CloneCommand::CloneCommand() : LVCSCommand(CommandType::CLONE) {}

LVCS_RC CloneCommand::parse(int argc, const char* argv[]) {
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
      ("u,url", "Repository URL to clone", cxxopts::value<std::string>())
      ("p,path", "Directory to clone into (optional)", cxxopts::value<std::string>()->default_value("."))
      ("b,branch", "Branch to clone (optional)", cxxopts::value<std::string>()->default_value("master"));
  // clang-format on
  options.parse_positional({"url", "path"});
  options.positional_help("<url> [path]");

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<CloneStep> cloneStep = nullptr;
  do {
    auto result = options.parse(argc, argv);
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }

    std::string url = "", path = "", branch = "";
    if (result.count("url")) {
      url = result["url"].as<std::string>();
    } else {
      LOG_ERROR("URL is required for 'lvcs clone' command");
      rc = RC_ERROR_MISSING_ARGUMENT;
      break;
    }

    path = result["path"].as<std::string>();
    branch = result["branch"].as<std::string>();
    cloneStep = std::make_shared<CloneStep>(url, path, branch);
  } while (false);

  steps_->setNextIf(showHelpStep)->setNextIf(cloneStep);
  return RC_OK;
}

}  // namespace lvcs
