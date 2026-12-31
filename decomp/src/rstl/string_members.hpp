#pragma once

#include "rstl/string.hpp"

// Every member of a string class the game has out of line, templates too.
#define INSTANTIATE_COMPARE(S, It)                                                                 \
  template const int S::internal_compare(S::const_iterator, S::const_iterator, It, It);
#define INSTANTIATE_REPLACE(S, It) template void S::internal_replace(S::iterator, S::iterator, It, It);
#define INSTANTIATE_SEARCH(S, It, OtherIt)                                                         \
  template const ulong S::internal_search(It, It, OtherIt, OtherIt);                               \
  template const ulong S::internal_search_of(It, It, OtherIt, OtherIt);                            \
  template const ulong S::internal_search_not_of(It, It, OtherIt, OtherIt);

#define INSTANTIATE_STRING(Ch, Traits)                                                             \
  typedef basic_string< Ch, Traits > text_type;                                                    \
  template class basic_string< Ch, Traits >;                                                       \
  INSTANTIATE_COMPARE(text_type, text_type::const_iterator)                                        \
  INSTANTIATE_COMPARE(text_type, const_counting_iterator< Ch >)                                    \
  INSTANTIATE_REPLACE(text_type, text_type::const_iterator)                                        \
  INSTANTIATE_REPLACE(text_type, const_counting_iterator< Ch >)                                    \
  INSTANTIATE_REPLACE(text_type, const Ch*)                                                        \
  INSTANTIATE_SEARCH(text_type, text_type::const_iterator, text_type::const_iterator)              \
  INSTANTIATE_SEARCH(text_type, text_type::const_iterator, const Ch*)                              \
  INSTANTIATE_SEARCH(text_type, text_type::const_reverse_iterator,                                 \
                     text_type::const_reverse_iterator)                                            \
  INSTANTIATE_SEARCH(text_type, text_type::const_reverse_iterator,                                 \
                     rstl::reverse_iterator< const Ch* >)                                          \
  INSTANTIATE_SEARCH(text_type, text_type::const_reverse_iterator, const Ch*)
