#ifndef BOOKSHELF_H
#define BOOKSHELF_H

#include "Book.h"

class Bookshelf {
private:
    Book* books;
    int capacity;
    int count;

public:
    Bookshelf(int cap);
    ~Bookshelf();

    Bookshelf(const Bookshelf& other) = delete;
    Bookshelf& operator=(const Bookshelf& other) = delete;

    bool addBook(const Book& b);
    int loadFromFile(const char* filename);
    void sortBooks(int field, bool ascending);
    int getTotalPages() const;
    void printAll() const;
};

#endif