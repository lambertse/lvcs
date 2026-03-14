#include "lvcs/command/StatusCmd.h"

#include <cxxopts/cxxopts.hpp>

#include "lvcs/ReturnCode.h"
#include "lvcs/Status.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class PrintStatusStep : public Step {
 public:
  PrintStatusStep() = default;
  LVCS_RC execute() override {
    Status status;
    status.print();
    return RC_OK;
  }
};

StatusCommand::~StatusCommand() = default;

StatusCommand::StatusCommand() : LVCSCommand(CommandType::STATUS) {}

LVCS_RC StatusCommand::parse(int argc, const char* argv[]) {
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
      ("h,help", "Print help");
      // TODO: add more options for status command
  // clang-format on
  auto result = options.parse(argc, argv);

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<PrintStatusStep> printStatusStep = nullptr;
  do {
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }
    printStatusStep = std::make_shared<PrintStatusStep>();
  } while (false);
  steps_->setNextIf(showHelpStep)->setNextIf(printStatusStep);
  return rc;
}

}  // namespace lvcs
