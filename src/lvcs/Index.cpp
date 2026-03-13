#include "lvcs/Index.h"

#include <nlohmann/json.hpp>

#include "lvcs/FileSystem.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {

const static fs::path sIndexFile = PathDefinition::getInstance().indexFile();

Index::Index() {}

LVCS_RC Index::saveIndex(const Indexes& index) {
  nlohmann::json jIndex = nlohmann::json::object();
  for (const auto& [filename, hash] : index) {
    jIndex[filename] = hash;
  }
  return FileUtils::writeTextToFile(sIndexFile, jIndex.dump());
}

LVCS_RC Index::loadIndex(Indexes& outIndex) {
  std::string indexContent;
  if (LVCS_RC rc;
      RC_FAILURE(rc = FileUtils::readTextFromFile(sIndexFile, indexContent))) {
    return rc;
  }
  nlohmann::json jIndex = nlohmann::json::parse(indexContent);
  for (auto it = jIndex.begin(); it != jIndex.end(); ++it) {
    outIndex[it.key()] = it.value();
  }
  return RC_OK;
}

}  // namespace lvcs
