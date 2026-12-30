#include "viewer.h"
#include "emscripten/emscripten.h"
#include "emscripten/html5.h"
#include "glm/ext/vector_float3.hpp"
#include "util.h"
#include "webgl/webgl2.h"
#include "spdlog/common.h"
#include "spdlog/spdlog.h"
#include "shaders/shader.h"
#include <GLES3/gl3.h>
#include <algorithm>
#include <optional>
#include <thread>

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
            dataReady.store(false);
            if (initGl() && Shader{}.load()) {
                emscripten_set_main_loop(
                        []() { Viewer{}.draw(); }, 
                        UseBrowserRequestAnimationFrameCadence, SimulateInfiniteLoop
                );
            }
        }
    }

    void Viewer::generateDemoData() {
        spdlog::info("{}: Generating demo data in background thread {}", 
                    __PRETTY_FUNCTION__, threadid());
        std::array<Plane, 6> planes {
            Plane
            {glm::vec3{-10, -10, +10}, glm::vec3{0, 0, +1}},
            {glm::vec3{-10, -10, -10}, glm::vec3{0, 0, -1}},
            {glm::vec3{-10, -10, +10}, glm::vec3{-1, 0, 0}},
            {glm::vec3{+10, -10, +10}, glm::vec3{+1, 0, 0}},
            {glm::vec3{-10, +10, +10}, glm::vec3{0, +1, 0}},
            {glm::vec3{-10, -10, +10}, glm::vec3{0, -1, 0}}
        };
        std::array<std::jthread, 6> workerThreads; 
        for (auto i : std::views::indices(6)) {
            workerThreads[i] = std::jthread(std::ref(planes[i]));
        }

        for (auto i : std::views::indices(6)) {
            workerThreads[i].join();
        }

        decltype(Plane::points)::size_type numPoints{}; 
        for (auto i : std::views::indices(6)) {
            numPoints += planes[i].points.size();
        }
        points.reserve(numPoints);
        for (auto i : std::views::indices(6)) {
            spdlog::error("Plane {} = {}", i+1, std::format("{}", planes[i]));
            std::ranges::move(planes[i].points, std::back_inserter(points));
        }
        dataReady.store(true);
    }

    bool Viewer::sendToGpu() {
        glGenVertexArrays(1, &vao);
        checkGlStatus();
        glBindVertexArray(vao);
        checkGlStatus();
        GLuint vbo;
        glGenBuffers(1, &vbo);
        checkGlStatus();
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        checkGlStatus();
        glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec4) * points.size(), points.data(), GL_STATIC_DRAW);
        checkGlStatus();
        std::vector<glm::vec4>{}.swap(points);
        auto vertexDataIndex = glGetAttribLocation(*Shader{}.getProgram(), "positionAndColor");
        checkGlStatus();
        glVertexAttribPointer(
            vertexDataIndex,  /*attrib index*/
            4,                /*num comps*/
            GL_FLOAT,         /*type*/
            false,            /*normalized*/ 
            sizeof(glm::vec4),/*stride*/
            nullptr           /*offset into buffer*/
        );
        checkGlStatus();
        return true;
    }

    void Viewer::draw() {
        glClearColor(BackgroundColor.r, BackgroundColor.g, BackgroundColor.b, BackgroundColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (useDemoData && !dataReady.load() && !worker) {
            worker = std::make_optional<std::jthread>(&Viewer::generateDemoData, this);
        } else if (useDemoData && dataReady.load() && !dataUploaded) {
            if (!sendToGpu()) {
                spdlog::error("{}: Failed to upload data to gpu", __PRETTY_FUNCTION__);
            }
        }
        // Set transforms

        // Draw
        glUseProgram(*Shader{}.getProgram());
    }

}
