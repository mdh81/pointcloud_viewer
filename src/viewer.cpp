#include <cstdlib>
#include "spdlog/spdlog.h" 

int main(int argc, char** argv) {
    spdlog::info("Starting point cloud viewer. Running executable {}", argv[0]);
    return EXIT_SUCCESS;
}
