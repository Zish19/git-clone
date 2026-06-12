cmake_minimum_required(VERSION 3.20)
project(GitClonePP VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find OpenSSL
find_package(OpenSSL REQUIRED)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/cli/command_parser.cpp
    src/commands/add_command.cpp
    src/commands/commit_command.cpp
    src/commands/log_command.cpp
    src/commands/branch_command.cpp
    src/commands/checkout_command.cpp
    src/commands/status_command.cpp
    src/index/index_manager.cpp
    src/repository/repository.cpp
    src/repository/head_resolver.cpp
    src/hashing/sha1.cpp
    src/objects/blob.cpp
    src/objects/tree.cpp
    src/objects/commit.cpp
    src/storage/object_store.cpp
    src/utils/file_utils.cpp
)

# Add executable
add_executable(mygit ${SOURCES})

# Link OpenSSL
target_link_libraries(mygit PRIVATE OpenSSL::Crypto)
