#pragma once
#include <string>

namespace lvcs {
class Date {
 public:
  Date() = default;
  Date(const std::string& day, const std::string& month,
       const std::string& year, const std::string& time,
       const std::string& weekday, const std::string& utc);
  ~Date() = default;

  static Date now();
  static Date fromTimeT(std::time_t t);
  static Date fromString(const std::string& dateStr);
  std::string toString() const;

 private:
  std::string day;
  std::string month;
  std::string year;
  std::string time;
  std::string weekday;
  std::string utc;
};
}  // namespace lvcs
