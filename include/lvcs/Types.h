#pragma once

#include <string>
namespace lvcs {

#define LVCS_RC int32_t

typedef std::string Bytes;
typedef unsigned char Byte;
typedef std::array<uint8_t, 32> Digest;

}  // namespace lvcs
