#include "lvcs/utils/FileUtil.h"

#include <exception>
#include <fstream>
#include <stack>

#include "lvcs/Define.h"
#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"

namespace lvcs::FileUtils {

LVCS_RC writeTextToFile(const fs::path& file_path, const std::string& content,
                        int mode) {
  try {
    std::ofstream ofs(file_path, mode);
    if (!ofs) {
      return RC_ERROR_FILE_WRITE_FAILED;
    }
    ofs.write(content.data(), content.size());
    return RC_OK;
  } catch (const std::exception& e) {
    LOG_ERROR("Failed to write to file %s: %s", file_path.string().c_str(),
              e.what());
    return RC_ERROR_FILE_WRITE_FAILED;
  }
}

LVCS_RC readTextFromFile(const fs::path& file_path, std::string& outContent,
                         int mode) {
  try {
    std::ifstream ifs(file_path, mode);
    if (!ifs) {
      return RC_ERROR_FILE_READ_FAILED;
    }

    outContent.assign((std::istreambuf_iterator<char>(ifs)),
                      std::istreambuf_iterator<char>());
    ifs.close();
    return RC_OK;
  } catch (const std::exception& e) {
    LOG_ERROR("Failed to read from file %s: %s", file_path.string().c_str(),
              e.what());
    return RC_ERROR_FILE_READ_FAILED;
  }
}

std::vector<fs::path> getAllFiles(const fs::path& dir,
                                  std::unordered_set<fs::path> ignoredPaths) {
  std::vector<fs::path> files;
  std::stack<fs::path> dirs;
  dirs.push(dir);
  do {
    auto currentDir = dirs.top();
    dirs.pop();
    for (const auto& entry : fs::directory_iterator(currentDir)) {
      auto relativePath = fs::relative(entry.path(), dir);
      if (ignoredPaths.find(relativePath) != ignoredPaths.end()) {
        continue;
      }
      if (entry.is_directory()) {
        dirs.push(entry.path());
      } else if (entry.is_regular_file()) {
        files.push_back(entry.path());
      }
    }
  } while (!dirs.empty());
  return files;
}

bool pathContainsDotLVCS(const fs::path& relativePath) {
  static int prefixLen = std::string(LVCS_PATH).length();
  return relativePath.string().substr(0, prefixLen) == LVCS_PATH;
}

}  // namespace lvcs::FileUtils
