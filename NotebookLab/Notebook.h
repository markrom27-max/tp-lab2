#pragma once
#include "NOTE.h"
#include <iosfwd>

class Notebook {
    NOTE** records;
    int count;
    void checkIndex(int index) const;
public:
    Notebook();
    explicit Notebook(const NOTE& first);
    Notebook(const Notebook& other);
    ~Notebook();
    Notebook& operator=(const Notebook& other);
    void swap(Notebook& other) noexcept;
    int size() const;
    const NOTE& operator[](int index) const;
    int insert(const NOTE& note, int position = -1);
    int edit(int index, const NOTE& note);
    void remove(int index);
    void print(std::ostream& output) const;
    int find(const std::string& surname, std::ostream& output) const;
};
