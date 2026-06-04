#include <iostream>
#include <string>
#include <sstream>

#include "h3.h"

void printHelp() {
  std::cout
      << "Encrypt or decrypt a message using the Polybius Square cipher.\n"
      << "Usage: ./h3 <command> [outputMode]\n"
      << "Commands:\n"
      << "\t-e, --encrypt\tEncrypt a message\n"
      << "\t-d, --decrypt\tDecrypt a message\n"
      << "Output modes:\n"
      << "\t-c, --compact\tProcess the message without spaces\n"
      << "\t-s, --sparse\tProcess the message with spaces\n";
}

std::string trimString(const std::string& str) {
    const std::string whitespace = " \t\n\r\f\v";
    const size_t first = str.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }
    const size_t last = str.find_last_not_of(whitespace);
    return str.substr(first, last - first + 1);
}

std::string encodeChar(char ch) {
    if (ch == ' ') {
        return "000";
    }
    if (ch == 'J') {
        return "100";
    }
    if (ch == 'j') {
        return "200";
    }

    for (int row = 0; row < kGridSize; ++row) {
        for (int col = 0; col < kGridSize; ++col) {
            if (kUppercaseSquare[row][col] == ch) {
                return "1" + std::to_string(row + 1) + std::to_string(col + 1);
            }
            if (kLowercaseSquare[row][col] == ch) {
                return "2" + std::to_string(row + 1) + std::to_string(col + 1);
            }
        }
    }
    return "";
}

char decodeBlock(const std::string& block) {
    if (block == "000") {
        return ' ';
    }
    if (block == "100") {
        return 'J';
    }
    if (block == "200") {
        return 'j';
    }

    const int type = block.at(0) - '0';
    const int row = block.at(1) - '0' - 1;
    const int col = block.at(2) - '0' - 1;

    if (type == 1) {
        return kUppercaseSquare[row][col];
    }
    return kLowercaseSquare[row][col];
}

void encryptMessage(const std::string& input, bool isCompact) {
    std::string result;
    for (size_t i = 0; i < input.length(); ++i) {
        result += encodeChar(input.at(i));
        if (!isCompact && i != input.length() - 1) {
            result += " ";
        }
    }
    std::cout << result << "\n";
}

void decryptMessage(const std::string& input, bool isCompact) {
    std::string result;
    if (isCompact) {
        for (size_t i = 0; i < input.length(); i += 3) {
            result += decodeBlock(input.substr(i, 3));
        }
    } else {
        std::stringstream stream(input);
        std::string block;
        while (stream >> block) {
            result += decodeBlock(block);
        }
    }
    std::cout << result << "\n";
}
