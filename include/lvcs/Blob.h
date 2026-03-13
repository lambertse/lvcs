#pragma once

#include "lvcs/LVCSObject.h"

namespace lvcs {
class Blob : public LVCSObject {
 public:
  explicit Blob(std::string content);
  ~Blob() override = default;
};
}  // namespace lvcs
