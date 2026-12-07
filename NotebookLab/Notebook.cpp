#include "Notebook.h"
#include "Input.h"
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

Notebook::Notebook() : records(nullptr), count(0) {
    std::cout << "[Notebook " << this << "] Конструктор без параметров\n";
}

Notebook::Notebook(const NOTE& first) : records(nullptr), count(0) {
    insert(first);
    std::cout << "[Notebook " << this << "] Конструктор с параметром\n";
}

Notebook::Notebook(const Notebook& other) : records(nullptr), count(0) {
    std::unique_ptr<NOTE*[]> copies(new NOTE*[other.count]{});
    try {
        for (; count < other.count; ++count) { copies[count] = new NOTE(*other.records[count]); }
    } catch (...) {
        for (int i = 0; i < count; ++i) { delete copies[i]; }
        throw;
    }
    records = copies.release();
    std::cout << "[Notebook " << this << "] Конструктор копирования\n";
}

Notebook::~Notebook() {
    std::cout << "[Notebook " << this << "] Деструктор\n";
    for (int i = 0; i < count; ++i) { delete records[i]; }
    delete[] records;
}

Notebook& Notebook::operator=(const Notebook& other) {
    if (this != &other) {
        Notebook copy(other);
        swap(copy);
    }
    return *this;
}

void Notebook::swap(Notebook& other) noexcept {
    std::swap(records, other.records);
    std::swap(count, other.count);
}

int Notebook::size() const { return count; }

void Notebook::checkIndex(int index) const {
    if (index < 0 || index >= count) { throw std::out_of_range("Записи с таким номером нет."); }
}

const NOTE& Notebook::operator[](int index) const {
    checkIndex(index);
    return *records[index];
}

int Notebook::insert(const NOTE& note, int position) {
    if (count == (std::numeric_limits<int>::max)()) {
        throw std::length_error("Достигнут предел количества записей.");
    }
    const int prefix = note.getPrefix();
    if (position == -1) {
        position = 0;
        while (position < count && records[position]->getPrefix() <= prefix) { ++position; }
    }
    if (position < 0 || position > count) { throw std::out_of_range("Неверная позиция вставки."); }
    if ((position > 0 && records[position - 1]->getPrefix() > prefix) ||
        (position < count && records[position]->getPrefix() < prefix)) {
        throw std::invalid_argument("Эта позиция нарушит сортировку. Выберите другую или 0 в меню.");
    }
    std::unique_ptr<NOTE> copy(new NOTE(note));
    std::unique_ptr<NOTE*[]> grown(new NOTE*[count + 1]);
    for (int i = 0; i < position; ++i) { grown[i] = records[i]; }
    grown[position] = copy.get();
    for (int i = position; i < count; ++i) { grown[i + 1] = records[i]; }
    delete[] records;
    records = grown.release();
    copy.release();
    ++count;
    return position;
}

int Notebook::edit(int index, const NOTE& note) {
    checkIndex(index);
    std::unique_ptr<NOTE> copy(new NOTE(note));
    delete records[index];
    for (int i = index; i < count - 1; ++i) { records[i] = records[i + 1]; }
    int position = count - 1;
    while (position > 0 && records[position - 1]->getPrefix() > copy->getPrefix()) {
        records[position] = records[position - 1];
        --position;
    }
    records[position] = copy.release();
    return position;
}

void Notebook::remove(int index) {
    checkIndex(index);
    delete records[index];
    for (int i = index; i < count - 1; ++i) { records[i] = records[i + 1]; }
    records[--count] = nullptr;
}

void Notebook::print(std::ostream& output) const {
    if (count == 0) { output << "Записная книжка пуста.\n"; }
    for (int i = 0; i < count; ++i) { output << i + 1 << ". " << *records[i] << '\n'; }
}

int Notebook::find(const std::string& surname, std::ostream& output) const {
    Input::checkText(surname);
    int found = 0;
    for (int i = 0; i < count; ++i) {
        if (records[i]->getSurname() == surname) {
            output << i + 1 << ". " << *records[i] << '\n';
            ++found;
        }
    }
    if (found == 0) { output << "Человек с такой фамилией не найден.\n"; }
    return found;
}
