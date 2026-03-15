#include "lvcs/Add.h"

#include "lvcs/Blob.h"
#include "lvcs/Define.h"
#include "lvcs/FileSystem.h"
#include "lvcs/Index.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Status.h"
#include "lvcs/Types.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {
const static fs::path sLVCSDir = PathDefinition::getInstance().LVCSDir();
const static fs::path sCWD = PathDefinition::getInstance().workingDir();

Add::Add() {}

LVCS_RC Add::addFileInternal(Indexes& index, const std::string& relPath) {
  LVCS_RC rc = RC_OK;
  fs::path filePath = sCWD / relPath;
  if (!fs::exists(filePath)) {
    LOG_ERROR("File %s does not exist", filePath.string().c_str());
    return RC_ERROR_FILE_NOT_EXIST;
  }

  Bytes content;
  if (RC_FAILURE(rc = FileUtils::readTextFromFile(filePath, content))) {
    return rc;
  }
  Blob blob(content);
  Bytes blobHash;
  if (RC_FAILURE(rc = LVCSObject::saveObject(blob, blobHash))) {
    return rc;
  }

  Index::loadIndex(index);
  index[relPath] = blobHash;

  return rc;
}

LVCS_RC Add::addFile(const std::string& relPath) {
  LVCS_RC rc = RC_OK;
  fs::path filePath = sCWD / relPath;
  if (!fs::exists(filePath)) {
    LOG_ERROR("File %s does not exist", filePath.string().c_str());
    return RC_ERROR_FILE_NOT_EXIST;
  }

  Bytes content;
  if (RC_FAILURE(rc = FileUtils::readTextFromFile(filePath, content))) {
    return rc;
  }
  Blob blob(content);
  Bytes blobHash;
  if (shouldSkipFile(relPath, blob.hash())) {
    return RC_OK;
  }

  if (RC_FAILURE(rc = LVCSObject::saveObject(blob, blobHash))) {
    return rc;
  }

  currentIndex_[relPath] = blobHash;
  return rc;
}

LVCS_RC Add::addDir(const std::string& relPath) {
  LVCS_RC rc = RC_OK;
  int count = 0;
  fs::path dirPath = sCWD / relPath;
  if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
    LOG_ERROR("Directory %s does not exist", dirPath.string().c_str());
    return RC_ERROR_NOT_A_DIRECTORY;
  }

  auto files = FileUtils::getAllFiles(
      dirPath, PathDefinition::getInstance().ignoredPaths());

  for (const auto& file : files) {
    auto relFilePath = fs::relative(file, sCWD).string();

    Bytes content;
    if (RC_FAILURE(rc = FileUtils::readTextFromFile(file, content))) {
      return rc;
    }
    Blob blob(content);
    Bytes blobHash = blob.hash();
    if (shouldSkipFile(relFilePath, blobHash)) {
      continue;
    }
    LVCSObject::saveObject(blob, blobHash);
    currentIndex_[relFilePath] = blobHash;
    count++;
  }

  if (count > 0) {
    LOG_INFO("Added %d files from directory %s", count,
             dirPath.string().c_str());
  } else {
    LOG_INFO("No files added from directory %s", dirPath.string().c_str());
  }
  return rc;
}

LVCS_RC Add::add(const std::string& relPath) {
  loadIndex();
  LVCS_RC rc = RC_OK;

  fs::path fullPath = sCWD / relPath;
  if (!fs::exists(fullPath)) {
    LOG_ERROR("File or directory %s does not exist", fullPath.string().c_str());
    return RC_ERROR_FILE_NOT_EXIST;
  }

  if (fs::is_regular_file(fullPath)) {
    if (RC_FAILURE(rc = addFile(relPath))) {
      LOG_ERROR("Failed to add file %s: %d", fullPath.string().c_str(), rc);
      return rc;
    }
  } else if (fs::is_directory(fullPath)) {
    if (RC_FAILURE(rc = addDir(relPath))) {
      LOG_ERROR("Failed to add directory %s: %d", fullPath.string().c_str(),
                rc);
      return rc;
    }
  } else {
    LOG_ERROR("Unsupported file type for %s", fullPath.string().c_str());
    return RC_ERROR_UNKNOWN;
  }

  saveIndex();
  return rc;
}

LVCS_RC Add::add(const std::vector<std::string>& relPaths) {
  loadIndex();
  for (const auto& relPath : relPaths) {
    fs::path fullPath = sCWD / relPath;
    if (!fs::exists(fullPath)) {
      LOG_ERROR("File or directory %s does not exist",
                fullPath.string().c_str());
      return RC_ERROR_FILE_NOT_EXIST;
    }

    if (fs::is_regular_file(fullPath)) {
      if (LVCS_RC rc; RC_FAILURE(rc = addFile(relPath))) {
        LOG_ERROR("Failed to add file %s: %d", fullPath.string().c_str(), rc);
      }
    } else if (fs::is_directory(fullPath)) {
      if (LVCS_RC rc; RC_FAILURE(rc = addDir(relPath))) {
        LOG_ERROR("Failed to add directory %s: %d", fullPath.string().c_str(),
                  rc);
      }
    } else {
      LOG_ERROR("Unsupported file type for %s", fullPath.string().c_str());
    }
  }

  saveIndex();
  return RC_OK;
}

LVCS_RC Add::loadIndex() {
  Index::loadIndex(currentIndex_);
  lastCommitIndex_ = Status::buildIndexFromLastCommit();
  return RC_OK;
}

LVCS_RC Add::saveIndex() {
  LVCS_RC rc = RC_OK;
  rc = Index::saveIndex(currentIndex_);
  return rc;
}

bool Add::shouldSkipFile(const std::string& relPath, const Bytes& blobHash) {
  bool ret = false;
  if (lastCommitIndex_.find(relPath) != lastCommitIndex_.end() &&
      lastCommitIndex_[relPath] == blobHash) {
    ret = true;  // skip files already in last commit with same content
  }
  if (currentIndex_.find(relPath) != currentIndex_.end() &&
      currentIndex_[relPath] == blobHash) {
    ret = true;  // skip files already in index with same content
  }
  return ret;
}

}  // namespace lvcs
