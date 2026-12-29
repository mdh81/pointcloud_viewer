#pragma once

#include "gl/GL.h"
#include "spdlog/spdlog.h"

namespace point_cloud_viewer {

    struct GlStatus {
        GLenum errc;
        
        GlStatus() 
        : errc(glGetError()) {
        }
        
        [[nodiscard]] bool operator()(std::string_view caller, uint32_t lineNum) const {
            auto toStr = [&]() {
                std::string msg;
                switch (errc) {
                    case GL_INVALID_ENUM:
                        msg = "Invalid enum";
                        break;
                    case GL_INVALID_VALUE:
                        msg = "Invalid value";
                        break;
                    case GL_INVALID_OPERATION:
                        msg = "Invalid operation";
                        break;
                    default:
                        msg = std::format("Webgl error. Error code = {}", errc);
                    }
                return msg;
            };
            if (errc != GL_NO_ERROR) {
                spdlog::error("WebGL error in {} at line {}. Gl error = {}", caller, lineNum, toStr());
                return false;
            }
            return true;
        }
    };

    #define checkGlStatus() \
        return GlStatus{}(__PRETTY_FUNCTION__,__LINE__);

}
