#include "TextFile.h"
#include "Input.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

void TextFile::transform(std::istream& input, std::ostream& output) {
    const char* words[10] = {"ноль", "один", "два", "три", "четыре",
        "пять", "шесть", "семь", "восемь", "девять"};
    bool started = false;
    bool pendingSpace = false;
    bool sentenceEnd = false;
    bool previousDigit = false;
    std::string line;
    bool firstLine = true;
    while (std::getline(input, line)) {
        if (firstLine && line.compare(0, 3, "\xEF\xBB\xBF") == 0) { line.erase(0, 3); }
        firstLine = false;
        std::istringstream characters(line);
        char ch;
        while (characters.get(ch)) {
            if (ch == ' ' || ch == '\t' || ch == '\r') {
                pendingSpace = true;
                continue;
            }
            const bool punctuation = ch == '.' || ch == '!' || ch == '?';
            if (sentenceEnd && !punctuation) {
                output << '\n';
                started = false;
                sentenceEnd = false;
                pendingSpace = false;
                previousDigit = false;
            }
            const bool digit = ch >= '0' && ch <= '9';
            if (started && !punctuation && (pendingSpace || (digit && previousDigit))) {
                output << ' ';
            }
            if (digit) { output << words[ch - '0']; }
            else { output << ch; }
            started = true;
            pendingSpace = false;
            previousDigit = digit;
            if (punctuation) { sentenceEnd = true; }
        }
        pendingSpace = true;
    }
    if (input.bad() || (input.fail() && !input.eof())) {
        throw std::runtime_error("Не удалось прочитать текстовый поток.");
    }
    if (started) { output << '\n'; }
    if (!output) { throw std::runtime_error("Не удалось вывести результат."); }
}

void TextFile::print(const std::string& path, std::ostream& output) {
    Input::checkText(path);
    std::ifstream file(std::filesystem::u8path(path), std::ios::binary);
    if (!file) { throw std::runtime_error("Не удалось открыть файл: " + path); }
    transform(file, output);
}
