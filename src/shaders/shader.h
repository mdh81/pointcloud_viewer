#pragma once
#include "../util.h"
#include "GL/gl.h"
#include <filesystem>
#include <string_view>
#include <optional>

namespace point_cloud_viewer {

    class Shader {
        public:
            VoidOrError load();
            [[nodiscard]] std::optional<GLuint> program() const { return prg; }

        private:
            struct Params {
                inline static const std::filesystem::path parentDir {"/shaders"};
                static constexpr std::string_view vertName {"point.vert"};
                static constexpr std::string_view fragName {"point.frag"};
                GLuint vertId {};
                GLuint fragId {};
            };
            struct Source {
                std::string vertSrc;
                std::string fragSrc;
            };
            enum class Type {
                Vertex,
                Fragment
            };
            Params params;
            Source srcs;
            std::string read(std::filesystem::path const&);
            VoidOrError compile(Type);
            VoidOrError link();
            std::unexpected<std::string> error(GLenum errorCode, GLuint shaderId, Type);
            std::optional<GLuint> prg; 
            std::optional<std::string> err;
    };

}
