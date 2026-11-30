#include "NumberParsing.h"

#include <charconv>
#include <system_error>

bool parseInt(const std::string& text, int& value) {
    const char* end = text.data() + text.size();
    const auto [ptr, ec] = std::from_chars(text.data(), end, value);
    return ec == std::errc() && ptr == end;
}

bool parseDouble(const std::string& text, double& value) {
    const char* begin = text.data();
    const char* end = begin + text.size();
    // from_chars nie przyjmuje wiodącego '+', choć "+1.5" jest poprawną liczbą.
    if (text.size() > 1 && text[0] == '+' && text[1] != '-') {
        ++begin;
    }
    const auto [ptr, ec] = std::from_chars(begin, end, value);
    return ec == std::errc() && ptr == end;
}
