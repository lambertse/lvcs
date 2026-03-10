#include "lvcs/command/LogCmd.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class PrintLogStep : public Step {
 public:
  enum class LogFormat { DECORATE, GRAPH, ONELINE };

  PrintLogStep(int logSize, LogFormat logFormat = LogFormat::DECORATE)
      : logFormat_(logFormat), logSize_(logSize) {};
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    return rc;
  }

 private:
  LogFormat logFormat_;
  int logSize_;
};

LogCommand::~LogCommand() = default;

LogCommand::LogCommand() = default;

LVCS_RC LogCommand::parse(int argc, const char* argv[]) {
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
      ("size", "Number of commits to show", cxxopts::value<int>()->default_value("10"))
      ("oneline", "Show one line per commit", cxxopts::value<bool>()->default_value("false"))
      ("graph", "Show graph of commits", cxxopts::value<bool>()->default_value("false"))
      ("decorate", "Show ref names of commits", cxxopts::value<bool>()->default_value("false"));
  // clang-format on
  auto result = options.parse(argc, argv);
  if (result.count("help")) {
    steps_ = std::make_shared<ShowHelpStep>(options.help());
    return RC_OK_SHOW_HELP;
  }

  StepSharedPtr lastStep = std::make_shared<Step>();
  steps_ = lastStep;

  LVCS_RC rc = RC_ERROR_MISSING_ARGUMENT;
}

}  // namespace lvcs
