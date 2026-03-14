#pragma once
#include <cstdio>

// ANSI color codes
#define COLOR_RESET "\033[0m"
#define COLOR_INFO "\033[32m"     // Green
#define COLOR_DEBUG "\033[36m"    // Cyan
#define COLOR_ERROR "\033[31m"    // Red
#define COLOR_VERBOSE "\033[34m"  // Blue
#define COLOR_WARN "\033[33m"     // Yellow

// Log macros
#define LOG_INFO(fmt, ...) \
  printf(COLOR_INFO "[INFO] " COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_DEBUG(fmt, ...) \
  printf(COLOR_DEBUG "[DEBUG] " COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_ERROR(fmt, ...) \
  fprintf(stderr, COLOR_ERROR "[ERROR] " COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_VERBOSE(fmt, ...) \
  printf(COLOR_VERBOSE "[VERBOSE] " COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_WARN(fmt, ...) \
  printf(COLOR_WARN "[WARN] " COLOR_RESET fmt "\n", ##__VA_ARGS__)

#define LOG_RED(fmt, ...) \
  printf(COLOR_ERROR fmt COLOR_RESET "\n", ##__VA_ARGS__)

#define LOG_GREEN(fmt, ...) \
  printf(COLOR_INFO fmt COLOR_RESET "\n", ##__VA_ARGS__)

#define LOG_YELLOW(fmt, ...) \
  printf(COLOR_WARN fmt COLOR_RESET "\n", ##__VA_ARGS__)
