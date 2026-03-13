#include "lvcs/Commit.h"

#include <sstream>

#include "lvcs/User.h"

namespace lvcs {

namespace constant {
static const std::string TREE = "tree ";
static const std::string PARENT = "parent ";
static const std::string AUTHOR = "author ";
static const std::string COMMITTER = "committer ";
}  // namespace constant

Commit::Commit(std::shared_ptr<User> author, std::shared_ptr<User> committer,
               const std::string& title, const std::string& message,
               const Bytes& treeHash, const std::vector<Bytes>& parentHashes,
               time_t timeStamp)
    : author_(std::move(author)),
      committer_(std::move(committer)),
      title_(title),
      message_(message),
      treeHash_(treeHash),
      parentHashes_(parentHashes) {
  timeStamp_ = timeStamp == 0 ? std::time(nullptr) : timeStamp;
  content_ = serializeCommit();
}

Bytes Commit::serializeCommit() const {
  std::ostringstream oss;
  oss << constant::TREE << treeHash_ << "\n";
  for (const auto& parentHash : parentHashes_) {
    oss << constant::PARENT << parentHash << "\n";
  }
  oss << constant::AUTHOR << author_->getName() << " <" << author_->getEmail()
      << "> " << timeStamp_ << "\n";
  oss << constant::COMMITTER << committer_->getName() << " <"
      << committer_->getEmail() << "> " << timeStamp_ << "\n";
  oss << "\n";
  oss << title_ << "\n\n";
  oss << message_ << "\n";
  return oss.str();
}

Commit Commit::fromContent(const Bytes& content) {
  std::shared_ptr<User> author;
  std::shared_ptr<User> committer;
  std::vector<Bytes> parentHashes;
  std::string title;
  std::string message;
  Bytes treeHash;
  std::istringstream iss(content);

  std::vector<std::string> lines;

  for (std::string line; std::getline(iss, line);) {
    lines.push_back(line);
  }
  int idx = 0;
  for (; idx < lines.size(); ++idx) {
    const auto& line = lines[idx];
    if (line.rfind(constant::TREE, 0) == 0) {
      treeHash = line.substr(constant::TREE.size());
    } else if (line.rfind(constant::PARENT, 0) == 0) {
      parentHashes.push_back(line.substr(constant::PARENT.size()));
    } else if (line.rfind(constant::AUTHOR, 0) == 0) {
      auto authorInfo = line.substr(constant::AUTHOR.size());
      auto nameEndPos = authorInfo.find(" <");
      auto emailStartPos = nameEndPos + 2;
      auto emailEndPos = authorInfo.find(">", emailStartPos);
      auto timeStampStartPos = emailEndPos + 2;

      std::string name = authorInfo.substr(0, nameEndPos);
      std::string email =
          authorInfo.substr(emailStartPos, emailEndPos - emailStartPos);
      time_t timeStamp = std::stoll(authorInfo.substr(timeStampStartPos));

      author = std::make_shared<User>(name, email);
    } else if (line.rfind(constant::COMMITTER, 0) == 0) {
      auto committerInfo = line.substr(constant::COMMITTER.size());
      auto nameEndPos = committerInfo.find(" <");
      auto emailStartPos = nameEndPos + 2;
      auto emailEndPos = committerInfo.find(">", emailStartPos);
      auto timeStampStartPos = emailEndPos + 2;

      std::string name = committerInfo.substr(0, nameEndPos);
      std::string email =
          committerInfo.substr(emailStartPos, emailEndPos - emailStartPos);
      time_t timeStamp = std::stoll(committerInfo.substr(timeStampStartPos));

      committer = std::make_shared<User>(name, email);
    } else if (line.empty()) {
      idx++;
      break;
    }
  }
  if (idx < lines.size()) {
    title = lines[idx++];
  }
  ++idx;
  std::ostringstream messageOss;
  for (; idx < lines.size(); ++idx) {
    messageOss << lines[idx] << "\n";
  }
  std::string messageStr = messageOss.str();
  if (!messageStr.empty() && messageStr.back() == '\n') {
    messageStr.pop_back();
  }
  return Commit(author, committer, title, messageStr, treeHash, parentHashes);
}

// Getter:
std::shared_ptr<User> Commit::getAuthor() const { return author_; }

std::shared_ptr<User> Commit::getCommitter() const { return committer_; }

std::string Commit::getTitle() const { return title_; }

std::string Commit::getMessage() const { return message_; }

Bytes Commit::getTreeHash() const { return treeHash_; }

std::vector<Bytes> Commit::getParentHashes() const { return parentHashes_; }

time_t Commit::getTimeStamp() const { return timeStamp_; }

}  // namespace lvcs
