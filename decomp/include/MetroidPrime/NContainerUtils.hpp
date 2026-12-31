#pragma once

#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/iterator.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NContainerUtils {

// Doubles a vector's capacity until count items have room. The name is a guess.
template < typename Vector >
inline void make_room(Vector& items, int count) {
  const ulong needed = ulong(long(count));
  if (needed > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

// A map in a vector, in the order of its keys. The names of all but insert are guesses.
template < typename K, typename V >
class vector_map {
public:
  typedef rstl::pair< K, V > value_type;
  typedef rstl::vector< value_type > vector_type;
  typedef typename vector_type::iterator iterator;
  typedef typename vector_type::const_iterator const_iterator;

  inline iterator begin() { return mItems.begin(); }
  inline iterator end() { return mItems.end(); }
  inline const_iterator begin() const { return mItems.begin(); }
  inline const_iterator end() const { return mItems.end(); }

  inline V* find(const K& key) {
    const iterator last = mItems.end();
    const iterator at = rstl::binary_find(mItems.begin(), last, key, compare_type());
    return at == last ? nullptr : &at->second;
  }
  inline const V* find(const K& key) const { return const_cast< vector_map* >(this)->find(key); }

  void insert(const value_type& item); // unless there is one with that key
  inline void assign(const K& key, const V& value) {
    if (V* old = find(key)) {
      *old = value;
    } else {
      insert(value_type(key, value));
    }
  }
  inline void erase(const K& key) {
    const iterator at = rstl::binary_find(mItems.begin(), mItems.end(), key, compare_type());
    if (at != mItems.end()) {
      mItems.erase(at);
    }
  }

private:
  typedef rstl::pair_sorter_finder< value_type, rstl::less< K > > compare_type;

  vector_type mItems;
};

template < typename K, typename V >
void vector_map< K, V >::insert(const value_type& item) {
  if (find(item.first) != nullptr) {
    return;
  }
  make_room(mItems, mItems.size() + 1);
  mItems.insert_into(rstl::lower_bound(mItems.begin(), mItems.end(), item.first, compare_type()), 1,
                     rstl::const_counting_iterator< value_type >(&item, 0));
}

} // namespace NContainerUtils
