#include <GL/gl.h>
#include <numbers>
#include <optional>
#include "viewer.h"
#include "GLES3/gl3.h"
#include "common.h"
#include "emscripten/emscripten.h"
#include "emscripten/html5.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "shaders/shader.h"
#include "spdlog/common.h"
#include "spdlog/spdlog.h"
#include "webgl/webgl2.h"

namespace point_cloud_viewer {

static auto constexpr UseBrowserRequestAnimationFrameCadence{-1};
static auto constexpr SimulateInfiniteLoop{true};
static auto constexpr HtmlCanvasElementName{"#viewer-canvas"};

bool Viewer::initGl() {
    EmscriptenWebGLContextAttributes attrs;
    emscripten_webgl_init_context_attributes(&attrs);
    attrs.majorVersion = 2;
    attrs.depth = 1;
    attrs.stencil = 1;
    attrs.antialias = 1;
    double w{}, h{};
    emscripten_get_element_css_size(HtmlCanvasElementName, &width, &height);
    pixelratio = emscripten_get_device_pixel_ratio();
    emscripten_set_canvas_element_size(
        HtmlCanvasElementName,
        static_cast<int32_t>(std::round(width * pixelratio)),
        static_cast<int32_t>(std::round(height * pixelratio)));
    resize = true;
    bool contextCreated{};
    if (emscriptenWebGlContext =
            emscripten_webgl_create_context(HtmlCanvasElementName, &attrs);
        *emscriptenWebGlContext > 0) {
        auto res =
            emscripten_webgl_make_context_current(*emscriptenWebGlContext);
        contextCreated =
            res == EMSCRIPTEN_RESULT_SUCCESS &&
            emscripten_webgl_get_current_context() == *emscriptenWebGlContext;
    }
    if (!contextCreated) {
        spdlog::error("{}: Failed to create webgl context",
                      __PRETTY_FUNCTION__);
    }
    return contextCreated;
}

void Viewer::start() {
    if (!emscriptenWebGlContext) {
        spdlog::set_level(spdlog::level::err);
        spdlog::info("Starting point cloud viewer");
        emscripten_set_resize_callback(
            EMSCRIPTEN_EVENT_TARGET_WINDOW, nullptr, false,
            [](int, EmscriptenUiEvent const *event, void *) {
                width = event->windowInnerWidth;
                height = event->windowInnerHeight;
                emscripten_set_canvas_element_size(
                    HtmlCanvasElementName,
                    static_cast<int32_t>(round(width * pixelratio)),
                    static_cast<int32_t>(round(height * pixelratio)));
                resize = true;
                return true;
            });
        if (initGl() && scene.init()) {
            emscripten_set_main_loop([]() { Viewer{}.draw(); },
                                     UseBrowserRequestAnimationFrameCadence,
                                     SimulateInfiniteLoop);
        }
    }
}

void Viewer::animate() {
    static auto rot{0.F}, rotInc{.5F},
        degreesToRad{static_cast<float>(std::numbers::pi / 180)};
    auto rotRad = rot * degreesToRad;
    modelViewMatrix = glm::rotate(glm::mat4{1.F}, rotRad, glm::vec3{0, 1, 0}) *
                      glm::rotate(glm::mat4{1.F}, 120.F * degreesToRad,
                                  glm::vec3{1.F, 0.F, 0.F}) *
                      glm::scale(glm::mat4{1.F}, glm::vec3{.5F});
    rot += rotInc;
    if (rot > 360.F) {
        rot = 0.F;
    }
}

void Viewer::projection() {
    auto bounds = Bounds::enclose(scene.bounds());
    if (bounds.valid()) {
        // TODO: znear and zfar are absolute distances
        // what about handedness
        // what about the glm macros or macro looking things in documentation
        auto aspectRatio = static_cast<float>(height / width);
        projectionMatrix =
            glm::ortho(bounds.min.x, bounds.max.x, bounds.min.y * aspectRatio,
                       bounds.max.y * aspectRatio, bounds.min.z, bounds.max.z);
    }
}

void Viewer::draw() {
    static bool error{};
    if (error)
        return;
    glClearColor(BackgroundColor.r, BackgroundColor.g, BackgroundColor.b,
                 BackgroundColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (resize) {
        glViewport(0, 0, static_cast<GLsizei>(std::round(width * pixelratio)),
                   static_cast<GLsizei>(std::round(height * pixelratio)));
        GLint viewport[4];
        glGetIntegerv(GL_VIEWPORT, viewport);
        spdlog::info("Viewport resized to w = {} h = {}", viewport[2],
                     viewport[3]);
        resize = false;
    }
    if (animated)
        animate();
    projection();
    if (!scene.draw(modelViewMatrix, projectionMatrix)) {
        spdlog::error("Failed to draw demo point cloud. Review prior error "
                      "messages...");
        error = true;
    }
}

} // namespace point_cloud_viewer
