#include "lvcs/Date.h"

#include <ctime>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string>

namespace {

inline std::string format_tm(const std::tm* tm, const char* fmt) {
  std::ostringstream oss;
  oss.imbue(std::locale::classic());
  oss << std::put_time(tm, fmt);
  return oss.str();
}

inline std::string utc_offset_string(std::time_t when) {
#if defined(_WIN32)
  std::tm local_tm{};
  std::tm utc_tm{};
  localtime_s(&local_tm, &when);
  gmtime_s(&utc_tm, &when);
#else
  std::tm local_tm = *std::localtime(&when);
  std::tm utc_tm = *std::gmtime(&when);
#endif

  std::time_t local_tt = std::mktime(&local_tm);
  std::time_t utc_as_local_tt = std::mktime(&utc_tm);

  long offset_sec = static_cast<long>(std::difftime(local_tt, utc_as_local_tt));

  char sign = '+';
  if (offset_sec < 0) {
    sign = '-';
    offset_sec = -offset_sec;
  }
  int hours = static_cast<int>(offset_sec / 3600);
  int minutes = static_cast<int>((offset_sec % 3600) / 60);

  std::ostringstream oss;
  oss << "UTC" << sign << std::setw(2) << std::setfill('0') << hours << ":"
      << std::setw(2) << std::setfill('0') << minutes;
  return oss.str();
}

}  // namespace

namespace lvcs {

Date::Date(const std::string& day, const std::string& month,
           const std::string& year, const std::string& time,
           const std::string& weekday, const std::string& utc)
    : day(day),
      month(month),
      year(year),
      time(time),
      weekday(weekday),
      utc(utc) {}

Date Date::now() {
  const std::time_t t = std::time(nullptr);
  return fromTimeT(t);
}

Date Date::fromTimeT(std::time_t t) {
#if defined(_WIN32)
  std::tm lt{};
  localtime_s(&lt, &t);
#else
  std::tm lt = *std::localtime(&t);
#endif

  const std::string d = format_tm(&lt, "%d");         // day (01..31)
  const std::string mon = format_tm(&lt, "%b");       // month abbrev (Jan..Dec)
  const std::string yr = format_tm(&lt, "%Y");        // 4-digit year
  const std::string tm = format_tm(&lt, "%H:%M:%S");  // HH:MM:SS
  const std::string wd = format_tm(&lt, "%a");  // weekday abbrev (Sun..Sat)
  const std::string tz = utc_offset_string(t);  // UTC±HH:MM

  return Date(d, mon, yr, tm, wd, tz);
}

Date Date::fromString(const std::string& dateStr) {
  // Expected format (as produced by toString()):
  // "<weekday> <month> <day> <time> <year> <utc>"
  // Example: "Tue Mar 10 16:23:33 2026 UTC+07:00"
  std::istringstream iss(dateStr);
  std::string wd, mon, d, tm, yr, tz;
  if (iss >> wd >> mon >> d >> tm >> yr >> tz) {
    return Date(d, mon, yr, tm, wd, tz);
  }

  // If parsing failed, return a default-constructed Date (as per your stub).
  // Alternatively, you could throw std::invalid_argument.
  return Date();
}

std::string Date::toString() const {
  return weekday + " " + month + " " + day + " " + time + " " + year + " " +
         utc;
}

}  // namespace lvcs
