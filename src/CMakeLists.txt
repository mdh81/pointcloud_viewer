cmake_minimum_required(VERSION 4.4.3)

project(PointCloudViewer)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT EMSCRIPTEN)
    message(FATAL_ERROR "This project is only supported on Emscripten")
endif()

set(
    CMAKE_EXECUTABLE_SUFFIX
    ".html"
)

if (NOT DEFINED EXE_TARGET)
    set(pc_exe pointcloudviewer)
else()
    set(pc_exe ${EXE_TARGET})
endif()

# Add debug options
if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
    message(STATUS "Setting emscripten debug flags")
    include(${CMAKE_SOURCE_DIR}/cmake/debug.cmake)
endif()


# All dependencies need to be built with pthread enabled, otherwise
# wasm linker will error out
add_compile_options(-pthread)

add_link_options(
    -pthread
    -sPTHREAD_POOL_SIZE=8
)

# Add dependencies
include(${CMAKE_SOURCE_DIR}/cmake/dependencies.cmake)

# Add exe
file(GLOB srcs CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/pointcloud/*.cpp"
    # CONFIGURE_DEPENDS makes configure dependent on glob expression
    # so cmake --build reruns configure to pickup new source files
)
add_executable(${pc_exe} ${srcs})

target_link_options(
    ${pc_exe}
    PRIVATE 
    -sASSERTIONS=1
    -sFETCH=1
    -sMIN_WEBGL_VERSION=2
    --emrun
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

target_link_libraries(
    ${pc_exe} 
    PRIVATE 
    glm 
    spdlog
)

# Helps avoid relative paths in sources
include_directories(${CMAKE_SOURCE_DIR})

if (NOT EXISTS ${CMAKE_SOURCE_DIR}/shaders/point.vert OR 
    NOT EXISTS ${CMAKE_SOURCE_DIR}/shaders/point.frag)
    message(
        FATAL_ERROR 
        "${CMAKE_SOURCE_DIR}/shaders was expected to contain shaders"
    )
endif()

# From https://tinyurl.com/mvujyznk
set_property(TARGET ${pc_exe} APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/point.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/point.frag"
)

# Setup clangd
# nvim expects compile_commands.json in the repo root 
set(src_cmd_file ${CMAKE_BINARY_DIR}/compile_commands.json)
set(dst_cmd_file ${CMAKE_SOURCE_DIR}/compile_commands.json)
execute_process(
    COMMAND
    ln -fs ${src_cmd_file} ${dst_cmd_file}
    COMMAND_ERROR_IS_FATAL ANY
)
