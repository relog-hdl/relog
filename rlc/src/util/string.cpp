#include "string.hpp"

#include <cassert>
#include <string>

namespace relogstd
{

void
replace_occurences(std::string& string, const std::string& find, const std::string& replace) {
	assert(!find.empty());

	for( size_t pos = 0; (pos = string.find(find, pos)) != std::string::npos; pos += replace.length())
		string.replace(pos, find.length(), replace);
}

void
sanitize_string(std::string& string)
{
	relogstd::replace_occurences(string, "\\", "\\\\");
	relogstd::replace_occurences(string, "\"", "\\\"");
	relogstd::replace_occurences(string, "\n", "\\n");
	relogstd::replace_occurences(string, "\r", "\\r");
	relogstd::replace_occurences(string, "\t", "\\t");
	relogstd::replace_occurences(string, "\v", "\\v");
	relogstd::replace_occurences(string, "\b", "\\b");
	relogstd::replace_occurences(string, "\f", "\\f");
	relogstd::replace_occurences(string, "\a", "\\a");
}

void
desanitize_string(std::string& string)
{
	relogstd::replace_occurences(string, "\\\\", "\\");
	relogstd::replace_occurences(string, "\\\"", "\"");
	relogstd::replace_occurences(string, "\\n", "\n");
	relogstd::replace_occurences(string, "\\r", "\r");
	relogstd::replace_occurences(string, "\\t", "\t");
	relogstd::replace_occurences(string, "\\v", "\v");
	relogstd::replace_occurences(string, "\\b", "\b");
	relogstd::replace_occurences(string, "\\f", "\f");
	relogstd::replace_occurences(string, "\\a", "\a");
}

} // namespace relogstd
