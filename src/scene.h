#pragma once

#include <memory>
#include <vector>
#include "bounds.h"
#include "pointcloud/pointcloud.h"

namespace point_cloud_viewer {

class Scene {

  public:
    VoidOrError draw(glm::mat4 const &modelViewMatrix,
                     glm::mat4 const &projectionMatrix);
    void add(std::unique_ptr<PointCloud> &);
    VoidOrError init();
    Bounds bounds();

  private:
    std::vector<std::unique_ptr<PointCloud>> pointclouds;
    bool useDemoData{true};
    std::optional<std::jthread> worker;
    Shader shader;
    inline static bool dirty{};
};

} // namespace point_cloud_viewer
