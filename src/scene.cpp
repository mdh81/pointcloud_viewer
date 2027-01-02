#include <memory>
#include <ranges>
#include "scene.h"
#include "common.h"
#include "pointcloud/demopointcloud.h"

namespace point_cloud_viewer {

VoidOrError Scene::init() {
    callMemFuncAndCheckError(Shader::load, shader);
    if (useDemoData) {
        auto demoCloud = static_cast<DemoPointCloud *>(
            pointclouds.emplace_back(std::make_unique<DemoPointCloud>()).get());
        worker.emplace(&DemoPointCloud::generate, std::ref(*demoCloud));
    };
    return {};
}

void Scene::add(std::unique_ptr<PointCloud> &pointCloud) {
    pointclouds.emplace_back(std::move(pointCloud));
}

VoidOrError Scene::draw(glm::mat4 const &modelViewMatrix,
                        glm::mat4 const &projectionMatrix) {
    for (auto &cloud : pointclouds) {
        callMemFuncAndCheckError(PointCloud::draw, *cloud, modelViewMatrix,
                                 projectionMatrix);
    }
    return {};
}

Bounds Scene::bounds() {
    Bounds sceneBounds{};
    auto isReady = [](auto &cloud) { return cloud->ready(); };
    for (auto &cloud : pointclouds | std::views::filter(isReady)) {
        sceneBounds.add(cloud->bounds());
    }
    return sceneBounds;
}

} // namespace point_cloud_viewer
