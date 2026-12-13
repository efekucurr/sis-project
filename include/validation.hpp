#pragma once

#include <string>

namespace validation {

std::string validate_id(const std::string& text, int& id);
std::string validate_name(const std::string& label, const std::string& value);
std::string validate_department(const std::string& value);
std::string validate_email(const std::string& value);

}  // namespace validation
