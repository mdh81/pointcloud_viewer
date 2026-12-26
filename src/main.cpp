#include "viewer.h"
#include <cstdlib>

int main(int argc, char** argv) {
    point_cloud_viewer::Viewer{}.start();
    return EXIT_SUCCESS;
}
