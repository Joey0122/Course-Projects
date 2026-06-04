#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "h2.h"

int main() {
    try {
        Library lib = initLibrary();
        std::string command;

        while (std::cin >> command) {
            if (command == "ADD") {
                std::string title;
                std::string author;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, title);
                std::getline(std::cin, author);
                addBook(lib, title, author);

            } else if (command == "BORROW") {
                int bookID = 0;
                std::cin >> bookID;
                borrowBook(lib, bookID);

            } else if (command == "RETURN") {
                int bookID = 0;
                std::cin >> bookID;
                returnBook(lib, bookID);

            } else if (command == "PRINT") {
                printLibrary(lib);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
