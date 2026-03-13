#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "lvcs/utils/SHA1.h"  

using lvcs::SHA1;

// --- Known SHA-1 vectors ---
// Sources: RFC 3174 (Section 7), FIPS PUB 180-1
// "" (empty) -> da39a3ee5e6b4b0d3255bfef95601890afd80709
// "abc" -> a9993e364706816aba3e25717850c26c9cd0d89d
// "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq" ->
// 84983e441c3bd26ebaae4aa1f95129e5e54670f1 1,000,000 'a' ->
// 34aa973cd4c4daa4f61eeb2bdbad27316534016f "The quick brown fox jumps over the
// lazy dog" -> 2fd4e1c67a2d28fced849ee1bb76e7391b93eb12 "The quick brown fox
// jumps over the lazy cog" -> de9f2c7fd25e1b3afad3e85a0bd17d9b100db4b3

struct Sha1Vector {
  std::string input;
  std::string expected_hex;
  std::string name;
};

static std::vector<Sha1Vector> KnownVectors() {
  return {
      {"", "da39a3ee5e6b4b0d3255bfef95601890afd80709", "empty"},
      {"abc", "a9993e364706816aba3e25717850c26c9cd0d89d", "abc"},
      {"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
       "84983e441c3bd26ebaae4aa1f95129e5e54670f1", "rfc-long"},
      {"The quick brown fox jumps over the lazy dog",
       "2fd4e1c67a2d28fced849ee1bb76e7391b93eb12", "quick-brown-dog"},
      {"The quick brown fox jumps over the lazy cog",
       "de9f2c7fd25e1b3afad3e85a0bd17d9b100db4b3", "quick-brown-cog"},
  };
}

// Helper: compute SHA-1 via one-shot update(string)
static std::string Sha1OfString(const std::string& s) {
  SHA1 sha;
  sha.update(s);
  return sha.get();
}

// Helper: compute with split updates
static std::string Sha1OfChunks(const std::string& s,
                                const std::vector<size_t>& chunks) {
  SHA1 sha;
  size_t pos = 0;
  for (size_t len : chunks) {
    if (pos >= s.size()) break;
    const size_t take = std::min(len, s.size() - pos);
    sha.update(s.substr(pos, take));
    pos += take;
  }
  // If chunks underspecified, feed the rest
  if (pos < s.size()) {
    sha.update(s.substr(pos));
  }
  return sha.get();
}

// Helper: compute via std::istream path
static std::string Sha1OfStream(const std::string& s) {
  SHA1 sha;
  std::istringstream is(s);
  sha.update(is);
  return sha.get();
}

TEST(SHA1, KnownVectors_OneShot) {
  for (const auto& v : KnownVectors()) {
    EXPECT_EQ(Sha1OfString(v.input), v.expected_hex) << "Vector: " << v.name;
  }
}

TEST(SHA1, KnownVectors_Stream) {
  for (const auto& v : KnownVectors()) {
    EXPECT_EQ(Sha1OfStream(v.input), v.expected_hex) << "Vector: " << v.name;
  }
}

TEST(SHA1, SplitUpdates_VariousChunkings) {
  const std::string data =
      "This is a test payload to verify that multiple updates() produce the "
      "same result as a single update, even when split in odd boundaries. "
      "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  const std::string expected = Sha1OfString(data);

  // Different chunk shapes: small, prime-ish, and large
  std::vector<std::vector<size_t>> chunkings = {
      std::vector<size_t>(data.size(), 1),  // byte-by-byte
      {3, 5, 7, 11, 13, 17, 19, 23, 29},  // weird primes; will spill remainder
      {64, 128, 1024},                    // bigger chunks
  };

  for (const auto& chunks : chunkings) {
    EXPECT_EQ(Sha1OfChunks(data, chunks), expected);
  }
}

TEST(SHA1, MillionAs) {
  // 1,000,000 times 'a'
  std::string data(1'000'000, 'a');
  EXPECT_EQ(Sha1OfString(data), "34aa973cd4c4daa4f61eeb2bdbad27316534016f");
}

TEST(SHA1, GetResetsState_ForNextRun) {
  SHA1 sha;

  sha.update("abc");
  const std::string h1 = sha.get();
  EXPECT_EQ(h1, "a9993e364706816aba3e25717850c26c9cd0d89d");

  // Immediately calling get() again with no further update -> hash of empty
  // string
  const std::string h2 = sha.get();
  EXPECT_EQ(h2, "da39a3ee5e6b4b0d3255bfef95601890afd80709");

  // And it should work for a new message
  sha.update("The quick brown fox jumps over the lazy dog");
  const std::string h3 = sha.get();
  EXPECT_EQ(h3, "2fd4e1c67a2d28fced849ee1bb76e7391b93eb12");
}

TEST(SHA1, StreamAndStringProduceSameDigest) {
  // Use random-ish data to avoid bias
  std::string data;
  data.reserve(10000);
  for (int i = 0; i < 10000; ++i) {
    data.push_back(static_cast<char>((i * 1315423911u) & 0xFF));
  }

  const std::string a = Sha1OfString(data);
  const std::string b = Sha1OfStream(data);
  EXPECT_EQ(a, b);
}

TEST(SHA1, FromFile_ComputesExpectedDigest) {
  // Create a temporary file
  namespace fs = std::filesystem;
  const fs::path tmpDir = fs::temp_directory_path();
  const fs::path filePath = tmpDir / "sha1_test_temp.bin";

  const std::string contents =
      "File content under test.\n"
      "Line 2.\n"
      "Binary:\x00\x01\x02\xff";

  {
    std::ofstream ofs(filePath, std::ios::binary);
    ASSERT_TRUE(ofs.good());
    ofs.write(contents.data(), static_cast<std::streamsize>(contents.size()));
    ASSERT_TRUE(ofs.good());
  }

  // Compute expected via in-memory path
  const std::string expected = Sha1OfString(contents);

  // Compare with from_file()
  const std::string got = SHA1::from_file(filePath.string());
  EXPECT_EQ(got, expected);

  // Cleanup
  std::error_code ec;
  fs::remove(filePath, ec);
}
