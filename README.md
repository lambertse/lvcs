# Build Own lvcs


# lvcs Commands – Checklist

## Getting Started & Configuration
- [] `lvcs init`
  - [ ] `--initial-branch <name>`
  - [ ] `--bare`
- [ ] `lvcs clone <url>`
  - [ ] `<url> <dir>`
  - [ ] `--branch <name>`
  - [ ] `--depth <n>`
  - [ ] `--single-branch`
  - [ ] `--recurse-submodules`
- [ ] `lvcs config`
  - [ ] `--global`
  - [ ] `--local`
  - [ ] `user.name "<name>"`
  - [ ] `user.email "<email>"`
  - [ ] `remote.<name>.url <url>`
  - [ ] `remote.<name>.fetch <refspec>`

## Staging & Snapshots
- [ ] `lvcs status`
  - [ ] `-s`
  - [ ] `-b`
- [ ] `lvcs add`
  - [ ] `<pathspec>`
  - [ ] `-A`
  - [ ] `-p`
  - [ ] `-N`
- [ ] `lvcs reset`
  - [ ] `--soft <commit>`
  - [ ] `--mixed <commit>`
  - [ ] `--hard <commit>`
  - [ ] `<pathspec>`
- [ ] `lvcs rm`
  - [ ] `<pathspec>`
  - [ ] `--cached`
  - [ ] `-r`
- [ ] `lvcs mv <src> <dst>`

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
  - [ ] `--oneline`
  - [ ] `--graph`
  - [ ] `--decorate`
  - [ ] `--stat`
  - [ ] `-p`
  - [ ] `--author="<name>"`
  - [ ] `--since="2024-01-01"`
- [ ] `lvcs show <obj>`
  - [ ] `--name-only`
  - [ ] `--name-status`
- [ ] `lvcs diff`
  - [ ] `<commit1> <commit2>`
  - [ ] `--staged`
  - [ ] `<pathspec>`

## Branching & Tags
- [ ] `lvcs branch`
  - [ ] list
  - [ ] `-a`
  - [ ] `-r`
  - [ ] `-d <name>`
  - [ ] `-D <name>`
  - [ ] `-m <old> <new>`
  - [ ] `<name> <start-point>`
- [ ] `lvcs switch`
  - [ ] `<branch>`
  - [ ] `-c <branch>`
  - [ ] `-`
- [ ] `lvcs checkout`
  - [ ] `<branch>`
  - [ ] `-b <branch>`
  - [ ] `<commit> -- <path>`
- [ ] `lvcs tag`
  - [ ] list
  - [ ] `<name>`
  - [ ] `-a <name> -m "<msg>"`
  - [ ] `-d <name>`
  - [ ] `-l "v1.*"`

## Merge & Rebase
- [ ] `lvcs merge <branch>`
  - [ ] `--no-ff`
  - [ ] `--ff-only`
  - [ ] `--squash`
  - [ ] `--no-commit`
- [ ] `lvcs rebase`
  - [ ] `<upstream>`
  - [ ] `<upstream> <branch>`
  - [ ] `-i <upstream>`
  - [ ] `--onto <newbase> <upstream> [branch]`
  - [ ] `--continue`
  - [ ] `--abort`
  - [ ] `--skip`
  - [ ] `--edit-todo`
- [ ] `lvcs cherry-pick <commit>`
  - [ ] `-x`
  - [ ] `-n`
  - [ ] `--continue`
  - [ ] `--abort`
- [ ] `lvcs revert <commit>`
  - [ ] `-m <parent>`
  - [ ] `--no-commit`

## Remotes
- [ ] `lvcs remote`
  - [ ] list
  - [ ] `-v`
  - [ ] `add <name> <url>`
  - [ ] `remove <name>`
  - [ ] `rename <old> <new>`
  - [ ] `set-url <name> <url>`
- [ ] `lvcs fetch`
  - [ ] `<remote>`
  - [ ] `--all`
  - [ ] `--prune`
  - [ ] `--tags`
- [ ] `lvcs pull`
  - [ ] `<remote> <branch>`
  - [ ] `--rebase`
  - [ ] `--ff-only`
- [ ] `lvcs push`
  - [ ] `<remote> <branch>`
  - [ ] `-u <remote> <branch>`
  - [ ] `--force-with-lease`
  - [ ] `--tags`
  - [ ] `--delete <branch|tag>`

## Worktree, Stash, Clean
- [ ] `lvcs worktree`
  - [ ] `add <path>`
  - [ ] `list`
  - [ ] `remove <path>`
- [ ] `lvcs stash`
  - [ ] `push -m "<msg>"`
  - [ ] `list`
  - [ ] `show -p`
  - [ ] `apply`
  - [ ] `pop`
  - [ ] `drop`
- [ ] `lvcs clean`
  - [ ] `-n`
  - [ ] `-f`
  - [ ] `-d`
  - [ ] `-x`


