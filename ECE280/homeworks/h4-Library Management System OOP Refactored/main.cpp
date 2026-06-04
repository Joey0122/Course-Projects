#include <iostream>
#include <string>
#include <stdexcept>
#include "h4.h"

namespace {
std::string trim(const std::string& str) {
    const size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

constexpr size_t SET_OFFSET = 4;
constexpr size_t VIEW_OFFSET = 5;
constexpr size_t REMOVE_OFFSET = 7;
constexpr size_t BORROW_OFFSET = 7;
constexpr size_t RETURN_OFFSET = 7;
}  // namespace

int main() {
    try {
        library lib;
        std::string line;

        while (std::getline(std::cin, line)) {
            trim(line);
            if (line.empty()) {
                continue;
            }

            try {
                if (line == "ADD") {
                    std::string title;
                    std::string author;
                    std::getline(std::cin, title);
                    trim(title);
                    std::getline(std::cin, author);
                    trim(author);
                    lib.addBook(Book(title, author));
                } else if (line.find("REMOVE ") == 0) {
                    const int bookID = std::stoi(line.substr(REMOVE_OFFSET));
                    lib.removeBook(bookID);
                } else if (line.find("SEARCH ") == 0) {
                    const std::string rawTitle = line.substr(7);
                    const std::string cleanTitle = trim(rawTitle);
                    if (cleanTitle.empty()) {
                        throw Exception("Book title cannot be empty.");
                    }
                    std::cout << "Book ID: " << lib.searchBook(cleanTitle) << "\n";
                } else if (line.find("SET ") == 0) {
                    const int bookID = std::stoi(line.substr(SET_OFFSET));
                    std::string title;
                    std::string author;
                    std::getline(std::cin, title);
                    trim(title);
                    std::getline(std::cin, author);
                    trim(author);
                    lib.setBook(Book(title, author), bookID);
                } else if (line == "GET_NUM") {
                    std::cout << lib.getNumBooks() << "\n";
                } else if (line.find("VIEW ") == 0) {
                    const int bookID = std::stoi(line.substr(VIEW_OFFSET));
                    const Book book = lib.viewBook(bookID);
                    std::cout << "Book ID: " << bookID << "\n"
                              << "Title: " << book.title << "\n"
                              << "Author: " << book.author << "\n"
                              << "Status: " << (book.isAvailable ? "available" : "not available") << "\n";
                } else if (line.find("BORROW ") == 0) {
                    const int bookID = std::stoi(line.substr(BORROW_OFFSET));
                    const std::string title = lib.viewBook(bookID).title;
                    lib.borrowBook(bookID);
                    std::cout << "Book " << title << " is borrowed.\n";
                } else if (line.find("RETURN ") == 0) {
                    const int bookID = std::stoi(line.substr(RETURN_OFFSET));
                    const std::string title = lib.viewBook(bookID).title;
                    lib.returnBook(bookID);
                    std::cout << "Book " << title << " is returned.\n";
                } else if (line == "LIST_BORROWED") {
                    lib.listBorrowed();
                } else if (line == "PRINT") {
                    lib.printInventory();
                }
            } catch (const Exception &e) {
                std::cout << e.what() << "\n";
            }
        }
    } catch (const std::exception &e) {
        return 1;
    } catch (...) {
        return 1;
    }

    return 0;
}
