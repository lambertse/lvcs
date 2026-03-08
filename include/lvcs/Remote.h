#pragma once

namespace llvc {

class Remote {
 public:
  Remote(const std::string& url, const std::string& fetch);
  ~Remote() = default;

 private:
  std::string url_;
  std::string fetch_;
};

}  // namespace llvc
