#include "viewer.h"
#include "emscripten/emscripten.h"
#include "emscripten/html5.h"
#include "pointcloud/demo.h"
#include "webgl/webgl2.h"
#include "spdlog/common.h"
#include "spdlog/spdlog.h"
#include "shaders/shader.h"
#include "GLES3/gl3.h"
#include <optional>

namespace point_cloud_viewer {

    static auto constexpr UseBrowserRequestAnimationFrameCadence{-1};
    static auto constexpr SimulateInfiniteLoop{true}; 

    bool Viewer::initGl() {
        EmscriptenWebGLContextAttributes attrs;
        emscripten_webgl_init_context_attributes(&attrs); 
        attrs.majorVersion = 2;
        attrs.depth = 1;
        attrs.stencil = 1;
        attrs.antialias = 1;

        bool contextCreated{};
        if (emscriptenWebGlContext = emscripten_webgl_create_context("#viewer-canvas", &attrs);
            *emscriptenWebGlContext > 0) {    
            auto res = emscripten_webgl_make_context_current(*emscriptenWebGlContext);
            contextCreated = res == EMSCRIPTEN_RESULT_SUCCESS && 
                emscripten_webgl_get_current_context() == *emscriptenWebGlContext;
        }
        if (!contextCreated) {
            spdlog::error("{}: Failed to create webgl context", __PRETTY_FUNCTION__);
        }
        return contextCreated;
    }

    void Viewer::start() {
        if (!emscriptenWebGlContext) {
            spdlog::set_level(spdlog::level::err);
            spdlog::info("Starting point cloud viewer");
            if (initGl() && shader.load()) {
                if (useDemoData) { generateDemoData(); };
                emscripten_set_main_loop(
                        []() { Viewer{}.draw(); }, 
                        UseBrowserRequestAnimationFrameCadence, SimulateInfiniteLoop
                );
            }
        }
    }
    
    void Viewer::generateDemoData() {
        demoData.emplace();
        worker.emplace(std::ref(*demoData));
    }
    

    void Viewer::draw() {
        glClearColor(BackgroundColor.r, BackgroundColor.g, BackgroundColor.b, BackgroundColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (useDemoData) {
            auto status = demoData->draw(glm::mat4{}, glm::mat4{});
            if (!status) {
                spdlog::error("Failed to draw demo point cloud. Review prior error messages");
            }
        }
    }

}
