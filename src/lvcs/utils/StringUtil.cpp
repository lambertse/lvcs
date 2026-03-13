#include "lvcs/utils/StringUtil.h"

namespace lvcs {

std::vector<std::string> StringUtil::split(const std::string& s,
                                           char delimiter) {
  std::vector<std::string> tokens;
  std::string token;
  for (char c : s) {
    if (c == delimiter) {
      if (!token.empty()) {
        tokens.push_back(token);
        token.clear();
      }
    } else {
      token += c;
    }
  }
  if (!token.empty()) {
    tokens.push_back(token);
  }
  return tokens;
}

}  // namespace lvcs
