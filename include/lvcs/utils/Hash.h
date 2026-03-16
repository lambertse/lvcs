#pragma once

#include "lvcs/Define.h"
#include "lvcs/Types.h"

#if defined(HASHTYPE_SHA1)
#include "lvcs/utils/SHA1.h"
#define SHA SHA1
#elif defined(HASHTYPE_SHA256)
#include "lvcs/utils/SHA256.h"
#define SHA SHA256
#endif

namespace lvcs {

class Hash {
 public:
  Hash() = default;
  ~Hash() = default;
  void update(const Bytes& data);
  void update(std::istream& is);

  Bytes get();

 private:
  SHA impl_;
};

}  // namespace lvcs
