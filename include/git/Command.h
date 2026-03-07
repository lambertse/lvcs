#pragma once
#include <memory>

#include "git/Types.h"
namespace git {

class ICommand {
 public:
  virtual ~ICommand() = default;
  virtual GIT_RC execute() = 0;
  virtual GIT_RC parse(int argc, const char* argv[]) = 0;
};

using ICommandPtr = std::shared_ptr<ICommand>;

class InitCommand : public ICommand {
 public:
  InitCommand();
  ~InitCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class CloneCommand : public ICommand {
 public:
  CloneCommand();
  ~CloneCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
  std::string url_;
  std::string path_;
};

class StatusCommand : public ICommand {
 public:
  StatusCommand();
  ~StatusCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class AddCommand : public ICommand {
 public:
  AddCommand();
  ~AddCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class ResetCommand : public ICommand {
 public:
  ResetCommand();
  ~ResetCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class CommitCommand : public ICommand {
 public:
  CommitCommand();
  ~CommitCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class LogCommand : public ICommand {
 public:
  LogCommand();
  ~LogCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class DiffCommand : public ICommand {
 public:
  DiffCommand();
  ~DiffCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class BranchCommand : public ICommand {
 public:
  BranchCommand();
  ~BranchCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class CheckoutCommand : public ICommand {
 public:
  CheckoutCommand();
  ~CheckoutCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class MergeCommand : public ICommand {
 public:
  MergeCommand();
  ~MergeCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class RebaseCommand : public ICommand {
 public:
  RebaseCommand();
  ~RebaseCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class CherryPickCommand : public ICommand {
 public:
  CherryPickCommand();
  ~CherryPickCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class FetchCommand : public ICommand {
 public:
  FetchCommand();
  ~FetchCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class PullCommand : public ICommand {
 public:
  PullCommand();
  ~PullCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class PushCommand : public ICommand {
 public:
  PushCommand();
  ~PushCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class StashCommand : public ICommand {
 public:
  StashCommand();
  ~StashCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};

class CleanCommand : public ICommand {
 public:
  CleanCommand();
  ~CleanCommand() override;
  virtual GIT_RC execute() override;
  virtual GIT_RC parse(int argc, const char* arv[]) override;

 private:
};
}  // namespace git
