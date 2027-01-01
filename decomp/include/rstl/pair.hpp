#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "types.h"

namespace rstl {

template < typename L, typename R >
class pair {
public:
  inline pair() {} // numbers keep what was there before
  inline pair(const L& first, const R& second) : first(first), second(second) {}
  inline pair(const L& first, R&& second) : first(first), second(static_cast< R&& >(second)) {}
  // Both are moved in. The others copy the first; the name is a guess.
  struct SMoved {};
  inline pair(SMoved, L&& first, R&& second)
  : first(static_cast< L&& >(first)), second(static_cast< R&& >(second)) {}
  pair(CInputStream& in) : first(in.Get< L >()), second(in.Get< R >()) {}
  inline void PutTo(COutputStream& out) const {
    coutput_stream_helper(first, out);
    coutput_stream_helper(second, out);
  }

  inline bool operator==(const pair& other) const {
    return first == other.first && second == other.second;
  }
  inline bool operator!=(const pair& other) const { return !(*this == other); }
  inline bool operator<(const pair& other) const {
    return first < other.first || (first == other.first && second < other.second);
  }

  L first;
  R second;
};

} // namespace rstl
