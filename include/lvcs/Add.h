#pragma once
#include <string>

#include "lvcs/FileSystem.h"
#include "lvcs/Types.h"

namespace lvcs {

class Add {
 public:
  Add();
  ~Add() = default;

  LVCS_RC addFile(const std::string& relPath);
  LVCS_RC addDir(const std::string& relPath);
  LVCS_RC addPath(const std::string& relPath);
};

}  // namespace lvcs
