cmake_minimum_required(VERSION 3.10)

# header-only library 需要使用 INTERFACE 库
add_library(gm_list INTERFACE)

# 添加头文件搜索路径
target_include_directories(gm_list INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
