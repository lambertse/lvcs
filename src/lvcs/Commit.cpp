#include "lvcs/Commit.h"

#include <sstream>

#include "lvcs/Branch.h"
#include "lvcs/Config.h"
#include "lvcs/Index.h"
#include "lvcs/LVCSObject.h"
#include "lvcs/Logger.h"
#include "lvcs/PathDefinition.h"
#include "lvcs/ReturnCode.h"
#include "lvcs/Tree.h"
#include "lvcs/Types.h"
#include "lvcs/User.h"
#include "lvcs/utils/FileUtil.h"

namespace lvcs {

namespace constant {
static const std::string TREE = "tree ";
static const std::string PARENT = "parent ";
static const std::string AUTHOR = "author ";
static const std::string COMMITTER = "committer ";
}  // namespace constant
//
const static fs::path sHeadFile = PathDefinition::getInstance().headFile();
const static fs::path sHeadsDir = PathDefinition::getInstance().headsDir();

Commit Commit::createCommit(const std::string& title,
                            const std::string& message,
                            std::shared_ptr<User> author,
                            std::shared_ptr<User> committer) {
  return Commit(author, committer, title, message, {}, {});
}

LVCS_RC Commit::commit(CommitType type) {
  LVCS_RC rc = RC_OK;
  if (author_ == nullptr) {
    LOG_ERROR("Author information is missing, cannot commit");
    LOG_ERROR(
        "Please set user name and email in config using 'lvcs config "
        "--user.name <name> --user.email <email>'");
    return RC_ERROR_LOCAL_USER_NOT_EXISTS;
  }

  if (rc = init(type); RC_FAILURE(rc)) {
    LOG_ERROR("Failed to initialize commit object: %d", rc);
    return rc;
  }
  if (message_.empty()) {
    LOG_ERROR("Commit message cannot be empty");
    return RC_ERROR_COMMIT_EMPTY_MESSAGE;
  }
  if (isWorkingDirClean()) {
    LOG_INFO("Working directory is clean, nothing to commit");
    return RC_OK;
  }

  Bytes commitHash;
  if (RC_FAILURE(rc = __commit(commitHash))) {
    LOG_ERROR("Failed to create commit object: %d", rc);
    return rc;
  }

  LOG_INFO("Committed to branch %s with commit hash %s", branchName_.c_str(),
           commitHash.c_str());

  return RC_OK;
}

LVCS_RC Commit::init(CommitType type) {
  LVCS_RC rc = RC_OK;
  Bytes treeHash;
  Tree::createTreeFromIndex(treeHash);
  treeHash_ = std::move(treeHash);

  std::string currentBranch = Branch::getCurrentBranch();
  std::string currentCommitHash = Branch::getBranchCommit(currentBranch);
  if (type == CommitType::AMEND) {
    LVCSObject commitObj;
    if (RC_FAILURE(rc = LVCSObject::loadObject(currentCommitHash, commitObj))) {
      LOG_ERROR("Failed to load commit object %s: %d",
                currentCommitHash.c_str(), rc);
      return {};
    }
    Commit lastCommit = Commit::fromContent(commitObj.content());
    parentHashes_ = lastCommit.getParentHashes();

    // Destroy the last commit object since it will be replaced by the amended
    // commit
    if (RC_FAILURE(rc = LVCSObject::destroyObject(currentCommitHash))) {
      LOG_ERROR("Failed to destroy last commit object %s: %d",
                currentCommitHash.c_str(), rc);
      return rc;
    }

  } else {
    parentHashes_ = {currentCommitHash};
  }

  content_ = serializeCommit();
  return rc;
}

Bytes Commit::serializeCommit() const {
  std::ostringstream oss;
  if (!author_ || !committer_) {
    LOG_ERROR(
        "Author or committer information is missing, cannot serialize commit");
    return {};
  }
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

bool Commit::isWorkingDirClean() const {
  Indexes index;
  LVCS_RC rc = RC_OK;
  if (RC_FAILURE(rc = Index::loadIndex(index))) {
    LOG_ERROR("Failed to load index: %d", rc);
    return rc;
  }

  if (!parentHashes_.empty() && !parentHashes_[0].empty()) {
    LVCSObject parentObject;
    LVCSObject::loadObject(parentHashes_[0], parentObject);
    Commit parentCommitContent = Commit::fromContent(parentObject.content());
    if (treeHash_ == parentCommitContent.getTreeHash()) {
      LOG_ERROR("No changes to commit");
      return RC_OK;
    }
  }

  return index.empty();
}

LVCS_RC Commit::__commit(Bytes& outCommitHash) {
  LVCS_RC rc = RC_OK;
  Bytes commitHash;
  if (RC_FAILURE(rc = LVCSObject::saveObject(*this, commitHash))) {
    return rc;
  }

  Branch::setBranchCommit(branchName_, commitHash);
  // Index::saveIndex({});
  //
  outCommitHash = std::move(commitHash);
  return rc;
}

Commit::Commit(std::shared_ptr<User> author, std::shared_ptr<User> committer,
               const std::string& title, const std::string& message,
               const Bytes& treeHash, const std::vector<Bytes>& parentHashes,
               time_t timeStamp)
    : author_(author),
      committer_(committer),
      title_(title),
      message_(message),
      treeHash_(treeHash),
      parentHashes_(parentHashes),
      LVCSObject(LVCSObjectType::COMMIT, {}) {
  if (!author_) {
    Config config;
    author_ = config.getUser();
  }
  if (!committer_) {
    committer_ = author_;
  }
  timeStamp_ = timeStamp == 0 ? std::time(nullptr) : timeStamp;
  branchName_ = Branch::getCurrentBranch();
  content_ = serializeCommit();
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
