#pragma once
#include <unordered_set>

#include "lvcs/FileSystem.h"
#include "lvcs/Types.h"

namespace lvcs::FileUtils {
LVCS_RC writeTextToFile(const fs::path& file_path, const std::string& content,
                        int mode = std::ios::out | std::ios::binary |
                                   std::ios::trunc);
LVCS_RC readTextFromFile(const fs::path& file_path, std::string& outContent,
                         int mode = std::ios::in | std::ios::binary);
std::vector<fs::path> getAllFiles(
    const fs::path& dir, std::unordered_set<fs::path> ignoredPaths = {});
bool pathContainsDotLVCS(const fs::path& relativePath);
}  // namespace lvcs::FileUtils
