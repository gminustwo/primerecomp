// Written by tools/instances.py: the game has these wherever they were first used.
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/string.hpp"

template void rstl::growable_reserved_vector<int, 32, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<int, 32, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<rstl::basic_string<char, rstl::char_traits<char>, rstl::rmemory_allocator>, 10, rstl::rmemory_allocator>::push_back(rstl::basic_string<char, rstl::char_traits<char>, rstl::rmemory_allocator> const&);
template void rstl::growable_reserved_vector<unsigned char, 1024, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 16, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 16, rstl::rmemory_allocator>::push_back(unsigned int const&);
template void rstl::growable_reserved_vector<unsigned int, 4, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 4, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
