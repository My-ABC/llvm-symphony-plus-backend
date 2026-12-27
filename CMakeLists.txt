cmake_minimum_required(VERSION 3.20.0)

project(SymphonyPlusBackend)

# Find LLVM package - specify version 14
find_package(LLVM 14.0 REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

# Add LLVM include directories
include_directories(${LLVM_INCLUDE_DIRS})
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})

# Enable C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Handle LLVM options
include(HandleLLVMOptions)

# TableGen
include(TableGen)
include(AddLLVM)

# Build as a shared library (plugin)
set(LLVM_ENABLE_PLUGINS ON)
set(LLVM_ENABLE_SHARED ON)

# Add the target subdirectory
add_subdirectory(lib/Target/SymphonyPlus)
