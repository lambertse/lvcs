#pragma once
#include <string>

#include "lvcs/Types.h"

namespace lvcs {

class Remote {
 public:
  Remote(const std::string& name = "origin", const std::string& url = "");
  ~Remote() = default;

  LVCS_RC setUrl(const std::string& url);

  std::string getUrl() const;
  std::string getFetch() const;
  std::string getName() const;

 private:
  std::string name_;
  std::string url_;
  std::string fetch_;
};

}  // namespace lvcs
