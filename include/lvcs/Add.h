#pragma once
#include <string>

#include "lvcs/Blob.h"
#include "lvcs/FileSystem.h"
#include "lvcs/Index.h"
#include "lvcs/Types.h"

namespace lvcs {

class Add {
 public:
  Add();
  ~Add() = default;

  LVCS_RC add(const std::string& relPath);
  LVCS_RC add(const std::vector<std::string>& relPaths);

 private:
  LVCS_RC addFileInternal(Indexes& idx, const std::string& relPath);
  LVCS_RC addFile(const std::string& relPath);
  LVCS_RC addDir(const std::string& relPath);

  LVCS_RC loadIndex();
  LVCS_RC saveIndex();

  bool shouldSkipFile(const std::string& relPath, const Bytes& blobHash);

 private:
  Indexes currentIndex_;
  Indexes lastCommitIndex_;
};

}  // namespace lvcs
