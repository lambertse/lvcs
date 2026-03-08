#include <cxxopts/cxxopts.hpp>

#include "lvcs/Command.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"

namespace lvcs {

CloneCommand::~CloneCommand() = default;

CloneCommand::CloneCommand() = default;

LVCS_RC CloneCommand::execute() {
  LVCS_RC rc = 0;
  if (RC_SUCCESS(rc = LVCSCommand::execute())) {
    return rc;
  }

  if (url_.empty()) {
    return RC_ERROR_MISSING_ARGUMENT;
  }
  LOG_INFO("Cloning %s into %s", url_.c_str(), path_.c_str());
  return rc;
}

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
    helpString_ = options.help();
    return RC_OK;
  }

  if (result.count("url")) {
    url_ = result["url"].as<std::string>();
    LOG_VERBOSE("URL: %s", url_.c_str());
  } else {
    LOG_ERROR("URL is required for 'lvcs clone' command");
    return RC_ERROR_MISSING_ARGUMENT;
  }

  path_ = result["path"].as<std::string>();
  LOG_VERBOSE("Path: %s", path_.c_str());

  return RC_OK;
}

}  // namespace lvcs
