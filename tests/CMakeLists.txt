# Macro to create individual test executables
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# ── GoogleTest ──────────────────────────────────────────────────────
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
# Prevent GTest from overriding our compiler/linker settings on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ── Tests ───────────────────────────────────────────────────────────
enable_testing()
include(GoogleTest)

macro(add_lvcs_test test_name )
  set(source_files ${ARGN})  # Capture additional arguments as source files

  add_executable(${test_name}
    ${test_name}.cpp
    ${source_files}
  )
  target_link_libraries(${test_name} PRIVATE GTest::gtest_main)
  target_link_libraries(${test_name} PRIVATE ${PROJECT_LIB_NAME})
  gtest_discover_tests(${test_name})
endmacro()

add_lvcs_test(test_sha256)
add_lvcs_test(test_date)
add_lvcs_test(test_commit)
add_lvcs_test(test_tree)
add_lvcs_test(test_zlib)
add_lvcs_test(test_sha1)

