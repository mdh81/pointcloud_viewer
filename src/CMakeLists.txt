cmake_minimum_required(VERSION 4.4.3)

project(PointCloudViewer)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT EMSCRIPTEN)
    message(FATAL_ERROR "This project is only supported on Emscripten")
endif()

if (NOT DEFINED EXE_TARGET)
    set(pc_exe pointcloud_viewer)
else()
    set(pc_exe ${EXE_TARGET})
endif()

file(GLOB srcs CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.cpp"
)

add_executable(${pc_exe} ${srcs})

# All dependencies need to be built with pthread enabled, otherwise
# wasm linker will error out
add_compile_options(-pthread)

add_link_options(
    -pthread
    -sPTHREAD_POOL_SIZE=4
    -sPROXY_TO_PTHREAD
)

target_link_options(
    ${pc_exe}
    PRIVATE 
    -sASSERTIONS=1
    -sFETCH=1
    -sMAX_WEBGL_VERSION=2
    --emrun
)

set(
    CMAKE_EXECUTABLE_SUFFIX
    ".html"
)

set_target_properties(
    ${pc_exe}
    PROPERTIES
    LINK_DEPENDS ${CMAKE_SOURCE_DIR}/html/shell.html
    LINK_FLAGS "--shell-file ${CMAKE_SOURCE_DIR}/html/shell.html"
)

target_link_options(
    ${pc_exe}
    PRIVATE
    "SHELL:--embed-file '${CMAKE_SOURCE_DIR}/shaders@/shaders'"
    # @ is the separator. The part before @ is the path on the source
    # and the second part is path in the virtual file system
)

# Add dependencies
include(${CMAKE_SOURCE_DIR}/cmake/dependencies.cmake)
target_link_libraries(
    ${pc_exe} 
    PRIVATE 
    glm 
    spdlog
)

# Setup clangd
execute_process(
    COMMAND
    ln -s ${CMAKE_BINARY_DIR}/compile_commands.json ${CMAKE_SOURCE_DIR}/
)
