#include <cxxopts/cxxopts.hpp>

#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/command/CloneCommand.h"

namespace lvcs {

class CloneStep : public Step {
 public:
  CloneStep(const std::string& url, const std::string& path)
      : url_(url), path_(path) {}
  ~CloneStep() override = default;
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    //TODO: Handle clone logic here
    LOG_VERBOSE("Cloning repository from %s to %s", url_.c_str(),
                path_.c_str());
    return rc;
  }

 private:
  std::string url_;
  std::string path_;
};

CloneCommand::~CloneCommand() = default;

CloneCommand::CloneCommand() = default;

LVCS_RC CloneCommand::parse(int argc, const char* argv[]) {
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
      ("url", "Repository URL to clone", cxxopts::value<std::string>())
      ("path", "Directory to clone into (optional)", cxxopts::value<std::string>()->default_value("."));

  // clang-format on
  options.parse_positional({"url", "path"});
  options.positional_help("<url> [path]");

  auto result = options.parse(argc, argv);
  if (result.count("help")) {
    steps_ = std::make_shared<ShowHelpStep>(options.help());
    return RC_OK;
  }
  StepSharedPtr lastStep = std::make_shared<Step>();
  steps_ = lastStep;
  std::string url = "", path = "";

  if (result.count("url")) {
    url = result["url"].as<std::string>();
    LOG_VERBOSE("URL: %s", url.c_str());
  } else {
    LOG_ERROR("URL is required for 'lvcs clone' command");
    return RC_ERROR_MISSING_ARGUMENT;
  }

  path = result["path"].as<std::string>();
  LOG_VERBOSE("Path: %s", path.c_str());
  lastStep = lastStep->setNextStep(std::make_shared<CloneStep>(url, path));

  return RC_OK;
}

}  // namespace lvcs
