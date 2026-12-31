#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(wchar_t, char_traits< wchar_t >)

wstring wstring_l(const wchar_t* text) { return wstring(wstring::literal_t(), text); }

} // namespace rstl
