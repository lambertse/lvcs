#pragma once
#include <memory>

#include "lvcs/Types.h"
namespace lvcs {

class ICommand {
 public:
  virtual ~ICommand() = default;
  virtual LVCS_RC execute() = 0;
  virtual LVCS_RC parse(int argc, const char* argv[]) = 0;
};

using ICommandPtr = std::shared_ptr<ICommand>;

class InitCommand : public ICommand {
 public:
  InitCommand();
  ~InitCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CloneCommand : public ICommand {
 public:
  CloneCommand();
  ~CloneCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
  std::string url_;
  std::string path_;
};

class StatusCommand : public ICommand {
 public:
  StatusCommand();
  ~StatusCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class AddCommand : public ICommand {
 public:
  AddCommand();
  ~AddCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class ResetCommand : public ICommand {
 public:
  ResetCommand();
  ~ResetCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CommitCommand : public ICommand {
 public:
  CommitCommand();
  ~CommitCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class LogCommand : public ICommand {
 public:
  LogCommand();
  ~LogCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class DiffCommand : public ICommand {
 public:
  DiffCommand();
  ~DiffCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class BranchCommand : public ICommand {
 public:
  BranchCommand();
  ~BranchCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CheckoutCommand : public ICommand {
 public:
  CheckoutCommand();
  ~CheckoutCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class MergeCommand : public ICommand {
 public:
  MergeCommand();
  ~MergeCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class RebaseCommand : public ICommand {
 public:
  RebaseCommand();
  ~RebaseCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CherryPickCommand : public ICommand {
 public:
  CherryPickCommand();
  ~CherryPickCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class FetchCommand : public ICommand {
 public:
  FetchCommand();
  ~FetchCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class PullCommand : public ICommand {
 public:
  PullCommand();
  ~PullCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class PushCommand : public ICommand {
 public:
  PushCommand();
  ~PushCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class StashCommand : public ICommand {
 public:
  StashCommand();
  ~StashCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CleanCommand : public ICommand {
 public:
  CleanCommand();
  ~CleanCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};
}  // namespace lvcs
