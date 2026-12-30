#pragma once
#include "GL/gl.h"
#include <filesystem>
#include <string_view>
#include <optional>

namespace point_cloud_viewer {

    class Shader {
        public:
            [[nodiscard]] bool load();
            [[nodiscard]] std::optional<GLuint> getProgram() const { return program; }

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
            bool compile(Type);
            bool link();
            void error(GLenum errorCode, GLuint shaderId, Type);
            std::optional<GLuint> program; 
    };

}
