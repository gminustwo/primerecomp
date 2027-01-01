#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(wchar_t, case_insensitive_char_traits< wchar_t >)

wistring wistring_l(const wchar_t* text) { return wistring(wistring::literal_t(), text); }

} // namespace rstl
