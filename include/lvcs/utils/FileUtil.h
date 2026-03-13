#pragma once
#include "lvcs/FileSystem.h"
#include "lvcs/Types.h"

namespace lvcs::FileUtils {
LVCS_RC writeTextToFile(const fs::path& file_path, const std::string& content);
LVCS_RC readTextFromFile(const fs::path& file_path, std::string& outContent);
}  // namespace lvcs::FileUtils
