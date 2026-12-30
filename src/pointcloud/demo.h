#pragma once

#include "pointcloud.h"

namespace point_cloud_viewer {

    class DemoPointCloud : public PointCloud {
        public:
            void operator()();
    };

}
