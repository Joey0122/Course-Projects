#include "h5.h"
#include <iostream>

bookInventory::bookInventory() : numBooks(0), empty(true), size(MAX_BOOKS) {
    books = new Book[size];
}

bookInventory::bookInventory(int maxBooks) : numBooks(0), empty(true) {
    if (maxBooks < 1 || maxBooks > MAX_BOOKS) {
        throw Exception("Invalid size");
    }
    size = static_cast<unsigned int>(maxBooks);
    books = new Book[size];
}

bookInventory::~bookInventory() {
    delete[] books;
}

void bookInventory::addBook(const Book &book) {
    if (numBooks == size) {
        throw Exception("The inventory is full.");
    }
    books[numBooks] = book;
    numBooks++;
    empty = false;
}

void bookInventory::removeBook(int ID) {
    if (ID < 1 || static_cast<unsigned int>(ID) > numBooks) {
        throw Exception("Invalid book ID.");
    }

    for (unsigned int i = static_cast<unsigned int>(ID) - 1; i < numBooks - 1; ++i) {
        books[i] = books[i + 1];
    }

    books[numBooks - 1] = Book();
    numBooks--;
    empty = (numBooks == 0);
}

void bookInventory::printInventory() const {
    if (empty) {
        throw Exception("The inventory is empty.");
    }
    for (unsigned int i = 0; i < numBooks; ++i) {
        std::cout << "Book ID: " << i + 1 << "\n"
                  << "Title: " << books[i].title << "\n"
                  << "Author: " << books[i].author << "\n";
    }
}

bool bookInventory::repOK() {
    if (size < 1 || size > static_cast<unsigned int>(MAX_BOOKS)) {
        return false;
    }
    if (numBooks > size) {
        return false;
    }
    if (empty != (numBooks == 0)) {
        return false;
    }
    for (unsigned int i = numBooks; i < size; ++i) {
        if (!books[i].title.empty() || !books[i].author.empty()) {
            return false;
        }
    }

    for (unsigned int i = 0; i < numBooks; ++i) {
        if (books[i].title.empty() && books[i].author.empty()) {
            return false;
        }
    }
    return true;
}
