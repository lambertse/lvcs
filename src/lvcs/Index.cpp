#include "lvcs/Index.h"

#include <nlohmann/json.hpp>

#include "lvcs/FileSystem.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Tree.h"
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

LVCS_RC Index::createIndexFromTree(const std::string& treeHash,
                                   Indexes& outIndex,
                                   const std::string& prefix) {
  outIndex.clear();
  LVCS_RC rc = RC_OK;
  LVCSObject treeObj;
  if (RC_FAILURE(rc = LVCSObject::loadObject(treeHash, treeObj))) {
    return RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND;
  }
  Tree tree;
  if (RC_FAILURE(rc = Tree::fromContent(treeObj.content(), tree))) {
    return RC_ERROR_TREE_DESERIALIZE_FAILED;
  }

  for (const auto& entry : tree.getEntries()) {
    auto fullpath = prefix + entry.name;
    if (entry.mode == TreeEntry::Mode::FILE) {
      outIndex[fullpath] = entry.objHash;
    } else if (entry.mode == TreeEntry::Mode::DIRECTORY) {
      Indexes subtreeIndex;
      if (RC_FAILURE(rc = createIndexFromTree(entry.objHash, subtreeIndex,
                                              fullpath + "/"))) {
        LOG_ERROR("Failed to create index from subtree %s: %d",
                  fullpath.c_str(), rc);
        return rc;
      }
      outIndex.insert(subtreeIndex.begin(), subtreeIndex.end());
    } else {
      LOG_ERROR("Unknown tree entry mode for %s: %d", fullpath.c_str(),
                static_cast<int>(entry.mode));
      return RC_ERROR_TREE_DESERIALIZE_FAILED;
    }
  }
  return rc;
}

}  // namespace lvcs
