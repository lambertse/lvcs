#pragma once

#include "lvcs/LVCSObject.h"
#include <map>

namespace lvcs {
using BlobHash = std::string; 
using FileBlobMap = std::map<std::string, BlobHash>; 
class Blob : public LVCSObject {
 public:
  explicit Blob(std::string content);
  ~Blob() override = default;
};
}  // namespace lvcs
