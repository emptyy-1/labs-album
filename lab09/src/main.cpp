#include <iostream>
#include <clocale>
#include "Book.h"
#include "Bookshelf.h"

int main() {
    setlocale(LC_ALL, "Russian");

    Bookshelf shelf(10);

    int loaded = shelf.loadFromFile("books.txt");
    if (loaded == -1) {
        std::cout << "Ошибка: файл books.txt не открылся или пуст!" << std::endl;
        return 1;
    }

    std::cout << "Загружено книг из файла: " << loaded << std::endl;
    std::cout << "\n--- Исходный список книг ---" << std::endl;
    shelf.printAll();

    int fieldChoice = 0;
    int orderChoice = 0;

    while (true) {
        std::cout << "\nВыберите параметр сортировки:" << std::endl;
        std::cout << "1 - По названию" << std::endl;
        std::cout << "2 - По количеству страниц" << std::endl;
        std::cout << "3 - По году издания" << std::endl;
        std::cout << "0 - Выход" << std::endl;
        std::cout << "Ваш выбор: ";
        std::cin >> fieldChoice;

        if (fieldChoice == 0) {
            break;
        }
        if (fieldChoice < 1 || fieldChoice > 3) {
            std::cout << "Неверный пункт меню!" << std::endl;
            continue;
        }

        std::cout << "Порядок (1 - по возрастанию, 2 - по убыванию): ";
        std::cin >> orderChoice;

        if (orderChoice != 1 && orderChoice != 2) {
            std::cout << "Неверный выбор порядка!" << std::endl;
            continue;
        }

        bool ascending = (orderChoice == 1);
        shelf.sortBooks(fieldChoice, ascending);

        std::cout << "\n--- Отсортированный список книг ---" << std::endl;
        shelf.printAll();
        std::cout << "Всего страниц на полке: " << shelf.getTotalPages() << std::endl;
    }

    return 0;
}