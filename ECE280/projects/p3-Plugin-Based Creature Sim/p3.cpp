#include <cstdlib>
#include <iostream>
#include <string>

#include "simulation.h"

int main(int argc, const char *argv[]) {
    try {
        if (argc < 4) {
            std::cout << "Error: Missing arguments!\n";
            std::cout << "Usage: ./p3 <species-summary> <world-file> <rounds> [v|verbose]\n";
            return 0;
        }
        constexpr int DECIMAL_BASE = 10;
        const int rounds = static_cast<int>(std::strtol(argv[3], nullptr, DECIMAL_BASE));
        if (rounds < 0) {
            std::cout << "Error: Number of simulation rounds is negative!\n";
            return 0;
        }

        bool verbose = false;
        constexpr int EXPECTED_ARGS_WITH_VERBOSE = 5;
        if (argc >= EXPECTED_ARGS_WITH_VERBOSE) {
            const std::string vflag = argv[4];
            if (vflag == "v" || vflag == "verbose") {
                verbose = true;
            }
        }

        initPluginRegistry();

        world_t world;
        if (!initWorld(world, argv[1], argv[2])) {
            return 0;
        }

        runSimulation(world, rounds, verbose);

        return 0;
    } catch (...) {
        return 0;
    }
}
