#include "shader.h"
#include "spdlog/spdlog.h"
#include "GL/gl.h"
#include "GLES3/gl3.h"
#include "../util.h"
#include <expected>
#include <fstream>
#include <string_view>

namespace point_cloud_viewer {

    namespace {
        static constexpr auto MaxBufferLength {512 * 1024};
        static char Buffer[MaxBufferLength];
    }

    VoidOrError Shader::load() {
        if (!prg) {
            srcs.vertSrc = read(params.parentDir/params.vertName);
            srcs.fragSrc = read(params.parentDir/params.fragName);
            return link();
        }
        return {};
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

    VoidOrError Shader::compile(Type const type) {
        glGetCall(glCreateShader, shaderId, type == Type::Vertex ? 
                GL_VERTEX_SHADER : 
                GL_FRAGMENT_SHADER);
        if (!shaderId) {
            err.emplace(std::format("Failed to create {} shader", type == Type::Vertex ? "Vertex" : "Fragment"));
            spdlog::error("{}: {} {}", __PRETTY_FUNCTION__, __LINE__, *err);
            return std::unexpected{*err};
        }
        const char* vertShaderSource = type == Type::Vertex ? 
            srcs.vertSrc.c_str() :
            srcs.fragSrc.c_str();
        glCall(glShaderSource, shaderId, 1, &vertShaderSource, nullptr);
        glCall(glCompileShader, shaderId);
        GLint retCode{};
        glCall(glGetShaderiv, shaderId, GL_COMPILE_STATUS, &retCode);
        if (retCode != GL_TRUE) {
            return error(retCode, shaderId, type);
        } else if (type == Type::Vertex) { 
            params.vertId = shaderId;
        } else {
            params.fragId = shaderId;
        }
        return {};
    }

    VoidOrError Shader::link() {
        callAndCheckError(compile, Type::Vertex);
        callAndCheckError(compile, Type::Fragment);
        glGetCall(glCreateProgram, progId);
        prg.emplace(progId);
        glCall(glAttachShader, progId, params.vertId);
        glCall(glAttachShader, progId, params.fragId);
        glCall(glLinkProgram, progId);
        return {};
    }

    std::unexpected<std::string> Shader::error(GLenum const errorCode, GLuint shaderId, Type const type) {
        GLsizei bufferLen;
        glGetShaderInfoLog(shaderId, MaxBufferLength, &bufferLen, Buffer);
        std::string_view shaderLog{Buffer, static_cast<size_t>(bufferLen)};
        spdlog::error("{}: Failed to compile shader {}. Shader compilation log:\n{}", 
                __PRETTY_FUNCTION__,
                (params.parentDir/(type == Type::Vertex ? params.vertName : params.fragName)).string(),
                shaderLog);
        err.emplace(shaderLog);
        return std::unexpected{*err};
    }


}
