#include "h2.h"
#include <iostream>
#include <string>

Library initLibrary() {
    Library lib;
    lib.numBooks = 0;
    return lib;
}

void addBook(Library &lib, const std::string &title, const std::string &author) {
    if (lib.numBooks >= MAX_BOOKS) {
        std::cout << "The library is full.\n";
        return;
    }
    Book newBook;
    newBook.title = title;
    newBook.author = author;
    newBook.isAvailable = true;
    newBook.ID = lib.numBooks + 1;
    lib.books[lib.numBooks] = newBook;
    lib.numBooks++;
}

void borrowBook(Library &lib, int ID) {
    if (ID < 1 || ID > lib.numBooks) {
        std::cout << "Invalid book ID.\n";
        return;
    }

    if (!lib.books[ID - 1].isAvailable) {
        std::cout << "Book " << lib.books[ID - 1].title << " is not available.\n";
        return;
    }

    lib.books[ID - 1].isAvailable = false;
    std::cout << "Book " << lib.books[ID - 1].title << " is borrowed.\n";
}

void returnBook(Library &lib, int ID) {
    if (ID < 1 || ID > lib.numBooks) {
        std::cout << "Invalid book ID.\n";
        return;
    }

    if (lib.books[ID - 1].isAvailable) {
        std::cout << "Book " << lib.books[ID - 1].title << " is already available.\n";
        return;
    }

    lib.books[ID - 1].isAvailable = true;
    std::cout << "Book " << lib.books[ID - 1].title << " is returned.\n";
}

void printLibrary(const Library &lib) {
    if (lib.numBooks == 0) {
        std::cout << "The library is empty.\n";
        return;
    }
    for (int i = 0; i < lib.numBooks; i++) {
        std::cout << "Book ID: " << lib.books[i].ID << "\nTitle: " << lib.books[i].title
                  << "\nAuthor: " << lib.books[i].author << "\nStatus: "
                  << (lib.books[i].isAvailable ? "available" : "not available") << "\n";
    }
}
