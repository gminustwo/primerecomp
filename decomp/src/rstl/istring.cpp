#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(char, case_insensitive_char_traits< char >)

istring istring_l(const char* text) { return istring(istring::literal_t(), text); }

} // namespace rstl
