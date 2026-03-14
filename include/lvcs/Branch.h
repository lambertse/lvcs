#pragma once
#include <string>

#include "lvcs/FileSystem.h"
#include "lvcs/Types.h"

namespace lvcs {

class Branch {
 public:
  Branch() = default;
  ~Branch() = default;

  static std::string getCurrentBranch();
  static std::string getBranchCommit(const std::string& branchName);
  static LVCS_RC setBranchCommit(const std::string& branchName,
                                 const std::string& commitHash);
};

}  // namespace lvcs
