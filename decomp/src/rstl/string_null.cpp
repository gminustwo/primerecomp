#include "rstl/string.hpp"

namespace rstl {

// What c_str() gives for a string without memory. In a file of its own, as the game's functions of these classes don't
// know that it is 0.
template < typename Ch, typename Traits, typename Alloc >
const Ch basic_string< Ch, Traits, Alloc >::mNull = 0;

template const char basic_string< char, char_traits< char >, rmemory_allocator >::mNull;
template const char16_t basic_string< char16_t, char_traits< char16_t >, rmemory_allocator >::mNull;
template const wchar_t basic_string< wchar_t, char_traits< wchar_t >, rmemory_allocator >::mNull;
template const char basic_string< char, case_insensitive_char_traits< char >, rmemory_allocator >::mNull;
template const char16_t basic_string< char16_t, case_insensitive_char_traits< char16_t >, rmemory_allocator >::mNull;
template const wchar_t basic_string< wchar_t, case_insensitive_char_traits< wchar_t >, rmemory_allocator >::mNull;

} // namespace rstl
