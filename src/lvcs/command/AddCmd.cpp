#include "lvcs/command/AddCmd.h"

#include <cxxopts/cxxopts.hpp>
#include <memory>

#include "lvcs/Add.h"
#include "lvcs/Command.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Step.h"
#include "lvcs/Types.h"

namespace lvcs {

class AddStep : public Step {
 public:
  AddStep(std::vector<std::string> relPaths) : paths_(relPaths) {}
  ~AddStep() override = default;
  LVCS_RC execute() override {
    LVCS_RC rc = RC_OK;
    for (const auto& path : paths_) {
      if (RC_FAILURE(rc = Add().addPath(path))) {
        LOG_ERROR("Failed to add path %s: %d", path.c_str(), rc);
        return rc;
      }
    }
    return rc;
  }

 private:
  std::vector<std::string> paths_;
};

AddCommand::AddCommand() : LVCSCommand(CommandType::ADD) {}

AddCommand::~AddCommand() = default;

LVCS_RC AddCommand::parse(int argc, const char* argv[]) {
  LVCS_RC rc = RC_OK;
  if(RC_FAILURE(LVCSCommand::parse(argc, argv))) {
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
      ("p,path", "Path to add (required)", cxxopts::value<std::vector<std::string>>());
  // clang-format on
  options.parse_positional({"path"});
  options.positional_help("<path>");

  std::shared_ptr<ShowHelpStep> showHelpStep = nullptr;
  std::shared_ptr<AddStep> addStep = nullptr;
  do {
    auto result = options.parse(argc, argv);
    if (result.count("help")) {
      showHelpStep = std::make_shared<ShowHelpStep>(options.help());
      rc = RC_OK;
      break;
    }

    if (!result.count("path")) {
      LOG_ERROR("Path is required for add command");
      rc = RC_ERROR_MISSING_ARGUMENT;
      break;
    }
    if (result.count("path") > 0) {
      auto paths = result["path"].as<std::vector<std::string>>();
      addStep = std::make_shared<AddStep>(paths);
    }

  } while (false);

  steps_->setNextIf(showHelpStep)->setNextIf(addStep);
  return RC_OK;
}

}  // namespace lvcs
