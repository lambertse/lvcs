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
  Commit(std::shared_ptr<User> author, std::shared_ptr<User> committer,
         const std::string& title, const std::string& message,
         const Bytes& treeHash, const std::vector<Bytes>& parentHashes,
         time_t timeStamp = 0);
  ~Commit() = default;

  static Commit fromContent(const Bytes& content);
  // Getter:
 public:
  std::shared_ptr<User> getAuthor() const;
  std::shared_ptr<User> getCommitter() const;
  std::string getTitle() const;
  std::string getMessage() const;
  Bytes getTreeHash() const;
  std::vector<Bytes> getParentHashes() const;
  time_t getTimeStamp() const;

  /*  private: */
  Bytes serializeCommit() const;

 private:
  std::shared_ptr<User> author_;
  std::shared_ptr<User> committer_;
  std::string title_;
  std::string message_;
  Bytes treeHash_;
  std::vector<Bytes> parentHashes_;
  time_t timeStamp_;
};

}  // namespace lvcs
