#include "NOTE.h"
#include "Notebook.h"
#include "Input.h"
#include "TextFile.h"
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

void readNote(NOTE& note) {
    std::cout << "Введите одной строкой: \"Фамилия\" \"Имя\" \"Телефон\" день месяц год\n"
        << "Пример: \"Иванов\" \"Иван\" \"123-45-67\" 29 2 2000\n> ";
    std::cin >> note;
}

int selectIndex(const Notebook& book) {
    if (book.size() == 0) { throw std::out_of_range("Записная книжка пуста."); }
    book.print(std::cout);
    std::cout << "Номер записи (1–" << book.size() << "): ";
    return Input::number(std::cin, 1, book.size()) - 1;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        Notebook book;
        bool running = true;
        while (running && std::cin) {
            std::cout << "\n=== ЗАПИСНАЯ КНИЖКА. ВАРИАНТ 14 ===\n"
                << "1. Добавить\n2. Изменить\n3. Удалить\n4. Найти по фамилии\n"
                << "5. Просмотреть все\n6. Обработать текстовый файл\n"
                << "7. Проверить копирование книжки\n0. Выход\nВыбор: ";
            try {
                int choice = Input::number(std::cin, 0, 7);
                if (choice == 0) { running = false; }
                else if (choice == 1) {
                    NOTE note;
                    readNote(note);
                    std::cout << "Позиция 1–" << book.size() + 1 << " (0 — автоматически): ";
                    int position = Input::number(std::cin, 0, book.size() + 1);
                    int inserted = book.insert(note, position - 1);
                    std::cout << "Добавлена запись № " << inserted + 1 << ".\n";
                } else if (choice == 2) {
                    int index = selectIndex(book);
                    NOTE note;
                    readNote(note);
                    int position = book.edit(index, note);
                    std::cout << "Запись изменена. Новая позиция: " << position + 1 << ".\n";
                } else if (choice == 3) {
                    int index = selectIndex(book);
                    book.remove(index);
                    std::cout << "Запись удалена.\n";
                } else if (choice == 4) {
                    std::cout << "Фамилия (точное совпадение с учётом регистра): ";
                    book.find(Input::line(std::cin), std::cout);
                } else if (choice == 5) { book.print(std::cout); }
                else if (choice == 6) {
                    std::cout << "Путь к текстовому файлу UTF-8: ";
                    TextFile::print(Input::line(std::cin), std::cout);
                } else if (choice == 7) {
                    Notebook copy(book);
                    std::cout << "Независимая копия:\n";
                    copy.print(std::cout);
                }
            } catch (const std::exception& error) {
                std::cout << "Ошибка: " << error.what() << '\n';
            }
        }
        std::cout << "Завершение работы.\n";
    } catch (const std::exception& error) {
        std::cerr << "Критическая ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
