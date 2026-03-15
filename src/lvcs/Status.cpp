#include "lvcs/Status.h"

#include <set>

#include "lvcs/Blob.h"
#include "lvcs/Branch.h"
#include "lvcs/Commit.h"
#include "lvcs/Index.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {
namespace {
std::string getStagedStatusStr(StageFileStatus status);
}

Status::Status() { init(); }

Status::~Status() = default;

Indexes Status::buildIndexFromLastCommit() {
  std::string currentBranch = Branch::getCurrentBranch();
  LOG_INFO("Current branch: %s", currentBranch.c_str());
  std::string commitHash = Branch::getBranchCommit(currentBranch);

  Indexes lastCommitIdxFile;
  if (commitHash.empty()) {
    return lastCommitIdxFile;
  }

  LVCSObject commitObj;
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(rc = LVCSObject::loadObject(commitHash, commitObj))) {
    LOG_ERROR("Failed to load commit object %s: %d", commitHash.c_str(), rc);
    return {};
  }
  Commit commit = Commit::fromContent(commitObj.content());
  auto treeHash = commit.getTreeHash();
  if (!treeHash.empty()) {
    if (RC_FAILURE(
            rc = Index::createIndexFromTree(treeHash, lastCommitIdxFile))) {
      LOG_ERROR("Failed to load index from tree %s: %d", treeHash.c_str(), rc);
      return {};
    }
  }
  return lastCommitIdxFile;
}

FileBlobMap Status::buildWorkingFilesBlobHash() {
  FileBlobMap workingFilesBlobHash;
  auto files =
      FileUtils::getAllFiles(PathDefinition::getInstance().workingDir(),
                             PathDefinition::getInstance().ignoredPaths());
  for (auto& p : files) {
    auto relativePath =
        fs::relative(p, PathDefinition::getInstance().workingDir()).string();
    Bytes content;
    FileUtils::readTextFromFile(p, content);
    Blob blob(content);
    workingFilesBlobHash[relativePath] = blob.hash();
  }
  return workingFilesBlobHash;
}

void Status::collectStageFiles(const Indexes& lastCommitIndex,
                               const Indexes& currentIndex) {
  LOG_VERBOSE("Collecting staged files...");
  // Staged file: in index and either not in last commit (added) or blob hash
  // different (modified)
  std::set<std::string> allFiles;
  for (const auto& [filename, _] : lastCommitIndex) {
    allFiles.insert(filename);
  }
  for (const auto& [filename, _] : currentIndex) {
    allFiles.insert(filename);
  }
  for (auto& path : allFiles) {
    auto it_cur = currentIndex.find(path);
    auto it_lastCommited = lastCommitIndex.find(path);
    bool hasIdx = it_cur != currentIndex.end();
    bool hasLastCommit = it_lastCommited != lastCommitIndex.end();

    if (hasIdx && !hasLastCommit) {
      stageFiles_.emplace_back(StageFileStatus::ADDED, path);
    } else if (hasIdx && hasLastCommit) {
      if (it_cur->second != it_lastCommited->second) {
        stageFiles_.emplace_back(StageFileStatus::MODIFIED, path);
      }
    }
  }
}

void Status::collectUnstagedFiles(const Indexes& lastCommitIndex,
                                  const Indexes& currentIndex,
                                  const FileBlobMap& workingBlobHash) {
  LOG_VERBOSE("Collecting unstaged modified files...");
  // Unstaged modified files: in working dir and index but blob hash different
  for (const auto& [wRelPath, wBlobHash] : workingBlobHash) {
    auto it = currentIndex.find(wRelPath);
    if (it != currentIndex.end() && it->second == wBlobHash) {
      continue;  // skip files already staged with same content
    }

    it = lastCommitIndex.find(wRelPath);
    if (it != lastCommitIndex.end() && it->second != wBlobHash) {
      unstagedFiles_.push_back(wRelPath);
    }
  }
}

void Status::collectUntrackedFiles(const Indexes& lastCommitIndex,
                                   const Indexes& currentIndex,
                                   const FileBlobMap& currentBlobHashes) {
  LOG_VERBOSE("Collecting untracked files...");
  // Untracked files: in working dir but not in last commit
  for (const auto& [wRelPath, wBlobHash] : currentBlobHashes) {
    if (currentIndex.find(wRelPath) == currentIndex.end() &&
        lastCommitIndex.find(wRelPath) == lastCommitIndex.end()) {
      untrackedFiles_.push_back(wRelPath);
    }
  }
}

void Status::collectDeletedFiles(const Indexes& lastCommitIndex,
                                 const FileBlobMap& currentBlobHashes) {
  LOG_VERBOSE("Collecting deleted files...");
  // Deleted files: in last commit but not in working dir
  for (const auto& [lRelPath, _] : lastCommitIndex) {
    if (currentBlobHashes.find(lRelPath) == currentBlobHashes.end()) {
      deletedFiles_.push_back(lRelPath);
    }
  }
}

void Status::init() {
  Indexes currentIndex;
  if (LVCS_RC rc; RC_FAILURE(rc = Index::loadIndex(currentIndex))) {
    LOG_ERROR("Failed to load index: %d", rc);
  }
  Indexes lastCommitIndex = buildIndexFromLastCommit();
  FileBlobMap workingBlobHash = buildWorkingFilesBlobHash();

  collectStageFiles(lastCommitIndex, currentIndex);
  collectUnstagedFiles(lastCommitIndex, currentIndex, workingBlobHash);
  collectUntrackedFiles(lastCommitIndex, currentIndex, workingBlobHash);
  collectDeletedFiles(lastCommitIndex, workingBlobHash);
}

void Status::print() {
  if (stageFiles_.empty() && unstagedFiles_.empty() &&
      untrackedFiles_.empty() && deletedFiles_.empty()) {
    LOG_INFO("Nothing to commit, working tree clean");
    return;
  }
  if (stageFiles_.size() > 0) {
    LOG_INFO("Changes to be committed:");
    for (auto& [status, path] : stageFiles_) {
      LOG_GREEN("  %s: %s", getStagedStatusStr(status).c_str(), path.c_str());
    }
  }
  if (unstagedFiles_.size() > 0) {
    LOG_INFO("Changes not staged for commit:");
    for (auto& path : unstagedFiles_) {
      LOG_RED("  modified: %s", path.c_str());
    }
  }
  if (untrackedFiles_.size() > 0) {
    LOG_INFO("Untracked files:");
    for (auto& path : untrackedFiles_) {
      LOG_RED("  %s", path.c_str());
    }
  }
  if (deletedFiles_.size() > 0) {
    LOG_INFO("Deleted files:");
    for (auto& path : deletedFiles_) {
      LOG_RED("  %s", path.c_str());
    }
  }
}

namespace {
std::string getStagedStatusStr(StageFileStatus status) {
  switch (status) {
    case StageFileStatus::ADDED:
      return "added";
    case StageFileStatus::MODIFIED:
      return "modified";
    default:
      return "unknown";
  }
}
}  // namespace

}  // namespace lvcs
