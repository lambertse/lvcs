#pragma once

#include <memory>

#include "lvcs/Types.h"
namespace lvcs {

class User;
class Commit {
 public:
  Commit(std::shared_ptr<User> user, const std::string& title,
         const std::string& description);
  ~Commit() = default;

  void setAuthor(std::shared_ptr<User> user);
  std::shared_ptr<User> getAuthor() const;

  void setTitle(const std::string& title);
  std::string getTitle() const;

  void setDescription(const std::string& description);
  std::string getDescription() const;

  void setHash(const Bytes& hash);
  Bytes getHash() const; 

  static Commit createCommit(std::shared_ptr<User> user,
                             const std::string& title,
                             const std::string& description);

 private:
  std::shared_ptr<class User> author_;
  std::string title_;
  std::string description_;
  Bytes hash_;
};

}  // namespace lvcs
