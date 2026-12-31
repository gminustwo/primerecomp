#pragma once

#include "rstl/algorithm.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace rstl {

// A map in two vectors: a key's value has the same place as the key. The game keeps the keys either in order, for
// quick searches, or as they came.
template < typename K, typename V, typename Cmp = less< K >, typename Alloc = rmemory_allocator >
class key_value_vector {
public:
  typedef vector< K, Alloc > key_vector;
  typedef vector< V, Alloc > value_vector;

  typedef ulong size_type;

  inline key_value_vector() {}
  inline explicit key_value_vector(const Alloc& alloc) : mKeys(alloc), mValues(alloc) {}
  // Single bytes are read in one go.
  inline key_value_vector(CInputStream& in, const Alloc& alloc = Alloc()) : mKeys(alloc), mValues(alloc) {
    mKeys.push_back(in, std::integral_constant< bool, sizeof(K) == 1 >());
    mValues.push_back(in, std::integral_constant< bool, sizeof(V) == 1 >());
  }

  inline int size() const { return mKeys.size(); }
  inline int capacity() const { return mKeys.capacity(); }
  inline bool empty() const { return mKeys.empty(); }
  inline key_vector& keys() { return mKeys; }
  inline const key_vector& keys() const { return mKeys; }
  inline value_vector& values() { return mValues; }
  inline const value_vector& values() const { return mValues; }

  void reserve(ulong capacity) {
    mKeys.reserve(capacity);
    mValues.reserve(capacity);
  }
  // Doesn't look whether the key is there already.
  V& insert_sorted(K&& key, V&& value) {
    const typename key_vector::iterator at =
        rstl::lower_bound(mKeys.begin(), mKeys.end(), key, mCompare);
    const long index = at - mKeys.begin();
    const typename value_vector::iterator valueAt = mValues.begin() + index;
    mKeys.emplace(at, rstl::move(key));
    return *mValues.emplace(valueAt, rstl::move(value));
  }
  V& insert_sorted(const K& key, V&& value) { return insert_sorted(K(key), rstl::move(value)); }
  inline void insert_sorted(const K& key, const V& value) {
    const long index = rstl::lower_bound(mKeys.begin(), mKeys.end(), key, mCompare) - mKeys.begin();
    const typename value_vector::iterator valueAt = mValues.begin() + index;
    mKeys.insert_into(mKeys.begin() + index, 1, const_counting_iterator< K >(&key, 0));
    mValues.insert_into(valueAt, 1, const_counting_iterator< V >(&value, 0));
  }
  // At the end, for keys that aren't kept in order.
  void insert_unsorted(const K& key, const V& value) {
    mKeys.push_back(key);
    mValues.push_back(value);
  }
  void insert_unsorted(K&& key, V&& value) {
    mKeys.push_back(rstl::move(key));
    mValues.push_back(rstl::move(value));
  }
  // Keeps the value that the key has already, if any. The name is a guess.
  inline V& insert_unique_sorted(K key, V&& value) {
    const typename key_vector::iterator at = rstl::lower_bound(mKeys.begin(), mKeys.end(), key, mCompare);
    const typename value_vector::iterator valueAt = mValues.begin() + (at - mKeys.begin());
    if (at == mKeys.end() || mCompare(key, *at)) {
      mKeys.emplace(at, rstl::move(key));
      return *mValues.emplace(valueAt, rstl::move(value));
    }
    return *valueAt;
  }
  // The names of the next three are guesses.
  inline void insert_or_assign(K&& key, V&& value) {
    const typename key_vector::iterator at = rstl::lower_bound(mKeys.begin(), mKeys.end(), key, mCompare);
    const typename value_vector::iterator valueAt = mValues.begin() + (at - mKeys.begin());
    if (at == mKeys.end() || mCompare(key, *at)) {
      mKeys.emplace(at, rstl::move(key));
      mValues.emplace(valueAt, rstl::move(value));
    } else {
      *valueAt = rstl::move(value);
    }
  }
  inline void insert_or_assign(const K& key, const V& value) {
    const typename key_vector::iterator at = rstl::lower_bound(mKeys.begin(), mKeys.end(), key, mCompare);
    const typename value_vector::iterator valueAt = mValues.begin() + (at - mKeys.begin());
    if (at == mKeys.end() || mCompare(key, *at)) {
      mKeys.insert_into(at, 1, const_counting_iterator< K >(&key, 0));
      mValues.insert_into(valueAt, 1, const_counting_iterator< V >(&value, 0));
    } else {
      *valueAt = value;
    }
  }
  inline void clear() {
    mKeys.clear();
    mValues.clear();
  }
  // The first one with that value, if any. The name is a guess.
  inline void remove_value(const V& value) {
    const typename value_vector::iterator at = rstl::find(mValues.begin(), mValues.end(), value);
    if (at != mValues.end()) {
      mKeys.erase(mKeys.begin() + (at - mValues.begin()));
      mValues.erase(at);
    }
  }
  void remove_sorted(const K& key) {
    const typename key_vector::iterator at = rstl::binary_find(mKeys.begin(), mKeys.end(), key, mCompare);
    if (at != mKeys.end()) {
      const long index = at - mKeys.begin();
      mKeys.erase(at);
      mValues.erase(mValues.begin() + index);
    }
  }
  void PutTo(COutputStream& out) const {
    mKeys.PutTo(out);
    mValues.PutTo(out);
  }

  // The key's value; null when there is no such key, or no values at all.
  inline const V* find_sorted(const K& key) const {
    const typename key_vector::const_iterator first = mKeys.begin();
    const typename key_vector::const_iterator last = mKeys.end();
    const typename key_vector::const_iterator at = rstl::binary_find(first, last, key, mCompare);
    return at == last || mValues.data() == nullptr ? nullptr : mValues.data() + (at - first);
  }
  inline V* find_sorted(const K& key) {
    return const_cast< V* >(static_cast< const key_value_vector* >(this)->find_sorted(key));
  }

  // The same for keys that aren't kept in order. The name is a guess.
  inline const V* find_unsorted(const K& key) const {
    for (ulong i = 0; i < ulong(long(mKeys.size())); ++i) {
      if (mKeys[i] == key) {
        return mValues.data() + i;
      }
    }
    return nullptr;
  }

  inline V* find_unsorted(const K& key) {
    for (ulong i = 0; i < ulong(long(mKeys.size())); ++i) {
      if (mKeys[i] == key) {
        return mValues.data() + i;
      }
    }
    return nullptr;
  }
  // The last one takes its place.
  void remove_unsorted(const K& key) {
    for (ulong i = 0; i < ulong(long(mKeys.size())); ++i) {
      if (mKeys[i] == key) {
        replace_by_last(mKeys, i);
        replace_by_last(mValues, i);
        return;
      }
    }
  }

  // For keys that may be there more than once. The names of these two are guesses.
  inline memory_array< V > find_all_sorted(const K& key) {
    const typename key_vector::iterator first = mKeys.begin();
    const pair< typename key_vector::iterator, typename key_vector::iterator > range =
        rstl::equal_range(first, mKeys.end(), key, mCompare);
    if (range.first == range.second) {
      return memory_array< V >();
    }
    return memory_array< V >(mValues.data() + (range.first - first), range.second - range.first);
  }
  // The predicate gets a key and its value.
  template < typename Predicate >
  inline void remove_if(const Predicate& predicate) {
    const ulong count = ulong(long(mKeys.size()));
    ulong to = 0;
    while (to != count && !predicate(mKeys[to], mValues[to])) {
      ++to;
    }
    if (to != count) {
      for (ulong at = to + 1; at != count; ++at) {
        if (!predicate(mKeys[at], mValues[at])) {
          mKeys[to] = mKeys[at];
          mValues[to] = mValues[at];
          ++to;
        }
      }
    }
    mKeys.erase(mKeys.begin() + to, mKeys.end());
    mValues.erase(mValues.begin() + to, mValues.end());
  }

private:
  template < typename Vector >
  static inline void replace_by_last(Vector& items, ulong at) {
    if (at != ulong(long(items.size()))) {
      items[at] = rstl::move(items[items.size() - 1]);
      items.pop_back();
    }
  }

  key_vector mKeys;
  value_vector mValues;
  Cmp mCompare;
};

} // namespace rstl
