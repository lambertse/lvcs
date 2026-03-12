# Build Own lvcs


# lvcs Commands – Checklist

## Getting Started & Configuration
- [] `lvcs init`
  - [ ] `--initial-branch <name>`
  - [ ] `--bare`
- [ ] `lvcs clone <url>`
  - [ ] `<url> <dir>`
  - [ ] `--branch <name>`
- [ ] `lvcs config`
  - [ ] `--global`
  - [ ] `--local`
  - [ ] `--user-name "<name>"`
  - [ ] `--user-email "<email>"`
  - [ ] `--list`

## Staging & Snapshots
- [ ] `lvcs status`
- [ ] `lvcs add`
  - [ ] `<pathspec>`
- [ ] `lvcs reset`
  - [ ] `--soft <commit>`
  - [ ] `--hard <commit>`
  - [ ] `<pathspec>`

## Committing
- [ ] `lvcs commit`
  - [ ] `-m "<message>"`
  - [ ] `-a`
  - [ ] `--amend`
  - [ ] `--no-edit`
  - [ ] `--fixup=<commit>`
  - [ ] `--squash=<commit>`

## Inspecting History
- [ ] `lvcs log`
- [ ] `lvcs diff`
  - [ ] `<commit1> <commit2>`
  - [ ] `<pathspec>`

## Branching & Tags
- [ ] `lvcs branch`
  - [ ] list
  - [ ] `-d <name>`
  - [ ] `-D <name>`
- [ ] `lvcs checkout`
  - [ ] `<branch>`
  - [ ] `-b <branch>`
  - [ ] `<commit> -- <path>`

## Merge & Rebase
- [ ] `lvcs merge <branch>`
  - [ ] `--no-ff`
  - [ ] `--ff-only`
  - [ ] `--squash`
  - [ ] `--no-commit`
- [ ] `lvcs rebase`
  - [ ] `<upstream>`
  - [ ] `-i <upstream>`
  - [ ] `--continue`
  - [ ] `--abort`
  - [ ] `--skip`
- [ ] `lvcs cherry-pick`
  - [ ] `<commit>`
  - [ ] `--continue`
  - [ ] `--abort`

## Remotes
- [ ] `lvcs remote`
  - [ ] list
  - [ ] `--add <name> <url>`
  - [ ] `--remove <name>`
- [ ] `lvcs fetch`
  - [ ] `<remote> <branch>`
  - [ ] `--all`
- [ ] `lvcs pull`
  - [ ] `<remote> <branch>`
  - [ ] `--rebase`
  - [ ] `--ff-only`
- [ ] `lvcs push`
  - [ ] `<remote> <branch>`
  - [ ] `-u <remote> <branch>`
  - [ ] `--force`

## Worktree, Stash, Clean
- [ ] `lvcs stash`
  - [ ] `list`
  - [ ] `apply <stash>`
  - [ ] `pop`
  - [ ] `drop`

