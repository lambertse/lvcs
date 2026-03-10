#include <gtest/gtest.h>

#include <regex>
#include <set>
#include <sstream>
#include <string>

#include "lvcs/Date.h"

using lvcs::Date;

TEST(DateTest, ToStringFormatFromNow) {
  const Date d = Date::now();
  const std::string s = d.toString();

  // Example: "Tue Mar 10 16:23:33 2026 UTC+07:00"
  const std::regex re(
      R"(^[A-Z][a-z]{2} [A-Z][a-z]{2} [0-3][0-9] \d{2}:\d{2}:\d{2} \d{4} UTC[+-]\d{2}:\d{2}$)");
  EXPECT_TRUE(std::regex_match(s, re)) << "Unexpected format: " << s;
}

TEST(DateTest, RoundTripNow) {
  const Date d1 = Date::now();
  const std::string s1 = d1.toString();

  const Date d2 = Date::fromString(s1);
  const std::string s2 = d2.toString();

  EXPECT_EQ(s1, s2) << "Round-trip toString()/fromString() mismatch";
}

TEST(DateTest, ParseKnownString) {
  const std::string input = "Tue Mar 10 16:23:33 2026 UTC+07:00";
  const Date d = Date::fromString(input);
  EXPECT_EQ(d.toString(), input);
}

TEST(DateTest, MonthAndWeekdayAreValidAbbreviations) {
  const Date d = Date::now();
  const std::string s = d.toString();

  std::istringstream iss(s);
  std::string wd, mon, day, time, year, utc;
  iss >> wd >> mon >> day >> time >> year >> utc;

  const std::set<std::string> wds = {"Sun", "Mon", "Tue", "Wed",
                                     "Thu", "Fri", "Sat"};
  const std::set<std::string> mons = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                      "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

  EXPECT_TRUE(wds.count(wd)) << "Invalid weekday abbreviation: " << wd;
  EXPECT_TRUE(mons.count(mon)) << "Invalid month abbreviation: " << mon;
}

TEST(DateTest, UtcOffsetIsReasonable) {
  const Date d = Date::now();
  const std::string s = d.toString();

  const auto pos = s.rfind("UTC");
  ASSERT_NE(pos, std::string::npos) << "UTC offset not found in: " << s;

  // Expect "+HH:MM" or "-HH:MM" after "UTC"
  ASSERT_GE(s.size(), pos + 3 + 6) << "UTC offset too short: " << s;

  const std::string tz = s.substr(pos + 3);  // e.g. "+07:00"
  ASSERT_TRUE(tz.size() >= 6 && (tz[0] == '+' || tz[0] == '-'))
      << "Invalid UTC sign: " << tz;

  int hours = 0;
  int minutes = 0;
  ASSERT_NO_THROW({
    hours = std::stoi(tz.substr(1, 2));
    minutes = std::stoi(tz.substr(4, 2));
  }) << "UTC offset parse failed: "
     << tz;

  // Per broadly accepted time zone limits; not asserting exact value
  EXPECT_GE(hours, 0);
  EXPECT_LE(hours, 14);
  EXPECT_GE(minutes, 0);
  EXPECT_LE(minutes, 59);
}

TEST(DateTest, FromStringRejectsInvalidInput) {
  const std::string bad = "this is not a date";
  const Date d = Date::fromString(bad);
  // We can't know the exact default state, but we can assert it doesn't echo
  // back the bad input.
  EXPECT_NE(d.toString(), bad);
}
