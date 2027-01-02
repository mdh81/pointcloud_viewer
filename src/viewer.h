#pragma once

#include <cstdint>
#include <optional>
#include <vector>
#include "GL/gl.h"
#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
#include "pointcloud/demopointcloud.h"
#include "scene.h"
#include "shaders/shader.h"

namespace point_cloud_viewer {

class Viewer {
  public:
    void start();
    void draw();

  private:
    inline static std::optional<uint64_t> emscriptenWebGlContext;
    static constexpr glm::vec4 BackgroundColor{0x25 / 255., 0x22 / 255.F,
                                               0x21 / 255.F, 1.F};
    inline static std::optional<DemoPointCloud> demoData;
    inline static glm::mat4 modelViewMatrix{1.F};
    inline static glm::mat4 projectionMatrix;
    inline static bool resize{true};
    inline static double pixelratio{1.0};
    inline static double width{};
    inline static double height{};
    inline static Scene scene;
    inline static bool animated{true};
    GLuint vao;
    [[nodiscard]] bool initGl();
    void animate();
    void projection();
};

} // namespace point_cloud_viewer
