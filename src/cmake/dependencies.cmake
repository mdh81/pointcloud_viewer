
# Setup emscripten first
execute_process(
    COMMAND
    ${CMAKE_SOURCE_DIR}/scripts/setup_emscripten.sh
)

include (FetchContent)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0 
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)

# spdlog config 
set(CACHE{SPDLOG_USE_STD_FORMAT} TYPE BOOL FORCE VALUE ON)

# glm config
set(CACHE{GLM_ENABLE_CXX_20} TYPE BOOL FORCE VALUE ON)
set(CACHE{GLM_ENABLE_FAST_MATH} TYPE BOOL FORCE VALUE ON)
set(CACHE{GLM_BUILD_TESTS} TYPE BOOL FORCE VALUE OFF)
set(CACHE{GLM_BUILD_INSTALL} TYPE BOOL FORCE VALUE OFF)

FetchContent_MakeAvailable(spdlog)
FetchContent_MakeAvailable(glm)
