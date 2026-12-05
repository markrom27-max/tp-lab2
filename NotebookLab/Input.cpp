#include "Input.h"
#include <istream>
#include <sstream>
#include <stdexcept>

void Input::checkText(const std::string& value) {
    if (value.find_first_not_of(" \t\r\n") == std::string::npos ||
        value.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument("Текст не должен быть пустым или содержать перевод строки.");
    }
}

std::string Input::line(std::istream& input) {
    std::string value;
    if (!std::getline(input, value)) {
        throw std::runtime_error("Ввод завершён или недоступен.");
    }
    return value;
}

int Input::number(std::istream& input, int minimum, int maximum) {
    std::istringstream fields(line(input));
    int value;
    char extra;
    if (!(fields >> value) || (fields >> extra) ||
        value < minimum || value > maximum) {
        throw std::invalid_argument("Введите целое число в указанном диапазоне.");
    }
    return value;
}
