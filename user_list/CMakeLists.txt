cmake_minimum_required(VERSION 3.10)

# 定义静态库
add_library(user_list STATIC user_list.c)

# 添加头文件搜索路径
target_include_directories(user_list PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 添加链接库
target_link_libraries(user_list gm_list)
