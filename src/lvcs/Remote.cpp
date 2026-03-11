#include "lvcs/Remote.h"

#include "lvcs/ReturnCode.h"

namespace lvcs {

Remote::Remote(const std::string& url, const std::string& fetch)
    : url_(url), fetch_(fetch) {}

LVCS_RC Remote::setUrl(const std::string& url) {
  url_ = url;
  return RC_OK;
}

LVCS_RC Remote::setFetch(const std::string& fetch) {
  fetch_ = fetch;
  return RC_OK;
}

std::string Remote::getUrl() const { return url_; }

std::string Remote::getFetch() const { return fetch_; }

}  // namespace lvcs
