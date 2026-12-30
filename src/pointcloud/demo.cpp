#include "demo.h"
#include "../util.h"
#include "plane.h"
#include "spdlog/spdlog.h"
#include <array>
#include <ranges>
#include <algorithm>

namespace point_cloud_viewer {
    
    void DemoPointCloud::operator()() {
        spdlog::info("{}: Generating demo data in background thread {}", 
                    __PRETTY_FUNCTION__, threadid());
        std::array<Plane, 6> planes {
            Plane
            {glm::vec3{-10, -10, +10}, glm::vec3{0, 0, +1}},
            {glm::vec3{-10, -10, -10}, glm::vec3{0, 0, -1}},
            {glm::vec3{-10, -10, +10}, glm::vec3{-1, 0, 0}},
            {glm::vec3{+10, -10, +10}, glm::vec3{+1, 0, 0}},
            {glm::vec3{-10, +10, +10}, glm::vec3{0, +1, 0}},
            {glm::vec3{-10, -10, +10}, glm::vec3{0, -1, 0}}
        };
        std::array<std::jthread, 6> workerThreads; 
        for (auto i : std::views::indices(6)) {
            workerThreads[i] = std::jthread(std::ref(planes[i]));
        }

        for (auto i : std::views::indices(6)) {
            workerThreads[i].join();
        }

        decltype(Plane::points)::size_type numPoints{}; 
        for (auto i : std::views::indices(6)) {
            numPoints += planes[i].points.size();
        }
        points.reserve(numPoints);
        for (auto i : std::views::indices(6)) {
            spdlog::info("Plane {} at address {}: {}", i+1, static_cast<void*>(&planes[i]), std::format("{}", planes[i]));
            std::ranges::move(planes[i].points, std::back_inserter(points));
        }
        dataReady.store(true);
    }

}
