#include "Bookshelf.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

// Вспомогательная функция сравнения двух книг по выбранному полю
int compareBooks(const Book& a, const Book& b, int field) {
    if (field == 1) { // По названию (с учётом русской локали)
        const char* t1 = a.getTitle() ? a.getTitle() : "";
        const char* t2 = b.getTitle() ? b.getTitle() : "";
        return std::strcoll(t1, t2);
    }
    if (field == 2) { // По количеству страниц
        return a.getPages() - b.getPages();
    }
    // По году издания (field == 3)
    return a.getYear() - b.getYear();
}

Bookshelf::Bookshelf(int cap) {
    if (cap > 0) {
        capacity = cap;
        books = new Book[capacity];
    }
    else {
        capacity = 0;
        books = nullptr;
    }
    count = 0;
}

Bookshelf::~Bookshelf() {
    delete[] books;
}

bool Bookshelf::addBook(const Book& b) {
    if (count >= capacity) {
        return false;
    }
    books[count] = b;
    count++;
    return true;
}

int Bookshelf::loadFromFile(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return -1;
    }

    if (file.peek() == std::ifstream::traits_type::eof()) {
        file.close();
        return -1;
    }

    char buffer[256];
    int loaded = 0;

    // Формат строки в файле: Название;Страницы;Год
    while (count < capacity && file.getline(buffer, sizeof(buffer))) {
        char* sep1 = std::strchr(buffer, ';');
        if (sep1 == nullptr) {
            continue;
        }
        char* sep2 = std::strchr(sep1 + 1, ';');
        if (sep2 == nullptr) {
            continue;
        }

        *sep1 = '\0';
        *sep2 = '\0';

        char* titleStr = buffer;
        int pages = std::atoi(sep1 + 1);
        int year = std::atoi(sep2 + 1);

        if (addBook(Book(titleStr, pages, year))) {
            loaded++;
        }
    }

    file.close();
    return loaded;
}

// Сортировка вставками по выбранному параметру и направлению
void Bookshelf::sortBooks(int field, bool ascending) {
    for (int i = 1; i < count; i++) {
        Book key = books[i];
        int j = i - 1;

        while (j >= 0) {
            int cmp = compareBooks(books[j], key, field);
            bool needMove = ascending ? (cmp > 0) : (cmp < 0);
            if (!needMove) {
                break;
            }
            books[j + 1] = books[j];
            j--;
        }
        books[j + 1] = key;
    }
}

int Bookshelf::getTotalPages() const {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += books[i].getPages();
    }
    return total;
}

void Bookshelf::printAll() const {
    if (count == 0) {
        std::cout << "Полка пуста." << std::endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << books[i] << std::endl;
    }
}