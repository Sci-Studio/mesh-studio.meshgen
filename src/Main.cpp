#include "MeshGen.hpp"

#include <iostream>
#include <quill/LogMacros.h>
#include <quill/SimpleSetup.h>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: mesh-gen <output_path>\n";
        return 1;
    }

    auto* logger = quill::simple_logger();
    LOG_INFO(logger, "Mesh Generation Started");

    return generateMesh(argv[1]);
}
