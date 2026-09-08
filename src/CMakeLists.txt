
add_executable(pointcloud_viewer 
    viewer.cpp)

# Add dependencies
target_link_libraries(pointcloud_viewer PRIVATE 
    glm 
    spdlog)
