#pragma once

#include <optional>
#include <cstdint>
#include <thread>
#include <vector>
#include "glm/vec4.hpp"
#include "glm/vec3.hpp"
#include "GL/gl.h"

namespace point_cloud_viewer {

    class Viewer {
        public:
            void start();
            void draw();

        private:
            inline static std::optional<uint64_t> emscriptenWebGlContext;
            static constexpr glm::vec4 BackgroundColor{0x25 / 255., 0x22 / 255.F, 0x21 / 255.F, 1.F};
            inline static std::vector<glm::vec4> points;
            inline static bool useDemoData{true};
            inline static std::optional<std::jthread> worker; 
            inline static std::atomic<bool> dataReady{};
            bool dataUploaded{};
            GLuint vao;
            [[nodiscard]] bool initGl();
            void generateDemoData();
            bool sendToGpu();
    };

}
