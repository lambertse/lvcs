#include "lvcs/Blob.h"

namespace lvcs {

Blob::Blob(std::string content)
    : LVCSObject(LVCSObjectType::BLOB, std::move(content)) {}

}  // namespace lvcs
