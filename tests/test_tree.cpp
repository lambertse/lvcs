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

TEST(TreeTest, Serialize_SortsAndFormats) {
  // Entries intentionally out of sort order:
  // - file b.txt
  // - dir dir
  // - file a.txt (two hashes to exercise tie-breaker by hash)
  Tree t;
  ASSERT_EQ(t.addEntry({TreeEntry::Mode::FILE, "b.txt",
                        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"}),
            RC_OK);
  ASSERT_EQ(t.addEntry({TreeEntry::Mode::DIRECTORY, "dir",
                        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"}),
            RC_OK);
  ASSERT_EQ(t.addEntry({TreeEntry::Mode::FILE, "a.txt",
                        "0123456789abcdef0123456789abcdef01234567"}),
            RC_OK);
  ASSERT_EQ(t.addEntry({TreeEntry::Mode::FILE, "a.txt",
                        "89abcdef0123456789abcdef0123456789abcdef"}),
            RC_OK);

  const Bytes actual = t.serialize();

  // Expected order (by your comparator):
  // directories first (40000), then by name (a.txt before b.txt), then by hash
  Bytes expected;
  AppendRecord(expected, static_cast<int>(TreeEntry::Mode::DIRECTORY), "dir",
               "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
  AppendRecord(expected, static_cast<int>(TreeEntry::Mode::FILE), "a.txt",
               "0123456789abcdef0123456789abcdef01234567");
  AppendRecord(expected, static_cast<int>(TreeEntry::Mode::FILE), "a.txt",
               "89abcdef0123456789abcdef0123456789abcdef");
  AppendRecord(expected, static_cast<int>(TreeEntry::Mode::FILE), "b.txt",
               "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

  EXPECT_EQ(actual, expected);
}

TEST(TreeTest, RoundTrip_SerializeDeserialize) {
  std::vector<TreeEntry> entries = {
      {TreeEntry::Mode::FILE, "hello.txt",
       "0123456789abcdef0123456789abcdef01234567"},
      {TreeEntry::Mode::DIRECTORY, "src",
       "89abcdef0123456789abcdef0123456789abcdef"},
      {TreeEntry::Mode::FILE, "world.txt",
       "ffffffffffffffffffffffffffffffffffffffff"},
  };

  Tree t(entries);
  const Bytes bytes = t.serialize();

  Tree out;
  LVCS_RC rc = Tree::deserialize(bytes, out);
  ASSERT_EQ(rc, RC_OK);

  // Round-trip should preserve byte-wise serialization
  EXPECT_EQ(out.serialize(), bytes);
}

TEST(TreeTest, Deserialize_Fails_WhenMissingNullDelimiter) {
  // No '\0' present: parser must fail
  Bytes bad = std::string("100644 file.txt");  // missing delimiter and raw hash
  Tree out;
  EXPECT_EQ(Tree::deserialize(bad, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, Deserialize_Fails_WhenHashTooShort) {
  // Proper header + NUL, but only 10 raw bytes instead of 20
  Bytes bad;
  bad += "100644 a.txt";
  bad.push_back('\0');
  bad.append(std::string(10, '\x00'));  // short hash

  Tree out;
  EXPECT_EQ(Tree::deserialize(bad, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, Deserialize_InvalidMode) {
  Bytes bytes;
  AppendRecord(bytes, 999, "odd.txt",
               "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

  Tree out;
  ASSERT_EQ(Tree::deserialize(bytes, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, Deserialize_ClearsOutTree) {
  Bytes bytes1, bytes2;
  AppendRecord(bytes1, 100644, "a.txt",
               "0123456789abcdef0123456789abcdef01234567");
  AppendRecord(bytes2, 100644, "b.txt",
               "89abcdef0123456789abcdef0123456789abcdef");

  Tree out;
  ASSERT_EQ(Tree::deserialize(bytes1, out), RC_OK);
  ASSERT_EQ(CountNulls(out.serialize()), 1u);

  // With the fix, calling deserialize should RESET the tree first (not append)
  ASSERT_EQ(Tree::deserialize(bytes2, out), RC_OK);
  EXPECT_EQ(CountNulls(out.serialize()), 1u);
  EXPECT_NE(out.serialize().find("b.txt"), std::string::npos);
  EXPECT_EQ(out.serialize().find("a.txt"), std::string::npos);
}

TEST(TreeTest, Deserialize_RejectsUnknownMode) {
  Bytes bytes;
  AppendRecord(bytes, 999, "odd.txt",
               "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

  Tree out;
  EXPECT_EQ(Tree::deserialize(bytes, out), RC_ERROR_TREE_DESERIALIZE_FAILED);
}

TEST(TreeTest, AddEntry_RejectsInvalidHashLength) {
  Tree t;
  // 39 hex chars (invalid)
  LVCS_RC rc = t.addEntry({TreeEntry::Mode::FILE, "bad.txt",
                           "0123456789abcdef0123456789abcdef0123456"});
  // Expect something like RC_ERROR_INVALID_HASH (adjust if you used a different
  // code)
  EXPECT_NE(rc, RC_OK);
}

TEST(TreeTest, AddEntry_RejectsNameWithEmbeddedNul) {
  Tree t;
  const std::string name_with_nul{"a\0b", 3};
  LVCS_RC rc = t.addEntry({TreeEntry::Mode::FILE, name_with_nul,
                           "0123456789abcdef0123456789abcdef01234567"});
  // Expect something like RC_ERROR_INVALID_NAME (adjust if you used a different
  // code)
  EXPECT_NE(rc, RC_OK);
}
