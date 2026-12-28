#pragma once

#include <optional>
#include <cstdint>
#include "glm/vec4.hpp"

namespace point_cloud_viewer {

    class Viewer {
        public:
            void start();
            void draw() const;

        private:
            inline static std::optional<uint64_t> emscriptenWebGlContext;
            static constexpr glm::vec4 BackgroundColor{0x25 / 255., 0x22 / 255.F, 0x21 / 255.F, 1.F};
            [[nodiscard]] bool initGl();
    };

}
