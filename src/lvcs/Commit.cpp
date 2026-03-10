#include "lvcs/Commit.h"

#include "lvcs/User.h"

namespace lvcs {

Commit::Commit(std::shared_ptr<User> user, const std::string& title,
               const std::string& description)
    : author_(user), title_(title), description_(description) {}

void Commit::setAuthor(std::shared_ptr<User> user) { author_ = user; }
std::shared_ptr<User> Commit::getAuthor() const { return author_; }

void Commit::setTitle(const std::string& title) { title_ = title; }
std::string Commit::getTitle() const { return title_; }

void Commit::setDescription(const std::string& description) {
  description_ = description;
}
std::string Commit::getDescription() const { return description_; }

void Commit::setHash(const Bytes& hash) { hash_ = hash; }
Bytes Commit::getHash() const { return hash_; }

Commit Commit::createCommit(std::shared_ptr<User> user,
                            const std::string& title,
                            const std::string& description) {
  // TBD
}

}  // namespace lvcs
