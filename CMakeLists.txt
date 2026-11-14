cmake_minimum_required(VERSION 4.3)
project(BunRau_pb C)

set(CMAKE_C_STANDARD 11)


add_executable(BunRau_pb main.c)

target_link_libraries(BunRau_pb m)
