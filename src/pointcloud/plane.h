#pragma once

#include "../util.h"
#include "glm/glm.hpp"
#include "spdlog/spdlog.h"
#include <random>
#include <cstdint>
#include <vector>
#include <ranges>

namespace point_cloud_viewer {
    struct Plane {
        glm::vec3 normal;
        glm::vec3 origin;
        uint32_t numPoints;
        uint32_t sideLength;
        std::default_random_engine engine{std::random_device{}()};
        std::vector<glm::vec4> points;

        Plane(glm::vec3 const& point, glm::vec3 const& normal, 
              uint32_t numPoints = 1'000U, uint32_t sideLength = 10U) 
        : origin(point)
        , normal(normal)  
        , numPoints{numPoints}
        , sideLength{sideLength} {
            this->normal /= glm::length(normal);
        }
        
        void operator()() {
            spdlog::info("{}: Generating plane {} in background thread {}", 
                    __PRETTY_FUNCTION__, static_cast<void*>(this), threadid());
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
