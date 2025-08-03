cmake_minimum_required(VERSION 3.10)
project(C_)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

# 【必须】添加项目的 include 目录
include_directories(include)

# ========== SDL2 相关配置开始 ==========
set(SDL2_ROOT "D:/SDL2/SDL2-2.32.8")
set(SDL2_INCLUDE_DIR "${SDL2_ROOT}/x86_64-w64-mingw32/include")
set(SDL2_LIB_DIR "${SDL2_ROOT}/x86_64-w64-mingw32/lib")

include_directories(${SDL2_INCLUDE_DIR})
link_directories(${SDL2_LIB_DIR})
# ========== SDL2 相关配置结束 ==========

# 收集源文件（仅编译 .c 文件，头文件不需要显式加入）
file(GLOB_RECURSE SOURCES
        "src/*.c"
)

# 创建可执行文件
add_executable(C_ ${SOURCES})


