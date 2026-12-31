#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(char16_t, char_traits< char16_t >)

u16string u16string_l(const char16_t* text) { return u16string(u16string::literal_t(), text); }

u16string operator+(const char16_t* a, const u16string& b) {
  u16string result(a);
  result.append(b);
  return result;
}

} // namespace rstl
