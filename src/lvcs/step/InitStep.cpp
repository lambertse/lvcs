#include "lvcs/step/InitStep.h"

#include <filesystem>
#include <fstream>

#include "lvcs/Define.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/FileSystem.h"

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
  if (RC_FAILURE(rc = createFile())) {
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

LVCS_RC InitStep::createFile() {
  std::ofstream configFile(LVCS_CONFIG_PATH);
  if (!configFile) {
    LOG_ERROR("Failed to create config file at %s", LVCS_CONFIG_PATH);
    return RC_ERROR_INIT_FAILED;
  }
  configFile << "{}";
  configFile.close();

  std::ofstream headFile(LVCS_HEAD_PATH);
  if (!headFile) {
    LOG_ERROR("Failed to create HEAD file at %s", LVCS_HEAD_PATH);
    return RC_ERROR_INIT_FAILED;
  }
  headFile << "ref: refs/heads/" << branchName_;
  headFile.close();

  std::ofstream indexFile(LVCS_INDEX_PATH);
  if (!indexFile) {
    LOG_ERROR("Failed to create index file at %s", LVCS_INDEX_PATH);
    return RC_ERROR_INIT_FAILED;
  }
  indexFile << "{}";
  indexFile.close();

  return RC_OK;
}

}  // namespace lvcs
