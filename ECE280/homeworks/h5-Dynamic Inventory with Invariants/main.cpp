#include <cctype>
#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <sstream>
#include <memory>
#include "h5.h"

namespace {

void readLine(std::string &inputStr) {
    if (!std::getline(std::cin, inputStr)) {
        return;
    }
    if (!inputStr.empty() && inputStr.back() == '\r') {
        inputStr.pop_back();
    }
}
void flushLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void handleStreamError() {
    std::cin.clear();
    flushLine();
}

std::unique_ptr<bookInventory> initializeInventory(const std::string& cmd) {
    if (cmd != "INIT") {
        return nullptr;
    }
    std::string restOfLine;
    readLine(restOfLine);

    std::istringstream iss(restOfLine);
    int requestedSize = 0;

    if (iss >> requestedSize) {
        return std::make_unique<bookInventory>(requestedSize);
    }

    return std::make_unique<bookInventory>();
}

void handleAdd(bookInventory* inv) {
    flushLine();
    std::string bookTitle;
    std::string bookAuthor;
    readLine(bookTitle);
    readLine(bookAuthor);
    inv->addBook(Book(bookTitle, bookAuthor));
}

void handleRemove(bookInventory* inv) {
    int bookId = 0;
    if (std::cin >> bookId) {
        inv->removeBook(bookId);
    } else {
        handleStreamError();
    }
}

void handleSetBook(bookInventory* inv) {
    int bookId = 0;
    if (std::cin >> bookId) {
        flushLine();
        std::string bookTitle;
        std::string bookAuthor;
        readLine(bookTitle);
        readLine(bookAuthor);
        inv->setBook(Book(bookTitle, bookAuthor), bookId);
    } else {
        handleStreamError();
    }
}

void processCommand(const std::string& command, bookInventory* inv) {
    if (command == "ADD") {
        handleAdd(inv);
    } else if (command == "REMOVE") {
        handleRemove(inv);
    } else if (command == "PRINT") {
        inv->printInventory();
    } else if (command == "REPOK") {
        std::cout << (inv->repOK() ? "true" : "false") << "\n";
    } else if (command == "GET_NUM") {
        std::cout << inv->getNumBooks() << "\n";
    } else if (command == "IS_EMPTY") {
        std::cout << (inv->isEmpty() ? "true" : "false") << "\n";
    } else if (command == "GET_SIZE") {
        std::cout << inv->getSize() << "\n";
    } else if (command == "SET_NUM") {
        unsigned int numCount = 0;
        if (std::cin >> numCount) {
            inv->setNumBooks(numCount);
        } else {
            handleStreamError();
        }
    } else if (command == "SET_EMPTY") {
        int emptyFlag = 0;
        if (std::cin >> emptyFlag) {
            inv->setEmpty(emptyFlag != 0);
        } else {
            handleStreamError();
        }
    } else if (command == "SET_BOOK") {
        handleSetBook(inv);
    }
}
}  // namespace

int main() {
    try {
        std::string command;
        if (!(std::cin >> command)) {
            return 0;
        }

        std::unique_ptr<bookInventory> inventory;

        try {
            inventory = initializeInventory(command);
        } catch (const Exception& e) {
            std::cout << e.what() << "\n";
            return 0;
        }

        if (!inventory) {
            return 0;
        }

        while (std::cin >> command) {
            try {
                processCommand(command, inventory.get());
            } catch (const Exception& e) {
                std::cout << e.what() << "\n";
            }
        }
    } catch (const std::exception&) {
        return 0;
    } catch (...) {
        return 0;
    }

    return 0;
}
