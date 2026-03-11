#pragma once
#include <string>

#include "lvcs/Types.h"

namespace lvcs {

class Remote {
 public:
  Remote(const std::string& url, const std::string& fetch);
  ~Remote() = default;

  LVCS_RC setUrl(const std::string& url);
  LVCS_RC setFetch(const std::string& fetch);

  std::string getUrl() const;
  std::string getFetch() const;

 private:
  std::string url_;
  std::string fetch_;
};

}  // namespace lvcs
