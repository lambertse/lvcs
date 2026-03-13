#include "lvcs/utils/FileUtil.h"

#include <exception>
#include <fstream>

#include "lvcs/Logger.h"
#include "lvcs/ReturnCode.h"

namespace lvcs::FileUtils {

LVCS_RC writeTextToFile(const fs::path& file_path, const std::string& content) {
  try {
    std::ofstream ofs(file_path);
    if (!ofs) {
      return RC_ERROR_FILE_WRITE_FAILED;
    }
    ofs << content;
    ofs.close();
    return RC_OK;
  } catch (const std::exception& e) {
    LOG_ERROR("Failed to write to file %s: %s", file_path.string().c_str(),
              e.what());
    return RC_ERROR_FILE_WRITE_FAILED;
  }
}

LVCS_RC readTextFromFile(const fs::path& file_path, std::string& outContent) {
  try {
    std::ifstream ifs(file_path);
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

}  // namespace lvcs::FileUtils
