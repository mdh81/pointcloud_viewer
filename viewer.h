#pragma once

#include <cstdlib>

namespace point_cloud_viewer {

    class Viewer {

        public:
            void start();
            void handlePan();
            void handleZoom();
            void handleRotate();
        
        private:
           uint16_t width{1024};
           uint16_t height{768};
    };

}
