#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include "lvcs/Types.h"

namespace lvcs {
class SHA1 {
 public:
  SHA1();
  void update(const Bytes& s);
  void update(std::istream& is);

  Bytes get();
 private:
  uint32_t digest[5];
  std::string buffer;
  uint64_t transforms;
};
}  // namespace lvcs::utils
