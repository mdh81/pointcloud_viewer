#include <algorithm>
#include <array>
#include <ranges>
#include <thread>
#include "demopointcloud.h"
#include "common.h"
#include "plane.h"
#include "spdlog/spdlog.h"

namespace point_cloud_viewer {

void DemoPointCloud::generate() {
    spdlog::info("{}: Generating demo data in background thread {}",
                 __PRETTY_FUNCTION__, std::this_thread::get_id());
    auto constexpr NumPlanes{6};
    std::array<Plane, NumPlanes> planes{
        Plane{glm::vec3{-1, -1, +1}, glm::vec3{0, 0, +1}},
        {glm::vec3{-1, -1, -1}, glm::vec3{0, 0, +1}},
        {glm::vec3{-1, -1, +1}, glm::vec3{1, 0, 0}},
        {glm::vec3{+1, -1, +1}, glm::vec3{1, 0, 0}},
        {glm::vec3{-1, +1, +1}, glm::vec3{0, -1, 0}},
        {glm::vec3{-1, -1, +1}, glm::vec3{0, -1, 0}}};
    std::array<std::jthread, NumPlanes> workerThreads;
    for (auto i : std::views::indices(NumPlanes)) {
        workerThreads[i] = std::jthread(std::ref(planes[i]));
    }

    for (auto i : std::views::indices(NumPlanes)) {
        workerThreads[i].join();
    }

    decltype(Plane::points)::size_type numPoints{};
    for (auto i : std::views::indices(NumPlanes)) {
        numPoints += planes[i].points.size();
    }
    points.reserve(numPoints);
    for (auto i : std::views::indices(NumPlanes)) {
        spdlog::info("Plane {} at address {}: {}", i + 1,
                     static_cast<void *>(&planes[i]), planes[i]);
        std::ranges::move(planes[i].points, std::back_inserter(points));
    }
    setBounds(Bounds{{-1, -1, -1}, {+1, +1, +1}});
    dataReady.store(true);
}

} // namespace point_cloud_viewer
