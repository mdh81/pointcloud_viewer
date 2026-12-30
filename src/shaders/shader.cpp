#include "shader.h"
#include "spdlog/spdlog.h"
#include "GL/gl.h"
#include "GLES3/gl3.h"
#include "../util.h"
#include <fstream>
#include <string_view>

namespace point_cloud_viewer {

    namespace {
        static constexpr auto MaxBufferLength {512 * 1024};
        static char Buffer[MaxBufferLength];
    }

    bool Shader::load() {
        if (!program) {
            srcs.vertSrc = read(params.parentDir/params.vertName);
            srcs.fragSrc = read(params.parentDir/params.fragName);
            return link();
        } else {
            spdlog::warn("{}: Shader was previously loaded", __PRETTY_FUNCTION__);
            return true;
        }
    }

    std::string Shader::read(std::filesystem::path const& shaderSource) {
        std::ifstream ifs(shaderSource, std::ios::binary);
        ifs.seekg(0, std::ios::end);
        auto numBytes = ifs.tellg();
        ifs.seekg(0, std::ios::beg);
        std::string buffer(numBytes, ' '); 
        ifs.read(buffer.data(), numBytes);
        return buffer;
    }

    bool Shader::compile(Type const type) {
        auto shaderId = glCreateShader(type == Type::Vertex ? 
                GL_VERTEX_SHADER : 
                GL_FRAGMENT_SHADER);
        if (!shaderId) {
            spdlog::error("{}: Failed to create {} shader", __PRETTY_FUNCTION__, type == Type::Vertex ? "Vertex" : "Fragment");
        }
        const char* vertShaderSource = type == Type::Vertex ? 
            srcs.vertSrc.c_str() :
            srcs.fragSrc.c_str();
        glShaderSource(shaderId, 1, &vertShaderSource, nullptr);
        glCompileShader(shaderId);
        auto errorCode = glGetError();
        GLint retCode{};
        glGetShaderiv(shaderId, GL_COMPILE_STATUS, &retCode);
        if (errorCode != GL_NO_ERROR || retCode != GL_TRUE) {
            error(errorCode, shaderId, type);
            return false;
        } else if (type == Type::Vertex) { 
            params.vertId = shaderId;
        } else {
            params.fragId = shaderId;
        }
        return true;
    }

    bool Shader::link() {
        if (compile(Type::Vertex) && compile(Type::Fragment)) {
            program = glCreateProgram();
            if (!program) {
                spdlog::error("{}: Call to glCreateProgram failed", __PRETTY_FUNCTION__);
                return false;
            }
            glAttachShader(*program, params.vertId);
            checkGlStatus();
            glAttachShader(*program, params.fragId);
            checkGlStatus();
            glLinkProgram(*program);
            checkGlStatus();
            return true;
        }
        return false;
    }

    void Shader::error(GLenum const errorCode, GLuint shaderId, Type const type) {
        GLsizei bufferLen;
        glGetShaderInfoLog(shaderId, MaxBufferLength, &bufferLen, Buffer);
        std::string_view shaderLog{Buffer, static_cast<size_t>(bufferLen)};
        spdlog::error("{}: Failed to compile shader {}. Shader compilation log:\n{}", 
                __PRETTY_FUNCTION__,
                (params.parentDir/(type == Type::Vertex ? params.vertName : params.fragName)).string(),
                shaderLog);
    }


}
