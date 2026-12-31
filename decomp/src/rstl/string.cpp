#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(char, char_traits< char >)

string string_l(const char* text) { return string(string::literal_t(), text); }

string operator+(const string& a, const string& b) {
  string result(a);
  result.append(b);
  return result;
}

string operator+(const char* a, const string& b) {
  string result(a);
  result.append(b);
  return result;
}

} // namespace rstl
