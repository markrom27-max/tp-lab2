#pragma once
#include <iosfwd>
#include <string>

namespace Input {
    void checkText(const std::string& value);
    std::string line(std::istream& input);
    int number(std::istream& input, int minimum, int maximum);
}
