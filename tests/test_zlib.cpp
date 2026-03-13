#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <random>
#include <string>

#include "lvcs/ReturnCode.h"
#include "lvcs/Types.h"
#include "lvcs/utils/Zlib.h"

using namespace lvcs;

// Utility: normalize decompress behavior to return an LVCS_RC even if
static LVCS_RC DecompressSafe(const Bytes& in, Bytes& out) {
  try {
    return Zlib::decompress(in, out);
  } catch (const std::exception&) {
    return RC_ERROR_DECOMPRESS;
  }
}

// Helpers to generate test data
static Bytes MakeRandom(size_t n, uint32_t seed = 123456789u) {
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int> dist(0, 255);
  Bytes s;
  s.resize(n);
  for (size_t i = 0; i < n; ++i) {
    s[i] = static_cast<char>(dist(rng));
  }
  return s;
}

static Bytes MakeRepeatingPattern(const std::string& pattern, size_t total) {
  Bytes out;
  out.reserve(total);
  while (out.size() < total) {
    const size_t remaining = total - out.size();
    out.append(pattern, 0, std::min(pattern.size(), remaining));
  }
  return out;
}

static Bytes MakeBinary0to255(size_t repeats) {
  Bytes out;
  out.reserve(256 * repeats);
  for (size_t r = 0; r < repeats; ++r) {
    for (int b = 0; b <= 255; ++b) {
      out.push_back(static_cast<char>(b));
    }
  }
  return out;
}

static Bytes CorruptByFlipMiddleBit(const Bytes& in) {
  if (in.empty()) return in;
  Bytes out = in;
  const size_t mid = out.size() / 2;
  out[mid] ^= 0x01;  // flip one bit
  return out;
}

TEST(ZlibTest, CompressDecompress_Empty) {
  Bytes input;  // empty
  Bytes compressed, decompressed;

  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  EXPECT_FALSE(
      compressed.empty());  // zlib produces a small zlib stream for empty input

  EXPECT_EQ(DecompressSafe(compressed, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, CompressDecompress_SimpleAscii) {
  Bytes input = "Hello, world! This is a small test string.";
  Bytes compressed, decompressed;

  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  ASSERT_EQ(DecompressSafe(compressed, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, CompressDecompress_BinaryWithNulls) {
  // 0..255 repeated creates embedded '\0' and full binary range
  Bytes input = MakeBinary0to255(/*repeats=*/4);
  ASSERT_GT(input.size(), 0u);

  Bytes compressed, decompressed;
  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  ASSERT_EQ(DecompressSafe(compressed, decompressed), RC_OK);

  EXPECT_EQ(decompressed.size(), input.size());
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, CompressDecompress_HighlyCompressible) {
  // Large repeating pattern compresses well
  Bytes input = MakeRepeatingPattern("A", 1'000'000);  // 1 MB of 'A'
  Bytes compressed, decompressed;

  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  // Expect substantial compression
  EXPECT_LT(compressed.size(),
            input.size() / 50);  // heuristic: should be far smaller
  ASSERT_EQ(DecompressSafe(compressed, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, CompressDecompress_RandomData_512KB) {
  // Random (hard to compress) binary data round-trip
  Bytes input = MakeRandom(512 * 1024);  // 512 KB
  Bytes compressed, decompressed;

  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  ASSERT_EQ(DecompressSafe(compressed, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, CompressDecompress_LargerBuffer_2MB) {
  // Exercises chunked inflate/deflate logic beyond small buffers
  Bytes input = MakeRandom(2 * 1024 * 1024);  // 2 MB
  Bytes compressed, decompressed;

  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);
  ASSERT_EQ(DecompressSafe(compressed, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}

TEST(ZlibTest, Decompress_CorruptedInput_FailsGracefully) {
  Bytes input = MakeRandom(256 * 1024);  // 256 KB
  Bytes compressed;
  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);

  // Corrupt the compressed stream
  Bytes corrupted = CorruptByFlipMiddleBit(compressed);

  Bytes output;
  LVCS_RC rc = DecompressSafe(corrupted, output);
  EXPECT_EQ(rc, RC_ERROR_DECOMPRESS);
}

TEST(ZlibTest, Decompress_TruncatedInput_FailsGracefully) {
  Bytes input = MakeRandom(128 * 1024);  // 128 KB
  Bytes compressed;
  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);

  // Truncate the last bytes of the compressed stream
  ASSERT_GT(compressed.size(), 10u);
  Bytes truncated = compressed.substr(0, compressed.size() - 10);

  Bytes output;
  LVCS_RC rc = DecompressSafe(truncated, output);
  EXPECT_EQ(rc, RC_ERROR_DECOMPRESS);
}

TEST(ZlibTest, Decompress_WithTrailingGarbage_StillSucceeds) {
  // Many inflate loops stop at Z_STREAM_END and ignore trailing bytes.
  // Your current implementation returns RC_OK at Z_STREAM_END; this verifies
  // that behavior.
  Bytes input = "abcabcabcabcabcabcabcabcabcabc";
  Bytes compressed;
  ASSERT_EQ(Zlib::compress(input, compressed), RC_OK);

  Bytes withGarbage = compressed + Bytes("XYZXYZ");

  Bytes decompressed;
  ASSERT_EQ(DecompressSafe(withGarbage, decompressed), RC_OK);
  EXPECT_EQ(decompressed, input);
}
