#pragma once
#include <string>
#include <vector>

namespace lvcs {
class StringUtil {
 public:
  static std::vector<std::string> split(const std::string& s, char delimiter);
};
}  // namespace lvcs
