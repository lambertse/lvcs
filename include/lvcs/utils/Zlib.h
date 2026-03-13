#pragma once

#include "lvcs/Types.h"
#ifndef Z_BEST_SPEED
#define Z_BEST_SPEED 1
#endif
namespace lvcs {
class Zlib {
 public:
  static LVCS_RC compress(const Bytes& input, Bytes& output, int level = Z_BEST_SPEED);
  static LVCS_RC decompress(const Bytes& input, Bytes& output);
};
}  // namespace lvcs
