#ifndef H2_H
#define H2_H

#include <string>

const int MAX_BOOKS = 10;

struct Book {
    int ID = 0;
    std::string title;
    std::string author;
    bool isAvailable = false;
};

struct Library {
    Book books[MAX_BOOKS];
    int numBooks = 0;
};

Library initLibrary();
void addBook(Library &lib, const std::string &title, const std::string &author);
void borrowBook(Library &lib, int ID);
void returnBook(Library &lib, int ID);
void printLibrary(const Library &lib);

#endif
