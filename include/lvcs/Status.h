#pragma once
#include <utility>

#include "lvcs/Blob.h"
#include "lvcs/Index.h"

namespace lvcs {

enum class StageFileStatus { ADDED, MODIFIED };
class Status {
 public:
  Status();
  ~Status();

  void print();
  static Indexes buildIndexFromLastCommit();
  static FileBlobMap buildWorkingFilesBlobHash();

 private:
  void init();

  void collectStageFiles(const Indexes& lastCommitIndex,
                         const Indexes& currentIndex);
  void collectUnstagedFiles(const Indexes& lastCommitIndex,
                            const Indexes& currentIndex,
                            const FileBlobMap& workingBlobHash);
  void collectUntrackedFiles(const Indexes& lastCommitIndex,
                             const Indexes& currentIndex,
                             const FileBlobMap& workingBlobHash);
  void collectDeletedFiles(const Indexes& lastCommitIndex,
                           const FileBlobMap& workingBlobHash);

 private:
  std::vector<std::pair<StageFileStatus, std::string>> stageFiles_;
  std::vector<std::string> unstagedFiles_;
  std::vector<std::string> untrackedFiles_;
  std::vector<std::string> deletedFiles_;
};

}  // namespace lvcs
