#pragma once

#include "../util.h"
#include "../shaders/shader.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/vec4.hpp"
#include "glm/mat4x4.hpp"
#include "gl/gl.h"
#include <atomic>
#include <vector>

namespace point_cloud_viewer {

    class PointCloud {
        protected:
            static constexpr auto PCVertexAttributeName{"positionAndColor"};
            static constexpr auto ModelViewMatrix{"modelView"};
            static constexpr auto ProjectionMatrix{"projection"};
            static constexpr auto PointSize{"pointSize"};
            static constexpr auto PointSizeInPixels{2.F};
            Shader shader;
            std::vector<glm::vec4> points;
            std::optional<bool> dataTransfered;
            std::atomic<bool> dataReady{};
            GLuint vao;
            inline static std::string error;
            VoidOrError shaderProgram();
            VoidOrError vertexDataToGpu();
            VoidOrError transformsToGpu(glm::mat4x4 const& viewTransform,
                                        glm::mat4x4 const& projectionTransform);
        public:
            VoidOrError draw(glm::mat4x4 const& viewTransform,
                             glm::mat4x4 const& projectionTransform);
    };

    
}
