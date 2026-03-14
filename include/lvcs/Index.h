#pragma once
#include <map>
#include <string>

#include "lvcs/Types.h"

namespace lvcs {

using Indexes = std::map<std::string, std::string>;  // relPath -> objectHash
class Index {
 public:
  Index();
  ~Index() = default;

  static LVCS_RC saveIndex(const Indexes& index);
  static LVCS_RC loadIndex(Indexes& outIndex);
  static LVCS_RC createIndexFromTree(const std::string& treeHash,
                                     Indexes& outIndex,
                                     const std::string& prefix = "");
};

}  // namespace lvcs
