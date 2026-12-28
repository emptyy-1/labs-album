#include "Book.h"
#include <cstring>

Book::Book() {
    title = nullptr;
    pages = 0;
    year = 0;
}

Book::Book(const char* t, int p, int y) {
    if (t != nullptr) {
        size_t len = std::strlen(t) + 1;
        title = new char[len];
        strcpy_s(title, len, t);
    }
    else {
        title = nullptr;
    }

    pages = (p < 0) ? 0 : p;
    year = (y < 0) ? 0 : y;
}

Book::Book(const Book& other) {
    pages = other.pages;
    year = other.year;

    if (other.title != nullptr) {
        size_t len = std::strlen(other.title) + 1;
        title = new char[len];
        strcpy_s(title, len, other.title);
    }
    else {
        title = nullptr;
    }
}

Book& Book::operator=(const Book& other) {
    if (this == &other) {
        return *this;
    }

    delete[] title;

    pages = other.pages;
    year = other.year;

    if (other.title != nullptr) {
        size_t len = std::strlen(other.title) + 1;
        title = new char[len];
        strcpy_s(title, len, other.title);
    }
    else {
        title = nullptr;
    }

    return *this;
}

Book::~Book() {
    delete[] title;
}

const char* Book::getTitle() const {
    return title;
}

int Book::getPages() const {
    return pages;
}

int Book::getYear() const {
    return year;
}

std::ostream& operator<<(std::ostream& os, const Book& b) {
    os << "\"" << (b.title ? b.title : "Без названия") << "\" ("
        << b.year << " г., " << b.pages << " стр.)";
    return os;
}