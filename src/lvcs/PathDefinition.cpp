#include "lvcs/PathDefinition.h"

#include <sstream>
#include <unordered_set>

#include "lvcs/Define.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {

PathDefinition& PathDefinition::getInstance() {
  static PathDefinition instance(LVCS_PATH, LVCS_OBJECTS_PATH, LVCS_REFS_PATH,
                                 LVCS_HEADS_PATH, LVCS_HEAD_PATH,
                                 LVCS_INDEX_PATH, LVCS_COMMIT_EDITMSG_PATH,
                                 LVCS_IGNORE_PATH);
  return instance;
}

PathDefinition::PathDefinition(fs::path lvcsDir, fs::path objectsDir,
                               fs::path refsDir, fs::path headsDir,
                               fs::path headFile, fs::path indexFile,
                               fs::path commitEditMsgFile, fs::path ignoreFile) {
  cwd_ = fs::current_path();
  lvcsDir_ = cwd_ / lvcsDir;
  objectsDir_ = cwd_ / objectsDir;
  refsDir_ = cwd_ / refsDir;
  headsDir_ = cwd_ / headsDir;
  headFile_ = cwd_ / headFile;
  indexFile_ = cwd_ / indexFile;
  commitEditMsgFile_ = cwd_ / commitEditMsgFile;
  ignoreFile_ = cwd_ / ignoreFile;
}

PathDefinition::~PathDefinition() = default;

fs::path PathDefinition::workingDir() const { return cwd_; }
fs::path PathDefinition::LVCSDir() const { return lvcsDir_; }
fs::path PathDefinition::objectsDir() const { return objectsDir_; }
fs::path PathDefinition::refsDir() const { return refsDir_; }
fs::path PathDefinition::headsDir() const { return headsDir_; }
fs::path PathDefinition::headFile() const { return headFile_; }
fs::path PathDefinition::indexFile() const { return indexFile_; }
fs::path PathDefinition::commitEditMsgFile() const { return commitEditMsgFile_; }

std::unordered_set<fs::path> PathDefinition::ignoredPaths() const {
  std::unordered_set<fs::path> ignoredPaths;
  std::string content;
  if (LVCS_RC rc; RC_FAILURE(
          rc = FileUtils::readTextFromFile(cwd_ / ignoreFile_, content))) {
    return ignoredPaths;
  }
  std::istringstream iss(content);
  std::string line;
  while (std::getline(iss, line)) {
    if (!line.empty()) {
      ignoredPaths.emplace(line);
    }
  }
  return ignoredPaths;
}

}  // namespace lvcs
