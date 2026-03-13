#pragma once
#include <string>

#include "lvcs/FileSystem.h"
#include "lvcs/Types.h"

namespace lvcs {

class Branch {
 public:
  Branch();
  ~Branch() = default;

  std::string getCurrentBranch() const;
  std::string getBranchCommit(const std::string& branchName) const;
  LVCS_RC setBranchCommit(const std::string& branchName,
                          const std::string& commitHash);
};

}  // namespace lvcs
