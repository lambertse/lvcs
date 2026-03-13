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
};

}  // namespace lvcs
