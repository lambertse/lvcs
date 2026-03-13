#include "lvcs/Add.h"

#include "lvcs/Blob.h"
#include "lvcs/Define.h"
#include "lvcs/FileSystem.h"
#include "lvcs/Index.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {
const static fs::path sLVCSDir = PathDefinition::getInstance().LVCSDir();
const static fs::path sCWD = PathDefinition::getInstance().workingDir();

namespace {
bool isLVCSInternalPath(const fs::path& path);
}

Add::Add() {}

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
  if (RC_FAILURE(rc = LVCSObject::saveObject(blob, blobHash))) {
    return rc;
  }

  Indexes index;
  Index::loadIndex(index);
  index[relPath] = blobHash;
  Index::saveIndex(index);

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

  Indexes index;
  Index::loadIndex(index);
  for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
    if (!fs::is_regular_file(entry.path())) continue;

    auto relFilePath = fs::relative(entry.path(), sCWD).string();
    if (isLVCSInternalPath(relFilePath)) {
      LOG_VERBOSE("Skipping internal file %s", relFilePath.c_str());
      continue;
    }

    Bytes content;
    if (RC_FAILURE(rc = FileUtils::readTextFromFile(entry.path(), content))) {
      return rc;
    }
    Blob blob(content);
    Bytes blobHash;
    LVCSObject::saveObject(blob, blobHash);
    index[relFilePath] = blobHash;
    count++;
  }

  Index::saveIndex(index);
  if (count > 0) {
    LOG_INFO("Added %d files from directory %s", count,
             dirPath.string().c_str());
  } else {
    LOG_INFO("No files added from directory %s", dirPath.string().c_str());
  }
  return rc;
}

LVCS_RC Add::addPath(const std::string& relPath) {
  fs::path fullPath = sCWD / relPath;
  if (!fs::exists(fullPath)) {
    LOG_ERROR("File or directory %s does not exist", fullPath.string().c_str());
    return RC_ERROR_FILE_NOT_EXIST;
  }

  if (fs::is_regular_file(fullPath)) {
    return addFile(relPath);
  } else if (fs::is_directory(fullPath)) {
    return addDir(relPath);
  } else {
    LOG_ERROR("Unsupported file type for %s", fullPath.string().c_str());
    return RC_ERROR_UNKNOWN;
  }
}

namespace {
bool isLVCSInternalPath(const fs::path& path) {
  static int prefixLen = std::string(LVCS_PATH).length();
  return path.string().substr(0, prefixLen) == LVCS_PATH;
}
}  // namespace
}  // namespace lvcs
