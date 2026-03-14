#pragma once

#include <map>
#include <string>
#include <vector>

#include "lvcs/Blob.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Types.h"

namespace lvcs {

struct TreeEntry {
  enum class Mode {
    FILE = 100644,
    DIRECTORY = 40000,
  };

  Mode mode;
  std::string name;     // filename or directory name (no NUL allowed)
  std::string objHash;  // hex string (40 hex chars for SHA-1)
};

struct Node {
  FileBlobMap files;                 // filename -> blob hash
  std::map<std::string, Node> dirs;  // dirname -> subtree
};

class Tree : public LVCSObject {
 public:
  Tree();
  explicit Tree(const std::vector<TreeEntry>& entries);
  ~Tree() override = default;

  std::vector<TreeEntry> getEntries() const;
  static LVCS_RC createTreeFromIndex(std::string& treeHash);
  static LVCS_RC fromContent(const Bytes& content, Tree& outTree);

 private:
  LVCS_RC addEntry(const TreeEntry& entry);
  Bytes serializeEntries() const;

 private:
  static constexpr std::size_t kHashRawLen = 20;  // bytes
  static constexpr std::size_t kHashHexLen = 40;  // hex chars

  // helpers
  static bool isValidHex40(const std::string& s);
  static bool isValidName(const std::string& s);

  std::vector<TreeEntry> entries_;
};

}  // namespace lvcs
