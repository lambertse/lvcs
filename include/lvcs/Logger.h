#pragma once
#include <cstdio>

// ANSI color codes
#define COLOR_RESET "\033[0m"
#define COLOR_INFO "\033[32m"     // Green
#define COLOR_DEBUG "\033[36m"    // Cyan
#define COLOR_ERROR "\033[31m"    // Red
#define COLOR_VERBOSE "\033[34m"  // Blue
#define COLOR_WARN "\033[33m"     // Yellow

namespace lvcs {

// Log levels in increasing verbosity order.
// Setting a level enables that level and everything below it.
//
//   NONE    — no output
//   ERROR   — errors only
//   WARN    — errors + warnings
//   INFO    — + info messages          (default)
//   VERBOSE — + verbose detail
//   DEBUG   — everything
enum class LogLevel {
  NONE    = 0,
  ERROR   = 1,
  WARN    = 2,
  INFO    = 3,
  VERBOSE = 4,
  DEBUG   = 5,
};

class Logger {
 public:
  // Set the active log level. Only messages at or below this level are printed.
  static void setLevel(LogLevel level);
  static LogLevel getLevel();

 private:
  static LogLevel level_;
};

}  // namespace lvcs

// ── Log macros ───────────────────────────────────────────────────────────────
// All output goes to stderr so stdout stays clean for program data.
// Each macro is a no-op when the active level is below its own level.

#define LOG_ERROR(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::ERROR) \
    fprintf(stderr, COLOR_ERROR COLOR_RESET fmt "\n", ##__VA_ARGS__); } while(0)

#define LOG_WARN(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::WARN) \
    fprintf(stderr, COLOR_WARN fmt COLOR_RESET "\n", ##__VA_ARGS__); } while(0)

#define LOG_INFO(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::INFO) \
    fprintf(stderr, COLOR_INFO COLOR_RESET fmt "\n", ##__VA_ARGS__); } while(0)

#define LOG_VERBOSE(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::VERBOSE) \
    fprintf(stderr, COLOR_VERBOSE COLOR_RESET fmt "\n", ##__VA_ARGS__); } while(0)

#define LOG_DEBUG(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::DEBUG) \
    fprintf(stderr, COLOR_DEBUG COLOR_RESET fmt "\n", ##__VA_ARGS__); } while(0)

// Coloured aliases (same level as their semantic counterparts)
#define LOG_RED(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::ERROR) \
    fprintf(stderr, COLOR_ERROR fmt COLOR_RESET "\n", ##__VA_ARGS__); } while(0)

#define LOG_GREEN(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::INFO) \
    fprintf(stderr, COLOR_INFO fmt COLOR_RESET "\n", ##__VA_ARGS__); } while(0)

#define LOG_YELLOW(fmt, ...) \
  do { if (lvcs::Logger::getLevel() >= lvcs::LogLevel::WARN) \
    fprintf(stderr, COLOR_WARN fmt COLOR_RESET "\n", ##__VA_ARGS__); } while(0)
