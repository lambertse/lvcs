#include "lvcs/LVCSObject.h"

#include <sstream>

#include "lvcs/FileSystem.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"
#include "lvcs/utils/Hash.h"
#include "lvcs/utils/Zlib.h"

namespace lvcs {
namespace {
LVCSObjectType parseType(const std::string& typeStr);
std::string typeStr(LVCSObjectType type);
}  // namespace
const static fs::path sObjectDir = PathDefinition::getInstance().objectsDir();

LVCSObject::LVCSObject(LVCSObjectType type, std::string content)
    : type_(type), content_(std::move(content)) {}

LVCSObjectType LVCSObject::type() const { return type_; }

Bytes LVCSObject::hash() const {
  Hash hash;
  hash.update(rawBuffer());
  return hash.get();
}

Bytes LVCSObject::serialize(LVCSObject object) {
  Bytes outData;
  Zlib::compress(object.rawBuffer(), outData);
  return outData;
}

Bytes LVCSObject::content() const { return content_; }

LVCSObject LVCSObject::deserialize(const Bytes& data) {
  Bytes decompressed;
  if (LVCS_RC rc; RC_FAILURE(rc = Zlib::decompress(data, decompressed))) {
    LOG_ERROR("Failed to decompress object data: %d", rc);
    return LVCSObject();
  }
  auto it = std::find(decompressed.begin(), decompressed.end(), '\0');
  if (it == decompressed.end()) {
    LOG_ERROR("Invalid object data: missing header");
    return LVCSObject();
  }
  std::string header(decompressed.begin(), it);
  Bytes content(it + 1, decompressed.end());

  auto pos = header.find(' ');
  if (pos == std::string::npos) {
    LOG_ERROR("Invalid object header: %s", header.c_str());
    return LVCSObject();
  }
  std::string typeStr = header.substr(0, pos);
  std::string sizeStr = header.substr(pos + 1);
  size_t size;
  try {
    size = std::stoul(sizeStr);
  } catch (const std::exception& e) {
    LOG_ERROR("Invalid object header size: %s", sizeStr.c_str());
    return LVCSObject();
  }
  if (size != content.size()) {
    LOG_ERROR("Object content size mismatch: expected %zu, got %zu", size,
              content.size());
    return LVCSObject();
  }
  return LVCSObject(parseType(typeStr), std::move(content));
}

LVCS_RC LVCSObject::saveObject(const LVCSObject& object, Bytes& outHash) {
  LVCS_RC rc = RC_OK;
  Bytes objectHash = object.hash();
  fs::path objDir = sObjectDir / objectHash.substr(0, 2);
  fs::path objPath = objDir / objectHash.substr(2);
  if (!fs::exists(objPath)) {
    fs::create_directories(objDir);
    auto data = LVCSObject::serialize(object);
    rc = FileUtils::writeTextToFile(objPath, data);
  }
  outHash = objectHash;
  return rc;
}

LVCS_RC LVCSObject::loadObject(const Bytes& hash, LVCSObject& outObject) {
  if (hash.empty()) {
    LOG_ERROR("Hash is empty");
    return RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND;
  }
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

LVCS_RC LVCSObject::destroyObject(const Bytes& hash) {
  if (hash.empty()) {
    LOG_ERROR("Hash is empty");
    return RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND;
  }
  fs::path objPath = sObjectDir / hash.substr(0, 2) / hash.substr(2);
  if (!fs::exists(objPath)) {
    LOG_ERROR("Object with hash %s does not exist", hash.c_str());
    return RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND;
  }
  fs::remove(objPath);
  return RC_OK;
}

Bytes LVCSObject::rawBuffer() const {
  std::ostringstream header;
  header << typeStr(type_) << " " << content_.size() << '\0';
  std::string hdr = header.str();
  return hdr + content_;
}

namespace {
LVCSObjectType parseType(const std::string& typeStr) {
  if (typeStr == "blob") {
    return LVCSObjectType::BLOB;
  } else if (typeStr == "tree") {
    return LVCSObjectType::TREE;
  } else if (typeStr == "commit") {
    return LVCSObjectType::COMMIT;
  }
  return LVCSObjectType::UNKNOWN;
}
std::string typeStr(LVCSObjectType type) {
  switch (type) {
    case LVCSObjectType::BLOB:
      return "blob";
    case LVCSObjectType::TREE:
      return "tree";
    case LVCSObjectType::COMMIT:
      return "commit";
    default:
      return "unknown";
  }
}

}  // namespace

}  // namespace lvcs
