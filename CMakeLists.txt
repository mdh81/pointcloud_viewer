cmake_minimum_required(VERSION 4.4.3)

project(pointcloud_viewer)

message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Build Directory: ${CMAKE_BINARY_DIR}")

include(dependencies.cmake)

add_subdirectory(src)
