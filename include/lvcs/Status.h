#pragma once
#include <utility>

#include "lvcs/Blob.h"
#include "lvcs/Index.h"

namespace lvcs {

enum class StageFileStatus {
  ADDED,
  MODIFIED
};
class Status {
 public:
  Status();
  ~Status();

  void print();

 private:
  void init();

  Indexes buildIndexFromLastCommit() const;
  FileBlobMap buildWorkingFilesBlobHash() const;

  void collectStageFiles(const Indexes& lastCommitIndex,
                         const Indexes& currentIndex);
  void collectUnstagedFiles(const Indexes& lastCommitIndex,
                            const FileBlobMap& workingBlobHash);
  void collectUntrackedFiles(const Indexes& lastCommitIndex,
                             const Indexes& currentIndex,
                             const FileBlobMap& workingBlobHash);
  void collectDeletedFiles(const Indexes lastCommitIndex,
                           const Indexes& currentIndex);

 private:
  std::vector<std::pair<StageFileStatus, std::string>> stageFiles_;
  std::vector<std::string> unstagedFiles_;
  std::vector<std::string> untrackedFiles_;
  std::vector<std::string> deletedFiles_;
};

}  // namespace lvcs
