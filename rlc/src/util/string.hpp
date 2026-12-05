#pragma once

#include <string>

namespace relogstd
{

void
replace_occurences(std::string& string, const std::string& find, const std::string& replace);

void
sanitize_string(std::string& string);

void
desanitize_string(std::string& string);

} // namespace relogstd
