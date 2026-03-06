# Build Own Git


# Git Commands – Checklist

## Getting Started & Configuration
- [] `git init`
  - [ ] `--initial-branch <name>`
  - [ ] `--bare`
- [ ] `git clone <url>`
  - [ ] `<url> <dir>`
  - [ ] `--branch <name>`
  - [ ] `--depth <n>`
  - [ ] `--single-branch`
  - [ ] `--recurse-submodules`

## Staging & Snapshots
- [ ] `git status`
  - [ ] `-s`
  - [ ] `-b`
- [ ] `git add`
  - [ ] `<pathspec>`
  - [ ] `-A`
  - [ ] `-p`
  - [ ] `-N`
- [ ] `git reset`
  - [ ] `--soft <commit>`
  - [ ] `--mixed <commit>`
  - [ ] `--hard <commit>`
  - [ ] `<pathspec>`
- [ ] `git rm`
  - [ ] `<pathspec>`
  - [ ] `--cached`
  - [ ] `-r`
- [ ] `git mv <src> <dst>`

## Committing
- [ ] `git commit`
  - [ ] `-m "<message>"`
  - [ ] `-a`
  - [ ] `--amend`
  - [ ] `--no-edit`
  - [ ] `--fixup=<commit>`
  - [ ] `--squash=<commit>`

## Inspecting History
- [ ] `git log`
  - [ ] `--oneline`
  - [ ] `--graph`
  - [ ] `--decorate`
  - [ ] `--stat`
  - [ ] `-p`
  - [ ] `--author="<name>"`
  - [ ] `--since="2024-01-01"`
- [ ] `git show <obj>`
  - [ ] `--name-only`
  - [ ] `--name-status`
- [ ] `git diff`
  - [ ] `<commit1> <commit2>`
  - [ ] `--staged`
  - [ ] `<pathspec>`

## Branching & Tags
- [ ] `git branch`
  - [ ] list
  - [ ] `-a`
  - [ ] `-r`
  - [ ] `-d <name>`
  - [ ] `-D <name>`
  - [ ] `-m <old> <new>`
  - [ ] `<name> <start-point>`
- [ ] `git switch`
  - [ ] `<branch>`
  - [ ] `-c <branch>`
  - [ ] `-`
- [ ] `git checkout`
  - [ ] `<branch>`
  - [ ] `-b <branch>`
  - [ ] `<commit> -- <path>`
- [ ] `git tag`
  - [ ] list
  - [ ] `<name>`
  - [ ] `-a <name> -m "<msg>"`
  - [ ] `-d <name>`
  - [ ] `-l "v1.*"`

## Merge & Rebase
- [ ] `git merge <branch>`
  - [ ] `--no-ff`
  - [ ] `--ff-only`
  - [ ] `--squash`
  - [ ] `--no-commit`
- [ ] `git rebase`
  - [ ] `<upstream>`
  - [ ] `<upstream> <branch>`
  - [ ] `-i <upstream>`
  - [ ] `--onto <newbase> <upstream> [branch]`
  - [ ] `--continue`
  - [ ] `--abort`
  - [ ] `--skip`
  - [ ] `--edit-todo`
- [ ] `git cherry-pick <commit>`
  - [ ] `-x`
  - [ ] `-n`
  - [ ] `--continue`
  - [ ] `--abort`
- [ ] `git revert <commit>`
  - [ ] `-m <parent>`
  - [ ] `--no-commit`

## Remotes
- [ ] `git remote`
  - [ ] list
  - [ ] `-v`
  - [ ] `add <name> <url>`
  - [ ] `remove <name>`
  - [ ] `rename <old> <new>`
  - [ ] `set-url <name> <url>`
- [ ] `git fetch`
  - [ ] `<remote>`
  - [ ] `--all`
  - [ ] `--prune`
  - [ ] `--tags`
- [ ] `git pull`
  - [ ] `<remote> <branch>`
  - [ ] `--rebase`
  - [ ] `--ff-only`
- [ ] `git push`
  - [ ] `<remote> <branch>`
  - [ ] `-u <remote> <branch>`
  - [ ] `--force-with-lease`
  - [ ] `--tags`
  - [ ] `--delete <branch|tag>`

## Worktree, Stash, Clean
- [ ] `git worktree`
  - [ ] `add <path>`
  - [ ] `list`
  - [ ] `remove <path>`
- [ ] `git stash`
  - [ ] `push -m "<msg>"`
  - [ ] `list`
  - [ ] `show -p`
  - [ ] `apply`
  - [ ] `pop`
  - [ ] `drop`
- [ ] `git clean`
  - [ ] `-n`
  - [ ] `-f`
  - [ ] `-d`
  - [ ] `-x`


