cmake_minimum_required(VERSION 4.4.3)

project(pointcloud_viewer)

message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Build Directory: ${CMAKE_BINARY_DIR}")

# Allow dependencies to build with their own prefered language standard 
include(dependencies.cmake)

set(CMAKE_CXX_STANDARD 26 REQUIRED)

add_executable(pointcloud_viewer 
    viewer.cpp)

# Add dependencies
target_link_libraries(pointcloud_viewer PRIVATE 
    glm 
    spdlog)
