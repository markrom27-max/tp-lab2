#include "NOTE.h"
#include "Input.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

NOTE::NOTE() : surname("Не задано"), name("Не задано"),
    phone("000"), birthday{1, 1, 2000} {
    std::cout << "[NOTE " << this << "] Конструктор без параметров\n";
}

NOTE::NOTE(const std::string& surname, const std::string& name,
    const std::string& phone, int day, int month, int year) {
    setSurname(surname);
    setName(name);
    setPhone(phone);
    setBirthday(day, month, year);
    std::cout << "[NOTE " << this << "] Конструктор с параметрами: " << this->surname << '\n';
}

NOTE::NOTE(const NOTE& other) : surname(other.surname), name(other.name),
    phone(other.phone), birthday{other.birthday[0], other.birthday[1], other.birthday[2]} {
    std::cout << "[NOTE " << this << "] Конструктор копирования: " << surname << '\n';
}

NOTE::~NOTE() {
    std::cout << "[NOTE " << this << "] Деструктор: " << surname << '\n';
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        NOTE copy(other);
        swap(copy);
    }
    return *this;
}

void NOTE::swap(NOTE& other) noexcept {
    surname.swap(other.surname);
    name.swap(other.name);
    phone.swap(other.phone);
    for (int i = 0; i < 3; ++i) {
        std::swap(birthday[i], other.birthday[i]);
    }
}

const std::string& NOTE::getSurname() const { return surname; }
const std::string& NOTE::getName() const { return name; }
const std::string& NOTE::getPhone() const { return phone; }
const int* NOTE::getBirthday() const { return birthday; }

int NOTE::getPrefix() const {
    int prefix = 0;
    int digits = 0;
    for (char ch : phone) {
        if (ch >= '0' && ch <= '9') {
            prefix = prefix * 10 + (ch - '0');
            if (++digits == 3) { return prefix; }
        }
    }
    throw std::logic_error("В телефоне нет трёх цифр.");
}

void NOTE::setSurname(const std::string& value) {
    Input::checkText(value);
    surname = value;
}

void NOTE::setName(const std::string& value) {
    Input::checkText(value);
    name = value;
}

void NOTE::setPhone(const std::string& value) {
    int digits = 0;
    for (std::size_t i = 0; i < value.size(); ++i) {
        char ch = value[i];
        if (ch >= '0' && ch <= '9') { ++digits; }
        else if (ch != ' ' && ch != '-' && ch != '(' && ch != ')' &&
            !(ch == '+' && i == 0)) {
            throw std::invalid_argument("Телефон: цифры, пробелы, дефисы, скобки и плюс в начале.");
        }
    }
    if (digits < 3) { throw std::invalid_argument("Телефон должен содержать минимум три цифры."); }
    phone = value;
}

void NOTE::setBirthday(int day, int month, int year) {
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        throw std::invalid_argument("Дата: год 1–9999, месяц 1–12.");
    }
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) { days[1] = 29; }
    if (day < 1 || day > days[month - 1]) {
        throw std::invalid_argument("Такого дня нет в указанном месяце.");
    }
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
}

std::istream& operator>>(std::istream& input, NOTE& note) {
    std::istringstream fields(Input::line(input));
    std::string surname, name, phone;
    int day, month, year;
    char extra;
    if (!(fields >> std::quoted(surname) >> std::quoted(name) >> std::quoted(phone)
        >> day >> month >> year) || (fields >> extra)) {
        throw std::invalid_argument("Формат: \"Фамилия\" \"Имя\" \"Телефон\" день месяц год.");
    }
    NOTE candidate(surname, name, phone, day, month, year);
    note.swap(candidate);
    return input;
}

std::ostream& operator<<(std::ostream& output, const NOTE& note) {
    const int* date = note.getBirthday();
    output << note.getSurname() << ' ' << note.getName()
        << "; телефон: " << note.getPhone()
        << "; дата: " << date[0] << '.' << date[1] << '.' << date[2];
    return output;
}
