#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "lvcs/ReturnCode.h"
#include "lvcs/Tree.h"
#include "lvcs/Types.h"

using lvcs::Bytes;
using lvcs::Tree;
using lvcs::TreeEntry;

namespace {

/** Convert 40-hex SHA1 string to 20 raw bytes (stored in Bytes). */
Bytes HexToRaw(const std::string& hex) {
  EXPECT_EQ(hex.size(), 40u) << "Hex must be 40 chars";
  auto hexval = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
  };
  Bytes out;
  out.resize(20);
  for (std::size_t i = 0; i < hex.size(); i += 2) {
    const int hi = hexval(hex[i]);
    const int lo = hexval(hex[i + 1]);
    EXPECT_GE(hi, 0);
    EXPECT_GE(lo, 0);
    out[i / 2] = static_cast<char>((hi << 4) | lo);
  }
  return out;
}

std::size_t CountNulls(const Bytes& data) {
  std::size_t c = 0;
  for (unsigned char ch : data) {
    if (ch == '\0') ++c;
  }
  return c;
}

// Small helper to quickly build a serialized record: "mode name\0" + raw(sha1)
void AppendRecord(Bytes& dst, int mode, const std::string& name,
                  const std::string& hex40) {
  dst += std::to_string(mode);
  dst += " ";
  dst += name;
  dst.push_back('\0');
  dst += HexToRaw(hex40);
}

}  // namespace

TEST(TreeTest, Deserialize_Fails_WhenMissingNullDelimiter) {
  // No '\0' present: parser must fail
  Bytes bad = std::string("100644 file.txt");  // missing delimiter and raw hash
  Tree out;
  EXPECT_EQ(Tree::fromContent(bad, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, Deserialize_Fails_WhenHashTooShort) {
  // Proper header + NUL, but only 10 raw bytes instead of 20
  Bytes bad;
  bad += "100644 a.txt";
  bad.push_back('\0');
  bad.append(std::string(10, '\x00'));  // short hash

  Tree out;
  EXPECT_EQ(Tree::fromContent(bad, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, Deserialize_InvalidMode) {
  Bytes bytes;
  AppendRecord(bytes, 999, "odd.txt",
               "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

  Tree out;
  ASSERT_EQ(Tree::fromContent(bytes, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

