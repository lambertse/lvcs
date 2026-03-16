cmake_minimum_required(VERSION 3.5)
project(lvcs)

# Force Debug build type
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(REDIS_BUILD ON)
set(REDIS_ENABLE_TEST ON)
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)

set(LVCS_ENABLE_TEST ON)
set(PROJECT_LIB_NAME ${PROJECT_NAME}lib)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# USE_SHA1 or USE_SHA256
add_compile_definitions(HASHTYPE_SHA256)
#

# Define compile flags for Debug and Release modes
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O3")

# Include all header files in the include directory
file(GLOB LVCS_HEADER_FILES "${CMAKE_CURRENT_SOURCE_DIR}/include/git/*.h")
file(GLOB LVCS_SOURCE_FILES 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lvcs/utils/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lvcs/command/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lvcs/step/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lvcs/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/json11/*.cpp"
)

add_library(${PROJECT_LIB_NAME} 
  ${LVCS_SOURCE_FILES}
)
target_include_directories(${PROJECT_LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(${PROJECT_LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty)
# Init nlohmann json
target_include_directories(${PROJECT_LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/json/include)
add_subdirectory(3rdparty/json)
target_link_libraries(${PROJECT_LIB_NAME} PUBLIC nlohmann_json::nlohmann_json)


# Find zlib and link
find_package(ZLIB REQUIRED)
target_link_libraries(${PROJECT_LIB_NAME} PUBLIC ZLIB::ZLIB)

add_executable(${PROJECT_NAME} 
  src/main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_LIB_NAME})

# GTest Configuration
if(LVCS_ENABLE_TEST)
    add_subdirectory(tests)
endif()

