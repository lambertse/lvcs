#include "git/Logger.h"
#include "git/utils/FileSystem.h"
#include <filesystem>

int main(int argc, char* argv[]) {
  LOG_INFO("This is an info message.");
  LOG_DEBUG("This is a debug message.");
  LOG_ERROR("This is an error message.");

  fs::exists("test.txt") ? LOG_INFO("File exists.") : LOG_ERROR("File does not exist.");
  return 0;
}
