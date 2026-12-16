#include "validation.hpp"

#include <algorithm>
#include <cctype>
#include <regex>

namespace validation {

namespace {

bool is_blank(const std::string& value) {
    return std::all_of(value.begin(), value.end(),
                       [](unsigned char c) { return std::isspace(c) != 0; });
}

bool is_name_char(unsigned char c) {
    return std::isalpha(c) != 0 || c == ' ' || c == '-' || c == '\'' || c >= 0x80;
}

}  // namespace

std::string validate_id(const std::string& text, int& id) {
    if (text.empty()) {
        return "id must not be empty";
    }
    if (!std::all_of(text.begin(), text.end(),
                     [](unsigned char c) { return std::isdigit(c) != 0; })) {
        return "id must be a positive whole number";
    }
    if (text.size() > 9) {
        return "id is too long (at most 9 digits)";
    }
    id = std::stoi(text);
    if (id <= 0) {
        return "id must be greater than zero";
    }
    return "";
}

std::string validate_name(const std::string& label, const std::string& value) {
    if (is_blank(value)) {
        return label + " must not be empty";
    }
    if (value.size() > 50) {
        return label + " is too long (at most 50 characters)";
    }
    if (!std::all_of(value.begin(), value.end(),
                     [](unsigned char c) { return is_name_char(c); })) {
        return label + " may only contain letters, spaces, hyphens and apostrophes";
    }
    return "";
}

std::string validate_department(const std::string& value) {
    if (is_blank(value)) {
        return "department must not be empty";
    }
    if (value.size() > 100) {
        return "department is too long (at most 100 characters)";
    }
    return "";
}

std::string validate_email(const std::string& value) {
    if (value.empty()) {
        return "email must not be empty";
    }
    if (value.size() > 100) {
        return "email is too long (at most 100 characters)";
    }
    static const std::regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)+$)");
    if (!std::regex_match(value, pattern)) {
        return "email is not a valid address (expected name@domain.tld)";
    }
    return "";
}

}  // namespace validation
