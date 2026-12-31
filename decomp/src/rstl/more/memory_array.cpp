// The game has these wherever they were first used.
#include "rstl/memory_array.hpp"
#include "rstl/vector.hpp"

template long rstl::memory_array<unsigned char const>::size() const;
template long rstl::memory_array<unsigned char>::size() const;
template rstl::memory_array<unsigned char const>::memory_array(unsigned char const*, unsigned long);
template rstl::memory_array<unsigned char>::memory_array(unsigned char*, unsigned long);
template unsigned char const* rstl::memory_array<unsigned char const>::data() const;
template unsigned char* rstl::memory_array<unsigned char>::data();
