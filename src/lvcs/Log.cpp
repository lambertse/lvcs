#include "lvcs/Log.h"

#include <string>

#include "lvcs/Branch.h"
#include "lvcs/Commit.h"
#include "lvcs/Date.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/User.h"

namespace lvcs {

void Log::printLog(int count) {
  std::string currentBranch = Branch::getCurrentBranch();
  std::string commitHash = Branch::getBranchCommit(currentBranch);
  if (commitHash.empty()) {
    printf("No commits yet on branch %s\n", currentBranch.c_str());
    return;
  }

  while (!commitHash.empty() && count > 0) {
    LVCSObject commitObj;
    if (LVCS_RC rc;
        RC_FAILURE(rc = LVCSObject::loadObject(commitHash, commitObj))) {
      LOG_ERROR("Failed to load commit object %s: %d", commitHash.c_str(), rc);
      return;
    }
    Commit commit = Commit::fromContent(commitObj.content());
    Date date = Date::fromTimeT(commit.getTimeStamp());

    LOG_INFO("commit %s", commitHash.c_str());
    LOG_INFO("Author: %s <%s>", commit.getAuthor()->getName().c_str(),
             commit.getAuthor()->getEmail().c_str());
    LOG_INFO("Date:   %s\n", date.toString().c_str());
    if (!commit.getTitle().empty()) {
      LOG_INFO("    %s\n", commit.getTitle().c_str());
    }
    LOG_INFO("    %s\n", commit.getMessage().c_str());
    LOG_INFO("--------------------------------------------------\n");

    commitHash =
        commit.getParentHashes().empty() ? "" : commit.getParentHashes()[0];

    count--;
  }
}

}  // namespace lvcs
