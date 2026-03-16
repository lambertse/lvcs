#include "lvcs/Tree.h"

#include <algorithm>
#include <stdexcept>
#include <string>

#include "lvcs/Define.h"
#include "lvcs/Index.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"
#include "lvcs/utils/StringUtil.h"

namespace lvcs {
namespace {
Bytes hexToBytes(const std::string& hex);
std::string bytesToHex(const Bytes& bytes);

}  // namespace

Tree::Tree() : LVCSObject(LVCSObjectType::TREE, {}) {}

Tree::Tree(const std::vector<TreeEntry>& entries)
    : LVCSObject(LVCSObjectType::TREE, {}), entries_(entries) {
  content_ = serializeEntries();
}

bool Tree::isValidHex(const std::string& s) {
  if (s.size() != HASH_HEX_SIZE) return false;
  for (char c : s) {
    const bool is_digit = (c >= '0' && c <= '9');
    const bool is_low = (c >= 'a' && c <= 'f');
    const bool is_up = (c >= 'A' && c <= 'F');
    if (!(is_digit || is_low || is_up)) return false;
  }
  return true;
}

bool Tree::isValidName(const std::string& s) {
  return s.find('\0') == std::string::npos;
}

LVCS_RC Tree::addEntry(const TreeEntry& entry) {
  if (!isValidName(entry.name)) {
    return RC_ERROR_TREE_INVALID_NAME;
  }
  if (!isValidHex(entry.objHash)) {
    return RC_ERROR_TREE_INVALID_HASH;
  }

  entries_.push_back(entry);
  content_ = serializeEntries();
  return RC_OK;
}

std::vector<TreeEntry> Tree::getEntries() const { return entries_; }

Bytes Tree::serializeEntries() const {
  std::vector<TreeEntry> sortedEntries = entries_;
  std::sort(sortedEntries.begin(), sortedEntries.end(),
            [](const TreeEntry& a, const TreeEntry& b) {
              if (a.mode != b.mode) return a.mode < b.mode;  // dirs -> file
              if (a.name != b.name) return a.name < b.name;  // lexicographical
              return a.objHash < b.objHash;  // stable tie-breaker
            });

  Bytes data;
  data.reserve(sortedEntries.size() * (10 + 1 + HASH_BYTE_SIZE));

  for (const auto& entry : sortedEntries) {
    const std::string hdr =
        std::to_string(static_cast<int>(entry.mode)) + " " + entry.name;

    data += hdr;
    data.push_back('\0');

    if (!isValidHex(entry.objHash)) {
      throw std::runtime_error("Invalid object hash length/content");
    }
    const Bytes raw = hexToBytes(entry.objHash);
    data += raw;
  }

  return data;
}

LVCS_RC Tree::fromContent(const Bytes& data, Tree& outTree) {
  outTree.entries_.clear();

  std::size_t i = 0;
  try {
    while (i < data.size()) {
      // Locate NUL delimiter for "mode name"
      const std::size_t nullIdx = data.find('\0', i);
      if (nullIdx == std::string::npos) {
        return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      const std::string hdr = data.substr(i, nullIdx - i);
      const std::size_t spaceIdx = hdr.find(' ');
      if (spaceIdx == std::string::npos) {
        return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      const std::string modeTxt = hdr.substr(0, spaceIdx);
      const std::string name = hdr.substr(spaceIdx + 1);

      if (!isValidName(name)) {
        return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      // Parse mode (decimal as stored by this implementation).
      int modeVal = 0;
      try {
        modeVal = std::stoi(modeTxt);
      } catch (...) {
        return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      const std::size_t hashStartIdx = nullIdx + 1;
      if (hashStartIdx + HASH_BYTE_SIZE > data.size()) {
        return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      // Extract 20 raw bytes and convert to hex
      const Bytes rawHash(data.begin() + hashStartIdx,
                          data.begin() + hashStartIdx + HASH_BYTE_SIZE);
      const std::string objHash = bytesToHex(rawHash);

      // Only accept known modes (expandable later)
      TreeEntry::Mode modeEnum;
      switch (modeVal) {
        case static_cast<int>(TreeEntry::Mode::FILE):
          modeEnum = TreeEntry::Mode::FILE;
          break;
        case static_cast<int>(TreeEntry::Mode::DIRECTORY):
          modeEnum = TreeEntry::Mode::DIRECTORY;
          break;
        default:
          return RC_ERROR_TREE_DESERIALIZE_FAILED;
      }

      outTree.entries_.push_back({modeEnum, name, objHash});
      i = hashStartIdx + HASH_BYTE_SIZE;
    }

    outTree.content_ = data;
    return RC_OK;

  } catch (...) {
    return RC_ERROR_TREE_DESERIALIZE_FAILED;
  }
}

// Tree creation from index: create a tree object from the current index state
// and return its hash.
LVCS_RC Tree::createTreeFromIndex(std::string& treeHash) {
  Indexes index;
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(rc = Index::loadIndex(index))) {
    return RC_ERROR_INDEX_LOAD_FAILED;
  }
  if (index.empty()) {
    Tree emptyTree;
    return saveObject(emptyTree, treeHash);
  }

  Node root;
  // Build nodes
  for (const auto& [filename, blobHash] : index) {
    std::vector<std::string> parts = StringUtil::split(filename, '/');
    Node* currentNode = &root;
    for (size_t i = 0; i < parts.size() - 1; i++) {
      currentNode = &currentNode->dirs[parts[i]];
    }
    currentNode->files[parts.back()] = blobHash;
  }

  std::function<LVCS_RC(const Node&, std::string&)> buildTree =
      [&](const Node& node, std::string& outHash) -> LVCS_RC {
    Tree tree;
    // files
    for (const auto& [filename, blobHash] : node.files) {
      TreeEntry entry{TreeEntry::Mode::FILE, filename, blobHash};
      if (LVCS_RC rc; RC_FAILURE(rc = tree.addEntry(entry))) {
        LOG_ERROR("Failed to add tree entry for file %s: %d", filename.c_str(),
                  rc);
      }
    }
    // dirs
    for (const auto& [dirname, subtree] : node.dirs) {
      std::string subtreeHash;
      if (LVCS_RC rc; RC_FAILURE(rc = buildTree(subtree, subtreeHash))) {
        LOG_ERROR("Failed to build subtree for directory %s: %d",
                  dirname.c_str(), rc);
        return rc;
      }
      TreeEntry entry{TreeEntry::Mode::DIRECTORY, dirname, subtreeHash};
      if (LVCS_RC rc; RC_FAILURE(rc = tree.addEntry(entry))) {
        LOG_ERROR("Failed to add tree entry for directory %s: %d",
                  dirname.c_str(), rc);
        return rc;
      }
    };
    return saveObject(tree, outHash);
  };

  return buildTree(root, treeHash);
}

namespace {
Bytes hexToBytes(const std::string& hex) {
  if (hex.size() % 2 != 0) throw std::runtime_error("Invalid hex length");
  Bytes out;
  out.resize(hex.size() / 2);
  auto hexval = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
  };
  for (std::size_t i = 0; i < hex.size(); i += 2) {
    const int hi = hexval(hex[i]);
    const int lo = hexval(hex[i + 1]);
    if (hi < 0 || lo < 0) throw std::runtime_error("Invalid hex char");
    out[i / 2] = static_cast<char>((hi << 4) | lo);
  }
  return out;
}

std::string bytesToHex(const Bytes& bytes) {
  static constexpr char kHex[] = "0123456789abcdef";
  const std::size_t len = bytes.size();
  std::string out;
  out.resize(len * 2);
  for (std::size_t i = 0; i < len; ++i) {
    const unsigned char b = static_cast<unsigned char>(bytes[i]);
    out[2 * i] = kHex[b >> 4];
    out[2 * i + 1] = kHex[b & 0x0F];
  }
  return out;
}

}  // namespace
}  // namespace lvcs
