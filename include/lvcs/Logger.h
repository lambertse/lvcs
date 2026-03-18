#pragma once
#include <cstdio>

// ANSI color codes
#define COLOR_RESET "\033[0m"
#define COLOR_INFO "\033[32m"     // Green
#define COLOR_DEBUG "\033[36m"    // Cyan
#define COLOR_ERROR "\033[31m"    // Red
#define COLOR_VERBOSE "\033[34m"  // Blue
#define COLOR_WARN "\033[33m"     // Yellow

// All log macros write to stderr so that stdout remains clean for program
// output (e.g. `lvcs _complete` candidates, `lvcs log` entries, etc.).
#define LOG_INFO(fmt, ...) \
  fprintf(stderr, COLOR_INFO COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_DEBUG(fmt, ...) \
  fprintf(stderr, COLOR_DEBUG COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_ERROR(fmt, ...) \
  fprintf(stderr, COLOR_ERROR COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_VERBOSE(fmt, ...) \
  fprintf(stderr, COLOR_VERBOSE COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_WARN(fmt, ...) \
  fprintf(stderr, COLOR_WARN fmt COLOR_RESET "\n", ##__VA_ARGS__)

#define LOG_RED(fmt, ...) \
  fprintf(stderr, COLOR_ERROR fmt COLOR_RESET "\n", ##__VA_ARGS__)

#define LOG_GREEN(fmt, ...) \
  fprintf(stderr, COLOR_INFO fmt COLOR_RESET "\n", ##__VA_ARGS__)

#define LOG_YELLOW(fmt, ...) \
  fprintf(stderr, COLOR_WARN fmt COLOR_RESET "\n", ##__VA_ARGS__)
