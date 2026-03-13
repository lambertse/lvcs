#include "lvcs/LVCSObject.h"

#include "lvcs/FileSystem.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {
const static fs::path sObjectDir = PathDefinition::getInstance().objectsDir();

LVCSObject::LVCSObject(LVCSObjectType type, std::string content)
    : type_(type), content_(std::move(content)) {}

Bytes LVCSObject::hash() const {}

Bytes LVCSObject::serialize() const {}

LVCSObject LVCSObject::deserialize(const Bytes& data) {}

LVCS_RC LVCSObject::saveObject(const LVCSObject& object, Bytes& outHash) {
  LVCS_RC rc = RC_OK;
  Bytes objectHash = object.hash();
  fs::path objDir = sObjectDir / objectHash.substr(0, 2);
  fs::path objPath = objDir / objectHash.substr(2);
  if (!fs::exists(objPath)) {
    fs::create_directories(objDir);
    auto data = object.serialize();
    rc = FileUtils::writeTextToFile(objPath, data);
  }
  outHash = objectHash;
  return rc;
}

LVCS_RC LVCSObject::loadObject(const Bytes& hash, LVCSObject& outObject) {
  fs::path objPath = sObjectDir / hash.substr(0, 2) / hash.substr(2);
  if (!fs::exists(objPath)) {
    LOG_ERROR("Object with hash %s does not exist", hash.c_str());
    return RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND;
  }
  std::string data;
  if (LVCS_RC rc; RC_FAILURE(rc = FileUtils::readTextFromFile(objPath, data))) {
    return rc;
  }
  outObject = LVCSObject::deserialize(data);
  return RC_OK;
}

}  // namespace lvcs
