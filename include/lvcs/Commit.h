#pragma once

#include <ctime>
#include <memory>
#include <vector>

#include "lvcs/LVCSObject.h"
#include "lvcs/Types.h"
namespace lvcs {

class User;
class Commit : public LVCSObject {
 public:
  ~Commit() = default;

  static Commit createCommit(const std::string& title,
                             const std::string& message,
                             std::shared_ptr<User> author = nullptr,
                             std::shared_ptr<User> committer = nullptr);
  static Commit fromContent(const Bytes& content);

  enum class CommitType { NORMAL, AMEND };
  LVCS_RC commit(CommitType type = CommitType::NORMAL);

  // Getters
  std::shared_ptr<User> getAuthor() const;
  std::shared_ptr<User> getCommitter() const;
  std::string getTitle() const;
  std::string getMessage() const;
  Bytes getTreeHash() const;
  std::vector<Bytes> getParentHashes() const;
  time_t getTimeStamp() const;
  //
 private:
  Commit(std::shared_ptr<User> author, std::shared_ptr<User> committer,
         const std::string& title, const std::string& message,
         const Bytes& treeHash, const std::vector<Bytes>& parentHashes,
         time_t timeStamp = 0);

  LVCS_RC init(CommitType type = CommitType::NORMAL);
  Bytes serializeCommit() const;
  bool isWorkingDirClean() const;
  LVCS_RC __commit(Bytes& outCommitHash);

 private:
  std::shared_ptr<User> author_;
  std::shared_ptr<User> committer_;
  std::string title_;
  std::string message_;
  Bytes treeHash_;
  std::vector<Bytes> parentHashes_;
  time_t timeStamp_;

  std::string branchName_;
};

}  // namespace lvcs
