#pragma once

#include "gl/GL.h"
#include "glm/geometric.hpp"
#include "spdlog/spdlog.h"
#include "glm/glm.hpp"
#include <format>
#include <random>
#include <ranges>
#include <thread>

inline constexpr const char* Int3VecFormatString{"{} {} {}"};
inline constexpr const char* Float3VecFormatString{"{:.3F} {:.3F} {:.3F}"};
inline constexpr const char* Int4VecFormatString{"{} {} {} {}"};
inline constexpr const char* Float4VecFormatString{"{:.3F} {:.3F} {:.3F} {:.3F}"};


template<int N, typename T>
struct std::formatter<glm::vec<N, T>> {
    static_assert(N == 3 || N == 4, "Only vec3 and vec4 are supported");
    constexpr auto parse(auto& context) {
        return context.begin();
    }
    auto format(glm::vec<N, T> const& vec, auto& context) const {
        if constexpr (N == 3) { 
            return std::format_to(context.out(), 
                    std::is_integral_v<T> ? Int3VecFormatString : Float3VecFormatString, vec.x, vec.y, vec.z);
        } else {
            return std::format_to(context.out(), 
                    std::is_integral_v<T> ? Int4VecFormatString : Float4VecFormatString, vec.x, vec.y, vec.z, vec.w);
        }
    }
};

namespace point_cloud_viewer {

    struct GlStatus {
        GLenum errc;
        
        GlStatus() 
        : errc(glGetError()) {
        }
        
        [[nodiscard]] bool operator()(std::string_view caller, uint32_t lineNum) const {
            auto toStr = [&]() {
                std::string msg;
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
                return msg;
            };
            if (errc != GL_NO_ERROR) {
                spdlog::error("WebGL error in {} at line {}. Gl error = {}", caller, lineNum, toStr());
                return false;
            }
            return true;
        }
    };

    #define checkGlStatus() \
        if (auto status = GlStatus{}(__PRETTY_FUNCTION__,__LINE__); !status) return status

    [[nodiscard]] inline std::string threadid() {
        // std::thread has a formatter specialization but it does not compile 
        // with em++
        std::ostringstream oss;
        oss << std::this_thread::get_id();
        return oss.str();
    }

    struct Plane {
        glm::vec3 normal;
        glm::vec3 origin;
        uint32_t numPoints;
        uint32_t sideLength;
        std::default_random_engine engine{std::random_device{}()};
        std::vector<glm::vec4> points;

        Plane(glm::vec3 const& point, glm::vec3 const& normal, 
              uint32_t numPoints = 1'000U, uint32_t sideLength = 10U) 
        : numPoints{numPoints}
        , sideLength{sideLength} {
            this->normal /= glm::length(normal);
        }
        
        void operator()() {
            spdlog::info("{}: Generating plane in background thread {}", 
                    __PRETTY_FUNCTION__, threadid());
            glm::vec3 u {-normal[1], normal[0], 0};
            glm::vec3 v;
            if (u.x == 0 && u.y == 0 && u.z == 0) {
                u = glm::vec3{0, 1, 0};
                v = glm::vec3{1, 0, 0};
            } else {
                v = glm::cross(u, normal);
            }
            spdlog::info("{}: Basis Vectors u = {} v = {}", __PRETTY_FUNCTION__, std::format("{}", u), std::format("{}", v));
            std::uniform_real_distribution udist{0.F, sideLength * 1.F};
            std::uniform_real_distribution vdist{0.F, sideLength * 1.F};
            std::uniform_int_distribution<uint8_t> clrdist{0, 255};
            auto clr{clrdist(engine) << 16 | clrdist(engine) << 8 | clrdist(engine)};
            points.reserve(numPoints);
            for (auto _ : std::views::indices(numPoints)) {
                points.push_back(
                        glm::vec4{origin + udist(engine) * u + vdist(engine) * v,
                        std::bit_cast<float>(clr)});
            }
        }
    };

}

template<>
struct std::formatter<point_cloud_viewer::Plane> {
    constexpr auto parse(auto& context) {
        return context.begin();
    }
    auto format(point_cloud_viewer::Plane const& plane, auto& context) const {
        if (plane.points.empty()) {
            return std::format_to(context.out(), "Plane not constructed yet");
        }
        auto clrF = plane.points.back().w;
        auto clrInt = std::bit_cast<int32_t>(clrF);
        return std::format_to(
                context.out(), "\n{}\n{}\nNum Points = {}\n{}",
                std::format("Origin = {}", plane.origin),
                std::format("Normal = {}", plane.normal),
                plane.points.size(), 
                std::format("Color = {}", glm::vec<3, int>{(clrInt >> 16) & 0xFF, (clrInt >> 8) & 0xFF, clrInt & 0xFF}));
    }
};
