#include "string_members.hpp"

namespace rstl {

INSTANTIATE_STRING(char16_t, case_insensitive_char_traits< char16_t >)

iu16string u16istring_l(const char16_t* text) { return iu16string(iu16string::literal_t(), text); }

} // namespace rstl
