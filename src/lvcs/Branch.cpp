#include "lvcs/Branch.h"

#include "lvcs/Define.h"
#include "lvcs/FileSystem.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {
static const fs::path sHeadFile = PathDefinition::getInstance().headFile();
static const fs::path sHeadsDir = PathDefinition::getInstance().headsDir();

Branch::Branch() {}

std::string Branch::getCurrentBranch() const {
  if (!fs::exists(sHeadFile)) return "master";
  std::string s;
  FileUtils::readTextFromFile(sHeadFile, s);
  // trim
  while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
  const std::string prefix = "ref: refs/heads/";
  if (s.rfind(prefix, 0) == 0) {
    return s.substr(prefix.size());
  }
  return "HEAD";
}

std::string Branch::getBranchCommit(const std::string& branchName) const {
  fs::path branchFile = sHeadsDir / branchName;
  if (fs::exists(branchFile)) {
    std::string s;
    FileUtils::readTextFromFile(branchFile, s);
    // trim
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    return s;
  }
  return {};
}

LVCS_RC Branch::setBranchCommit(const std::string& branchName,
                                const std::string& commitHash) {
  fs::path branchFile = sHeadFile / branchName;
  return FileUtils::writeTextToFile(branchFile, commitHash + '\n');
}

}  // namespace lvcs
