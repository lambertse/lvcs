#include "lvcs/command/InitStep.h"

#include <filesystem>
#include <fstream>

#include "lvcs/Define.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileSystem.h"

namespace lvcs {
InitStep::InitStep(const std::string& branchName) : branchName_(branchName) {}

LVCS_RC InitStep::execute() {
  LVCS_RC rc = RC_OK;
  if (fs::exists(LVCS_PATH)) {
    fs::remove_all(LVCS_PATH);
    LOG_WARN("re-init: ignored --initial-branch=%s", branchName_.c_str());
  }

  if (RC_FAILURE(rc = createDirectories())) {
    return rc;
  }
  if (RC_FAILURE(rc = createConfigFile())) {
    return rc;
  }

  LOG_INFO("Initialized empty repository in %s",
           fs::current_path().string().c_str());
  return rc;
}

LVCS_RC InitStep::createDirectories() {
  try {
    fs::create_directory(LVCS_PATH);
    fs::create_directory(LVCS_HOOKS_PATH);
    fs::create_directory(LVCS_INFO_PATH);
    fs::create_directories(fs::path(LVCS_REFS_PATH) / "heads");
    fs::create_directories(fs::path(LVCS_REFS_PATH) / "tags");
    fs::create_directories(fs::path(LVCS_OBJECTS_PATH) / "info");
    fs::create_directories(fs::path(LVCS_OBJECTS_PATH) / "pack");
  } catch (const std::exception& e) {
    LOG_ERROR("Failed to create directories: %s", e.what());
    return RC_ERROR_INIT_FAILED;
  }
  return RC_OK;
}

LVCS_RC InitStep::createConfigFile() {
  std::ofstream configFile(LVCS_CONFIG_PATH);
  if (!configFile) {
    LOG_ERROR("Failed to create config file at %s", LVCS_CONFIG_PATH);
    return RC_ERROR_INIT_FAILED;
  }
  configFile << "{}";
  configFile.close();
  return RC_OK;
}

}  // namespace lvcs
