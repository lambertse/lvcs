#pragma once

#define RC_OK 0
#define RC_OK_SHOW_HELP 1

#define RC_SUCCESS(rc) ((rc) >= RC_OK)
#define RC_FAILURE(rc) ((rc) < RC_OK)

// clang-format off
#define RC_ERROR_COMMON_BEGIN                                 -1
#define RC_ERROR_LVCS_FOLDER_NOT_EXISTS                       RC_ERROR_COMMON_BEGIN - 1
#define RC_ERROR_MISSING_ARGUMENT                             RC_ERROR_COMMON_BEGIN - 2 

#define RC_UNKNOWN_ERROR                                      RC_ERROR_COMMON_BEGIN - 99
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

// clang-format on
