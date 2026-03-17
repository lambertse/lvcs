#pragma once
#include <unordered_set>

#include "lvcs/FileSystem.h"

namespace lvcs {

class PathDefinition {
 public:
  static PathDefinition& getInstance();

  PathDefinition(const PathDefinition&) = delete;
  PathDefinition& operator=(const PathDefinition&) = delete;
  PathDefinition(PathDefinition&&) = delete;
  PathDefinition& operator=(PathDefinition&&) = delete;

  fs::path workingDir() const;
  fs::path LVCSDir() const;
  fs::path objectsDir() const;
  fs::path refsDir() const;
  fs::path headsDir() const;
  fs::path headFile() const;
  fs::path indexFile() const;
  fs::path commitEditMsgFile() const;
  std::unordered_set<fs::path> ignoredPaths() const;

 private:
  PathDefinition(fs::path lvcsDir, fs::path objectsDir, fs::path refsDir,
                 fs::path headsDir, fs::path headFile, fs::path indexFile,
                 fs::path commitEditMsgFile, fs::path ignoreFile);
  ~PathDefinition();

 private:
  fs::path cwd_;
  fs::path lvcsDir_;
  fs::path objectsDir_;
  fs::path refsDir_;
  fs::path headsDir_;
  fs::path headFile_;
  fs::path indexFile_;
  fs::path commitEditMsgFile_;
  fs::path ignoreFile_;
};

}  // namespace lvcs
