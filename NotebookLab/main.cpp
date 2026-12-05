#include "NOTE.h"
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        NOTE note;
        std::cout << "Формат: \"Фамилия\" \"Имя\" \"Телефон\" день месяц год\n> ";
        std::cin >> note;
        NOTE copy(note);
        std::cout << "Введено: " << note << "\nКопия: " << copy
            << "\nПрефикс телефона: " << note.getPrefix() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
