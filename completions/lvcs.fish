# lvcs fish completion
#
# INSTALL:
# One-liner in ~/.config/fish/config.fish:
#    lvcs completion fish | source
#
# HOW IT WORKS:
#   Fish calls __lvcs_complete on every <Tab>. The function passes the current
#   token list to `lvcs _complete`; the binary returns one candidate per line.

# The things it adds
# function __lvcs_complete
#     set -l tokens (commandline -opc)
#     lvcs _complete -- $tokens 2>/dev/null
# end
#
# complete -c lvcs -f -a '(__lvcs_complete)'
