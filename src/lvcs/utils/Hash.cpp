#include "lvcs/utils/Hash.h"

namespace lvcs {

void Hash::update(const Bytes& data) { impl_.update(data); }

void Hash::update(std::istream& is) { impl_.update(is); }

Bytes Hash::get() { return impl_.get(); }

}  // namespace lvcs
