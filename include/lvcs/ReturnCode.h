#pragma once

#define RC_OK 0
#define RC_OK_SHOW_HELP 1

#define RC_SUCCESS(rc) ((rc) >= RC_OK)
#define RC_FAILURE(rc) ((rc) < RC_OK)

// clang-format off
#define RC_ERROR_COMMON_BEGIN                                 -1
#define RC_ERROR_LVCS_FOLDER_NOT_EXISTS                       RC_ERROR_COMMON_BEGIN - 1
#define RC_ERROR_MISSING_ARGUMENT                             RC_ERROR_COMMON_BEGIN - 2 
#define RC_ERROR_NOT_A_DIRECTORY                              RC_ERROR_COMMON_BEGIN - 3
#define RC_ERROR_FILE_NOT_EXIST                               RC_ERROR_COMMON_BEGIN - 4
#define RC_ERROR_COMPRESS                                     RC_ERROR_COMMON_BEGIN - 5 
#define RC_ERROR_DECOMPRESS                                   RC_ERROR_COMMON_BEGIN - 6

#define RC_ERROR_UNKNOWN                                      RC_ERROR_COMMON_BEGIN - 99
#define RC_ERROR_COMMON_END                                   RC_ERROR_COMMON_BEGIN - 100

#define RC_ERROR_PARSER_BEGIN                                 RC_ERROR_COMMON_END - 1
#define RC_ERROR_PARSER_INVALID_ARGUMENT                      RC_ERROR_PARSER_BEGIN 
#define RC_ERROR_PARSER_END                                   RC_ERROR_PARSER_BEGIN - 1

#define RC_ERROR_CONFIG_BEGIN                                 RC_ERROR_PARSER_END - 1
#define RC_ERROR_CONFIG_LOAD_FAILED                           RC_ERROR_CONFIG_BEGIN
#define RC_ERROR_CONFIG_SAVE_FAILED                           RC_ERROR_CONFIG_BEGIN - 1
#define RC_ERROR_CONFIG_END                                   RC_ERROR_CONFIG_BEGIN - 10

#define RE_ERROR_INIT_BEGIN                                   RC_ERROR_CONFIG_END - 1
#define RC_ERROR_INIT_ALREADY_EXISTS                          RE_ERROR_INIT_BEGIN
#define RC_ERROR_INIT_FAILED                                  RE_ERROR_INIT_BEGIN - 1
#define RC_ERROR_INIT_END                                     RE_ERROR_INIT_BEGIN - 10

#define RC_ERROR_REPOSIOTORY_BEGIN                            RC_ERROR_INIT_END - 1
#define RC_ERROR_REPOSIOTORY_ALREADY_EXISTS                   RC_ERROR_REPOSIOTORY_BEGIN
#define RC_ERROR_REPOSIOTORY_CREATE_FAILED                    RC_ERROR_REPOSIOTORY_BEGIN - 1
#define RC_ERROR_REPOSIOTORY_OBJECT_NOT_FOUND                 RC_ERROR_REPOSIOTORY_BEGIN - 2
#define RC_ERROR_TREE_DESERIALIZE_FAILED                      RC_ERROR_REPOSIOTORY_BEGIN - 3
#define RC_ERROR_REPOSIOTORY_ADD_FILE_FAILED                  RC_ERROR_REPOSIOTORY_BEGIN - 4
#define RC_ERROR_TREE_INVALID_NAME                            RC_ERROR_REPOSIOTORY_BEGIN - 5
#define RC_ERROR_TREE_INVALID_HASH                            RC_ERROR_REPOSIOTORY_BEGIN - 6
#define RC_ERROR_INDEX_LOAD_FAILED                            RC_ERROR_REPOSIOTORY_BEGIN - 7
#define RC_ERROR_OBJECT_DESERIALIZE_FAILED                    RC_ERROR_REPOSIOTORY_BEGIN - 8
#define RC_ERROR_COMMIT_EMPTY_MESSAGE                         RC_ERROR_REPOSIOTORY_BEGIN - 9
#define RC_ERROR_LOCAL_USER_NOT_EXISTS                        RC_ERROR_REPOSIOTORY_BEGIN - 10
#define RC_ERROR_PARENT_COMMIT_NOT_FOUND                      RC_ERROR_REPOSIOTORY_BEGIN - 11
#define RC_ERROR_REPOSIOTORY_END                              RC_ERROR_REPOSIOTORY_BEGIN - 100

#define RC_ERROR_FILE_BEGIN                                   RC_ERROR_REPOSIOTORY_END - 1
#define RC_ERROR_FILE_WRITE_FAILED                            RC_ERROR_FILE_BEGIN
#define RC_ERROR_FILE_READ_FAILED                             RC_ERROR_FILE_BEGIN - 1
#define RC_ERROR_FILE_END                                     RC_ERROR_FILE_BEGIN - 30
// clang-format on
