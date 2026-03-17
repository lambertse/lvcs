#pragma once

#if defined(HASHTYPE_SHA1)
#define HASH_BYTE_SIZE 20
#define HASH_HEX_SIZE 40
#elif defined(HASHTYPE_SHA256)
#define HASH_BYTE_SIZE 32
#define HASH_HEX_SIZE 64
#else
#error \
    "No hash function defined. Please define either USING_SHA1 or USING_SHA256."
#endif

// clang-format off
#define LVCS_PATH                                 ".lvcs"
#define LVCS_CONFIG_PATH                          ".lvcs/config"
#define LVCS_HEAD_PATH                            ".lvcs/HEAD"
#define LVCS_INDEX_PATH                           ".lvcs/index"
#define LVCS_HOOKS_PATH                           ".lvcs/hooks"
#define LVCS_INFO_PATH                            ".lvcs/info"
#define LVCS_OBJECTS_PATH                         ".lvcs/objects"
#define LVCS_REFS_PATH                            ".lvcs/refs"
#define LVCS_HEADS_PATH                           ".lvcs/refs/heads"
#define LVCS_IGNORE_PATH                          ".lvcsignore"
#define LVCS_COMMIT_EDITMSG_PATH                  ".lvcs/COMMIT_EDITMSG"
// clang-format on
