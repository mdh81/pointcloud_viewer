#include "pointcloud.h"
#include "GLES3/gl3.h"
#include "../util.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <expected>

namespace point_cloud_viewer {

    VoidOrError PointCloud::shaderProgram() {
        callMemFuncAndCheckError(Shader::load, shader);
        auto progId = shader.program();
        if (!progId) {
            error = std::format("{}:{} Shader program not created yet!", __PRETTY_FUNCTION__, __LINE__);
            return std::unexpected{error};
        }

        glCall(glUseProgram, *progId);
        return {};
    }

    VoidOrError PointCloud::vertexDataToGpu() {
        
        if (!dataReady.load() || dataTransfered && *dataTransfered) return {}; 

        dataTransfered = std::make_optional<bool>(false);

        glCall(glGenVertexArrays, 1, &vao);
        glCall(glBindVertexArray, vao);
        GLuint vbo;
        glCall(glGenBuffers, 1, &vbo);
        glCall(glBindBuffer, GL_ARRAY_BUFFER, vbo);
        glCall(glBufferData, GL_ARRAY_BUFFER, sizeof(glm::vec4) * points.size(), points.data(), GL_STATIC_DRAW);
        std::vector<glm::vec4>{}.swap(points);
        
        glGetCall(glGetAttribLocation, vertexDataLoc, *shader.program(), PCVertexAttributeName);
        if (vertexDataLoc == -1) {
            error = std::format("{}: {} {} is not a valid attribute index", __PRETTY_FUNCTION__, __LINE__, PCVertexAttributeName);
            return std::unexpected{error};
        }
        glCall(glEnableVertexAttribArray, vertexDataLoc);
        glCall(glVertexAttribPointer,
               vertexDataLoc,    // attrib loc
               4,                // num comps
               GL_FLOAT,         // type
               false,            // normalized 
               sizeof(glm::vec4),// stride
               nullptr           // offset into buffer
        );

        glGetCall(glGetUniformLocation, ptSizeLoc, *shader.program(), PointSize);
        if (ptSizeLoc == -1) {
            error = std::format("{}: {} {} is not a valid attribute index", __PRETTY_FUNCTION__, __LINE__, PointSize);
            return std::unexpected{error};
        }
        glCall(glUniform1f, ptSizeLoc, PointSizeInPixels);

        dataTransfered = true;
        return {};
    }

    VoidOrError PointCloud::transformsToGpu(glm::mat4x4 const& viewTransform, glm::mat4x4 const& projectionTransform) {
        glGetCall(glGetUniformLocation, modelViewLoc, *shader.program(), ModelViewMatrix);
        if (modelViewLoc == -1) {
            error = std::format("{}: {} {} is not a valid attribute name", __PRETTY_FUNCTION__, __LINE__, ModelViewMatrix);
            return std::unexpected{error};
        }
        glCall(glUniformMatrix4fv, 
               modelViewLoc,                  // attrib loc 
               1,                             // num matrices
               GL_FALSE,                      // transpose
               glm::value_ptr(viewTransform)  // pointer to data
        );

        glGetCall(glGetUniformLocation, projLoc, *shader.program(), ProjectionMatrix);
        if (projLoc == -1) {
            error = std::format("{}: {} {} is not a valid attribute index", __PRETTY_FUNCTION__, __LINE__, ProjectionMatrix);
            return std::unexpected{error};
        }
        glCall(glUniformMatrix4fv, 
               projLoc,                             // attrib loc 
               1,                                   // num matrices
               GL_FALSE,                            // transpose
               glm::value_ptr(projectionTransform)  // pointer to data
        );

        return {};
    }

    VoidOrError PointCloud::draw(glm::mat4x4 const& viewTransform, glm::mat4x4 const& projectionTransform) {
        if (dataReady.load()) {
            callAndCheckError(shaderProgram);
            callAndCheckError(vertexDataToGpu); 
            callAndCheckError(transformsToGpu, viewTransform, projectionTransform);
        } else {
            spdlog::error("Waiting for point cloud data to be ready...");
        }
        return {};
    }
    

}
