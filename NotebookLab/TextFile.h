#pragma once
#include <iosfwd>
#include <string>

namespace TextFile {
    void transform(std::istream& input, std::ostream& output);
    void print(const std::string& path, std::ostream& output);
}
