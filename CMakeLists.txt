cmake_minimum_required(VERSION 3.20.0)

project(SymphonyPlusBackend)

# 查找 LLVM 包 - 指定版本 14
find_package(LLVM 14.0 REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

# 添加 LLVM 包含目录
include_directories(${LLVM_INCLUDE_DIRS})
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})

# 启用 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 处理 LLVM 选项
include(HandleLLVMOptions)

# TableGen
include(TableGen)
include(AddLLVM)

# 构建为共享库（插件）
set(LLVM_ENABLE_PLUGINS ON)
set(LLVM_ENABLE_SHARED ON)

# 添加目标子目录
add_subdirectory(lib/Target/SymphonyPlus)
