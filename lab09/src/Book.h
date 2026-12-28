#ifndef BOOK_H
#define BOOK_H

#include <iostream>

class Book {
private:
    char* title;
    int pages;
    int year;

public:
    Book();
    Book(const char* t, int p, int y);

    Book(const Book& other);
    Book& operator=(const Book& other);
    ~Book();

    const char* getTitle() const;
    int getPages() const;
    int getYear() const;

    friend std::ostream& operator<<(std::ostream& os, const Book& b);
};

#endif