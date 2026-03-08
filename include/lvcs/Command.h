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

class LVCSCommand : public ICommand {
 public:
  LVCSCommand() = default;
  ~LVCSCommand() override = default;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* argv[]) override;

 protected:
  std::string helpString_;
};

using ICommandPtr = std::shared_ptr<ICommand>;

class InitCommand : public LVCSCommand {
 public:
  InitCommand();
  ~InitCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CloneCommand : public LVCSCommand {
 public:
  CloneCommand();
  ~CloneCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
  std::string url_;
  std::string path_;
};

class StatusCommand : public LVCSCommand {
 public:
  StatusCommand();
  ~StatusCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class AddCommand : public LVCSCommand {
 public:
  AddCommand();
  ~AddCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class ResetCommand : public LVCSCommand {
 public:
  ResetCommand();
  ~ResetCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CommitCommand : public LVCSCommand {
 public:
  CommitCommand();
  ~CommitCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class LogCommand : public LVCSCommand {
 public:
  LogCommand();
  ~LogCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class DiffCommand : public LVCSCommand {
 public:
  DiffCommand();
  ~DiffCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class BranchCommand : public LVCSCommand {
 public:
  BranchCommand();
  ~BranchCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CheckoutCommand : public LVCSCommand {
 public:
  CheckoutCommand();
  ~CheckoutCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class MergeCommand : public LVCSCommand {
 public:
  MergeCommand();
  ~MergeCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class RebaseCommand : public LVCSCommand {
 public:
  RebaseCommand();
  ~RebaseCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CherryPickCommand : public LVCSCommand {
 public:
  CherryPickCommand();
  ~CherryPickCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class FetchCommand : public LVCSCommand {
 public:
  FetchCommand();
  ~FetchCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class PullCommand : public LVCSCommand {
 public:
  PullCommand();
  ~PullCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class PushCommand : public LVCSCommand {
 public:
  PushCommand();
  ~PushCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class StashCommand : public LVCSCommand {
 public:
  StashCommand();
  ~StashCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class CleanCommand : public LVCSCommand {
 public:
  CleanCommand();
  ~CleanCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

 private:
};

class ConfigCommand : public LVCSCommand {
 public:
  ConfigCommand();
  ~ConfigCommand() override;
  virtual LVCS_RC execute() override;
  virtual LVCS_RC parse(int argc, const char* arv[]) override;

  enum class Mode { Local, Global };

 private:
  Mode mode_;
  std::shared_ptr<class Config> config_;
};
}  // namespace lvcs
