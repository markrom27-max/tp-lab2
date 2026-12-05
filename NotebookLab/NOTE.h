#pragma once
#include <iosfwd>
#include <string>

class NOTE {
    std::string surname;
    std::string name;
    std::string phone;
    int birthday[3];
public:
    NOTE();
    NOTE(const std::string& surname, const std::string& name,
        const std::string& phone, int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();
    NOTE& operator=(const NOTE& other);
    void swap(NOTE& other) noexcept;
    const std::string& getSurname() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    const int* getBirthday() const;
    int getPrefix() const;
    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setPhone(const std::string& value);
    void setBirthday(int day, int month, int year);
};

std::istream& operator>>(std::istream& input, NOTE& note);
std::ostream& operator<<(std::ostream& output, const NOTE& note);
