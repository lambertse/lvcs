# lvcs bash completion
#
# INSTALL:
# One-liner in ~/.bashrc or ~/.bash_profile:
#    eval "$(lvcs completion bash)"
#
# HOW IT WORKS:
#   Pressing <Tab> after any lvcs token calls `lvcs _complete` with all
#   current words. The binary returns one candidate per line; bash filters
#   them by the prefix the user has already typed.

# The things it add
# _lvcs_completion() {
#     local cur="${COMP_WORDS[COMP_CWORD]}"
#     local IFS=$'\n'
#     COMPREPLY=( $(compgen -W "$(lvcs _complete -- ${COMP_WORDS[@]} 2>/dev/null)" -- "$cur") )
# }
#
# complete -F _lvcs_completion lvcs
