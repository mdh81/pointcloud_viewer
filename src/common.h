#pragma once

#include <expected>
#include <format>
#include <optional>
#include <thread>
#include "gl/GL.h"
#include "glm/glm.hpp"
#include "spdlog/spdlog.h"

inline constexpr const char *Int3VecFormatString{"{} {} {}"};
inline constexpr const char *Float3VecFormatString{"{:.3F} {:.3F} {:.3F}"};
inline constexpr const char *Int4VecFormatString{"{} {} {} {}"};
inline constexpr const char *Float4VecFormatString{
    "{:.3F} {:.3F} {:.3F} {:.3F}"};

template <int N, typename T> struct std::formatter<glm::vec<N, T>> {
    static_assert(N == 3 || N == 4, "Only vec3 and vec4 are supported");
    constexpr auto parse(auto &context) { return context.begin(); }
    auto format(glm::vec<N, T> const &vec, auto &context) const {
        if constexpr (N == 3) {
            return std::format_to(context.out(),
                                  std::is_integral_v<T> ? Int3VecFormatString
                                                        : Float3VecFormatString,
                                  vec.x, vec.y, vec.z);
        } else {
            return std::format_to(context.out(),
                                  std::is_integral_v<T> ? Int4VecFormatString
                                                        : Float4VecFormatString,
                                  vec.x, vec.y, vec.z, vec.w);
        }
    }
};

namespace point_cloud_viewer {

struct GlStatus {
    GLenum errc;
    std::optional<std::string> msg;
    std::string_view caller;
    uint32_t lineNum;

    GlStatus(std::string_view const &caller, uint32_t lineNum)
        : errc(glGetError()), caller(caller), lineNum(lineNum) {}

    std::string error() {
        switch (errc) {
        case GL_INVALID_ENUM:
            msg = "Invalid enum";
            break;
        case GL_INVALID_VALUE:
            msg = "Invalid value";
            break;
        case GL_INVALID_OPERATION:
            msg = "Invalid operation";
            break;
        default:
            msg = std::format("Webgl error. Error code = {}", errc);
        }
        return *msg;
    }

    [[nodiscard]]
    operator bool() {
        return errc == GL_NO_ERROR;
    }
};

#define errRet(status)                                                         \
    spdlog::error("{}:{} Error = {}", __PRETTY_FUNCTION__, __LINE__,           \
                  status.error());                                             \
    return std::unexpected { status.error() }

#define checkGlError()                                                         \
    if (auto status = GlStatus{__PRETTY_FUNCTION__, __LINE__}; !status) {      \
        errRet(status);                                                        \
    }

#define glCall(glFunc, args...)                                                \
    glFunc(args);                                                              \
    checkGlError()

#define glGetCall(glFunc, var, args...)                                        \
    auto var = glFunc(args);                                                   \
    checkGlError()

#define VoidOrError std::expected<void, std::string>

#define callAndCheckError(func, ...)                                           \
    if (auto status = func(__VA_ARGS__); !status) {                            \
        errRet(status);                                                        \
    }

#define callMemFuncAndCheckError(func, obj, ...)                               \
    if (auto status = std::invoke(&func, obj __VA_OPT__(, ) __VA_ARGS__);      \
        !status) {                                                             \
        errRet(status);                                                        \
    }

} // namespace point_cloud_viewer
