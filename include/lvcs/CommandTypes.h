#pragma once

namespace lvcs {
enum class CommandType {
  // Getting started & config
  INIT,
  CLONE,
  CONFIG,
  // Staging & scnapshotting
  STATUS,
  ADD,
  RESET,
  RM,
  MV,
  // Commiting
  COMMIT,
  // Inspecting history
  LOG,
  SHOW,
  DIFF,
  // Branching & tags
  BRANCH,
  SWITCH,
  CHECKOUT,
  TAG,
  // Remote operations
  REMOTE,
  PUSH,
  PULL,
  FETCH,
  // Worktree, stash, clean
  WORKTREE,
  STASH,
  CLEAN,
};
}
