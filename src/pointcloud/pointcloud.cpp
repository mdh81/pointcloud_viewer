#include <emscripten/emscripten.h>
#include <expected>
#include <thread>
#include "pointcloud.h"
#include "GLES3/gl3.h"
#include "common.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/gtc/type_ptr.hpp"

namespace point_cloud_viewer {

VoidOrError PointCloud::shaderProgram() {
    callMemFuncAndCheckError(Shader::load, shader);
    auto progId = shader.program();
    if (!progId) {
        error = std::format("{}:{} Shader program not created yet!",
                            __PRETTY_FUNCTION__, __LINE__);
        return std::unexpected{error};
    }

    glCall(glUseProgram, *progId);
    return {};
}

VoidOrError PointCloud::vertexDataToGpu() {

    if (!dataReady.load() || (dataTransfered && *dataTransfered))
        return {};

    dataTransfered = std::make_optional<bool>(false);

    glCall(glGenVertexArrays, 1, &vao);
    glCall(glBindVertexArray, vao);
    GLuint vbo;
    glCall(glGenBuffers, 1, &vbo);
    glCall(glBindBuffer, GL_ARRAY_BUFFER, vbo);
    glCall(glBufferData, GL_ARRAY_BUFFER, sizeof(glm::vec4) * points.size(),
           points.data(), GL_STATIC_DRAW);

    numPoints = points.size();
    std::vector<glm::vec4>{}.swap(points);

    glGetCall(glGetAttribLocation, vertexDataLoc, *shader.program(),
              PCVertexAttributeName);
    if (vertexDataLoc == -1) {
        error =
            std::format("{}: {} {} is not a valid attribute index",
                        __PRETTY_FUNCTION__, __LINE__, PCVertexAttributeName);
        return std::unexpected{error};
    }
    glCall(glEnableVertexAttribArray, vertexDataLoc);
    glCall(glVertexAttribPointer,
           vertexDataLoc,     // attrib loc
           4,                 // num comps
           GL_FLOAT,          // type
           false,             // normalized
           sizeof(glm::vec4), // stride
           nullptr            // offset into buffer
    );

    glGetCall(glGetUniformLocation, ptSizeLoc, *shader.program(), PointSize);
    if (ptSizeLoc == -1) {
        error = std::format("{}: {} {} is not a valid uniform name",
                            __PRETTY_FUNCTION__, __LINE__, PointSize);
        return std::unexpected{error};
    }
    glCall(glUniform1f, ptSizeLoc,
           PointSizeInPixels * emscripten_get_device_pixel_ratio());

    dataTransfered = true;
    return {};
}

VoidOrError
PointCloud::transformsToGpu(glm::mat4x4 const &viewTransform,
                            glm::mat4x4 const &projectionTransform) {
    glGetCall(glGetUniformLocation, modelViewLoc, *shader.program(),
              ModelViewMatrix);
    if (modelViewLoc == -1) {
        error = std::format("{}: {} {} is not a valid attribute name",
                            __PRETTY_FUNCTION__, __LINE__, ModelViewMatrix);
        return std::unexpected{error};
    }
    glCall(glUniformMatrix4fv,
           modelViewLoc,                 // attrib loc
           1,                            // num matrices
           GL_FALSE,                     // transpose
           glm::value_ptr(viewTransform) // pointer to data
    );

    glGetCall(glGetUniformLocation, projLoc, *shader.program(),
              ProjectionMatrix);
    if (projLoc == -1) {
        error = std::format("{}: {} {} is not a valid attribute index",
                            __PRETTY_FUNCTION__, __LINE__, ProjectionMatrix);
        return std::unexpected{error};
    }
    glCall(glUniformMatrix4fv,
           projLoc,                            // attrib loc
           1,                                  // num matrices
           GL_FALSE,                           // transpose
           glm::value_ptr(projectionTransform) // pointer to data
    );

    return {};
}

VoidOrError PointCloud::draw(glm::mat4x4 const &viewTransform,
                             glm::mat4x4 const &projectionTransform) {
    if (dataReady.load()) {
        callAndCheckError(shaderProgram);
        callAndCheckError(vertexDataToGpu);
        callAndCheckError(transformsToGpu, viewTransform, projectionTransform);
        glCall(glBindVertexArray, vao);
        glCall(glDrawArrays, GL_POINTS, 0, numPoints);
    } else {
        spdlog::info("Waiting for point cloud data to be ready...");
    }
    return {};
}

void PointCloud::setBounds(Bounds const &bounds) { bnds.emplace(bounds); }

Bounds PointCloud::bounds() {
    if (!dataReady.load())
        return {};
    if (!bnds) {
        spdlog::error("Point cloud bounds not set. Bounds calculation is an "
                      "offline/backend operation");
        return bnds.emplace();
    } else {
        return *bnds;
    }
}

bool PointCloud::ready() const { return dataReady.load(); }

} // namespace point_cloud_viewer
