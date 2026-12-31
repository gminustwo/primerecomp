#pragma once

#include "types.h"

namespace rstl {

template < typename T, bool B >
struct identity {
  inline const T& operator()(const T& item) const { return item; }
};

template < typename P >
struct select1st {
  inline const decltype(P::first)& operator()(const P& item) const { return item.first; }
};

template < typename T >
struct equal_to {
  inline bool operator()(const T& a, const T& b) const { return a == b; }
};

template < typename T >
struct less;

// Compares pairs, or a pair and a key, by their first halves.
template < typename P, typename Cmp >
struct pair_sorter_finder {
  inline bool operator()(const P& a, const P& b) const { return mCmp(a.first, b.first); }
  inline bool operator()(const P& a, const decltype(P::first)& key) const { return mCmp(a.first, key); }
  inline bool operator()(const decltype(P::first)& key, const P& a) const { return mCmp(key, a.first); }

  Cmp mCmp;
};

} // namespace rstl
