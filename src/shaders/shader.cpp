#include "shader.h"
#include "spdlog/spdlog.h"
#include <fstream>
#include <print>

namespace point_cloud_viewer {

    void Shader::load() {
        srcs.vertSrc = read(params.parentDir/params.vertName);
        srcs.fragSrc = read(params.parentDir/params.fragName);

        spdlog::error("{}: Vertex Shader = {}", __PRETTY_FUNCTION__, srcs.vertSrc);
        spdlog::error("{}: Fragment Shader = {}", __PRETTY_FUNCTION__, srcs.fragSrc);
    }

    std::string Shader::read(std::filesystem::path const& shaderSource) {

        std::ifstream ifs(shaderSource, std::ios::binary);
        ifs.seekg(0, std::ios::end);
        auto numBytes = ifs.tellg();
        std::println("File = {} Size = {}", shaderSource.string(), (uint64_t)(numBytes));
        ifs.seekg(0, std::ios::beg);
        std::string buffer(numBytes, ' '); 
        ifs.read(buffer.data(), numBytes);
        return buffer;

    }

}
