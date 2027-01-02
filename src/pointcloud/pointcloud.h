#pragma once

#include <atomic>
#include <vector>
#include "bounds.h"
#include "common.h"
#include "gl/gl.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/vec4.hpp"
#include "shaders/shader.h"

namespace point_cloud_viewer {

class PointCloud {
  protected:
    static constexpr auto PCVertexAttributeName{"positionAndColor"};
    static constexpr auto ModelViewMatrix{"modelView"};
    static constexpr auto ProjectionMatrix{"projection"};
    static constexpr auto PointSize{"pointSize"};
    static constexpr auto PointSizeInPixels{3.F};
    Shader shader;
    std::vector<glm::vec4> points;
    std::optional<bool> dataTransfered;
    std::atomic<bool> dataReady{};
    GLuint vao;
    inline static std::string error;
    VoidOrError shaderProgram();
    VoidOrError vertexDataToGpu();
    VoidOrError transformsToGpu(glm::mat4x4 const &viewTransform,
                                glm::mat4x4 const &projectionTransform);
    uint32_t numPoints{};
    std::optional<Bounds> bnds;

  public:
    VoidOrError draw(glm::mat4x4 const &viewTransform,
                     glm::mat4x4 const &projectionTransform);
    Bounds bounds();
    [[nodiscard]] bool ready() const;
    void setUpToDate();
    void setBounds(Bounds const &);
    virtual ~PointCloud() = default;
};

} // namespace point_cloud_viewer
