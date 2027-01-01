#pragma once

#include "pointcloud.h"

namespace point_cloud_viewer {

class DemoPointCloud : public PointCloud {
  public:
    void generate();
};

} // namespace point_cloud_viewer
