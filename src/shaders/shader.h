#pragma once
#include <filesystem>
#include <string_view>
#include <GL/gl.h>

namespace point_cloud_viewer {

    class Shader {
        public:
            void load();

        private:
            struct Params {
                inline static const std::filesystem::path parentDir {"/shaders"};
                static constexpr std::string_view vertName {"point.vert"};
                static constexpr std::string_view fragName {"point.frag"};
                GLuint vertId;
                GLuint fragId;
            };
            struct Source {
                std::string vertSrc;
                std::string fragSrc;
            };
            Params params;
            Source srcs;
            std::string read(std::filesystem::path const&);
            void compile();
    };

}
