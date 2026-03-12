#include "lvcs/Remote.h"

#include "lvcs/ReturnCode.h"

namespace lvcs {

Remote::Remote(const std::string& name, const std::string& url)
    : name_(name), url_(url) {
  fetch_ = "+refs/heads/*:refs/remotes/origin/*";  // Default fetch refspec
}

LVCS_RC Remote::setUrl(const std::string& url) {
  url_ = url;
  return RC_OK;
}

std::string Remote::getUrl() const { return url_; }

std::string Remote::getFetch() const { return fetch_; }

std::string Remote::getName() const { return name_; }

}  // namespace lvcs
