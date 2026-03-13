#include "lvcs/PathDefinition.h"

#include "lvcs/Define.h"

namespace lvcs {

PathDefinition& PathDefinition::getInstance() {
  static PathDefinition instance(LVCS_PATH, LVCS_OBJECTS_PATH, LVCS_REFS_PATH,
                                 LVCS_HEADS_PATH, LVCS_HEAD_PATH,
                                 LVCS_INDEX_PATH);
  return instance;
}
PathDefinition::PathDefinition(fs::path lvcsDir, fs::path objectsDir,
                               fs::path refsDir, fs::path headsDir,
                               fs::path headFile, fs::path indexFile)
    : lvcsDir_(std::move(lvcsDir)),
      objectsDir_(std::move(objectsDir)),
      refsDir_(std::move(refsDir)),
      headsDir_(std::move(headsDir)),
      headFile_(std::move(headFile)),
      indexFile_(std::move(indexFile)) {
  cwd_ = fs::current_path();
}

PathDefinition::~PathDefinition() = default;

fs::path PathDefinition::workingDir() const { return cwd_; }
fs::path PathDefinition::LVCSDir() const { return lvcsDir_; }
fs::path PathDefinition::objectsDir() const { return objectsDir_; }
fs::path PathDefinition::refsDir() const { return refsDir_; }
fs::path PathDefinition::headsDir() const { return headsDir_; }
fs::path PathDefinition::headFile() const { return headFile_; }
fs::path PathDefinition::indexFile() const { return indexFile_; }

}  // namespace lvcs
