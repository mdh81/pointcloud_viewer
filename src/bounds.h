#pragma once

#include <format>
#include <limits>
#include "common.h"
#include "glm/geometric.hpp"
#include "glm/glm.hpp"

namespace point_cloud_viewer {

struct Bounds {
    glm::vec3 min{std::numeric_limits<float>::max()};
    glm::vec3 max{-std::numeric_limits<float>::max()};
    [[nodiscard]] float len() const { return glm::length(max - min); }
    [[nodiscard]] float x() const { return max.x - min.x; }
    [[nodiscard]] float y() const { return max.y - min.y; }
    [[nodiscard]] float z() const { return max.z - min.z; }
    void add(Bounds const &another) {
        min.x = std::min(another.min.x, min.x);
        max.x = std::max(another.max.x, max.x);
        min.y = std::min(another.min.y, min.y);
        max.y = std::max(another.max.y, max.y);
        min.z = std::min(another.min.z, min.z);
        max.z = std::max(another.max.z, max.z);
    }
    [[nodiscard]] static Bounds enclose(Bounds const &another) {
        auto radius = another.len() * .5F;
        auto center = (another.max + another.min) * .5F;
        return {center - radius, center + radius};
    }
    [[nodiscard]] bool valid() const {
        return max.x > min.x && max.y > min.y && max.z > min.z;
    }
};

} // namespace point_cloud_viewer

template <> struct std::formatter<point_cloud_viewer::Bounds> {
    constexpr auto parse(auto &context) { return context.begin(); }
    auto format(point_cloud_viewer::Bounds const &bounds, auto &context) const {
        return std::format_to(context.out(), "Min = {} Max = {}", bounds.min,
                              bounds.max);
    }
};
