#include <iostream>
#include <string>
#include <stdexcept>

#include "h3.h"

int main(int argc, const char* argv[]) {
    try {
        if (argc == 1) {
            std::cout << "No option!\n";
            return 0;
        }

        const std::string arg1 = argv[1];
        const bool isHelp = (arg1 == "-h" || arg1 == "--help");
        const bool isEnc = (arg1 == "-e" || arg1 == "--encrypt");
        const bool isDec = (arg1 == "-d" || arg1 == "--decrypt");

        if (argc > 3) {
            std::cout << "Too many options!\n";
            return 0;
        }
        if (isHelp && argc > 2) {
            std::cout << "Too many options!\n";
            return 0;
        }

        if (!isHelp && !isEnc && !isDec) {
            std::cout << "Invalid option!\n";
            return 0;
        }

        if (isHelp) {
            printHelp();
            return 0;
        }

        bool isCompact = true;
        if (argc == 3) {
            const std::string arg2 = argv[2];
            if (arg2 == "-c" || arg2 == "--compact") {
                isCompact = true;
            } else if (arg2 == "-s" || arg2 == "--sparse") {
                isCompact = false;
            } else {
                std::cout << "Invalid option!\n";
                return 0;
            }
        }

        std::string input;
        if (!std::getline(std::cin, input)) {
            return 0;
        }

        input = trimString(input);

        if (input.empty()) {
            std::cout << "\n";
            return 0;
        }

        if (isEnc) {
            encryptMessage(input, isCompact);
        } else if (isDec) {
            decryptMessage(input, isCompact);
        }
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return 0;
    } catch (...) {
        std::cout << "Unknown error occurred.\n";
        return 0;
    }
    return 0;
}
