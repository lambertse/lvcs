#include "lvcs/utils/Zlib.h"

#include <zlib.h>

#include <vector>

#include "lvcs/ReturnCode.h"

namespace lvcs {

LVCS_RC Zlib::compress(const Bytes& input, Bytes& output, int level) {
  uLong srcLen = static_cast<uLong>(input.size());
  uLongf destLen = compressBound(srcLen);

  output.resize(destLen);

  int ret =
      ::compress2(reinterpret_cast<Bytef*>(output.data()), &destLen,
                  reinterpret_cast<const Bytef*>(input.data()), srcLen, level);

  if (ret != Z_OK) {
    output.clear();
    return RC_ERROR_COMPRESS;
  }

  output.resize(destLen);
  return RC_OK;
}

LVCS_RC Zlib::decompress(const Bytes& input, Bytes& output) {
  z_stream strm{};
  int ret = ::inflateInit(&strm);
  if (ret != Z_OK) {
    return RC_ERROR_DECOMPRESS;
  }

  output.clear();
  const Bytef* next_in = reinterpret_cast<const Bytef*>(input.data());
  size_t remaining = input.size();

  std::vector<std::uint8_t> outChunk(64 * 1024);

  while (true) {
    if (strm.avail_in == 0 && remaining > 0) {
      const size_t feed = std::min(
          remaining, static_cast<size_t>(std::numeric_limits<uInt>::max()));
      strm.next_in = const_cast<Bytef*>(next_in);  // zlib API takes Bytef*
      strm.avail_in = static_cast<uInt>(feed);
      next_in += feed;
      remaining -= feed;
    }

    strm.next_out = reinterpret_cast<Bytef*>(outChunk.data());
    strm.avail_out = static_cast<uInt>(outChunk.size());

    ret = ::inflate(&strm, Z_NO_FLUSH);

    const size_t produced = outChunk.size() - strm.avail_out;
    if (produced > 0) {
      output.insert(output.end(), outChunk.data(), outChunk.data() + produced);
    }

    if (ret == Z_STREAM_END) {
      ::inflateEnd(&strm);
      return RC_OK;
    }

    if (ret == Z_OK) {
      if (strm.avail_out == outChunk.size() && strm.avail_in == 0 &&
          remaining == 0) {
        ::inflateEnd(&strm);
        return RC_ERROR_DECOMPRESS;
      }
      continue;
    }

    ::inflateEnd(&strm);
    return RC_ERROR_DECOMPRESS;
  }
}

}  // namespace lvcs
