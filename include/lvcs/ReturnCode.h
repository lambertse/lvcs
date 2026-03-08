#pragma once

#define RC_OK 0

#define RC_SUCCESS(rc) ((rc) == RC_OK)
#define RC_FAILURE(rc) ((rc) != RC_OK)

// clang-format off
#define RC_ERROR_PARSER_BEGIN                                 -1
#define RC_PARSER_INVALID_ARGUMENT                            RC_ERROR_PARSER_BEGIN 
#define RC_ERROR_PARSER_END                                   RC_ERROR_PARSER_BEGIN - 1
#define RC_ERROR_MISSING_ARGUMENT                             RC_ERROR_PARSER_BEGIN - 2

// clang-format on
