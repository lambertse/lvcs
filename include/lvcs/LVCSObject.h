#pragma once
#include <string>

#include "lvcs/Types.h"

namespace lvcs {
enum class LVCSObjectType {
  UNKNOWN = 0,
  BLOB,
  TREE,
};
class LVCSObject {
 public:
  LVCSObject() = default;
  explicit LVCSObject(LVCSObjectType type, std::string content);
  virtual ~LVCSObject() = default;

  LVCSObjectType type() const;
  Bytes hash() const;
  Bytes content() const;

  static LVCS_RC saveObject(const LVCSObject& object, Bytes& outHash);
  static LVCS_RC loadObject(const Bytes& hash, LVCSObject& outObject);

 private:
  Bytes rawBuffer() const;
  std::string typeStr() const;

  static Bytes serialize(LVCSObject object);
  static LVCSObject deserialize(const Bytes& data);

 protected:
  LVCSObjectType type_ = LVCSObjectType::UNKNOWN;
  Bytes content_;
};
}  // namespace lvcs
