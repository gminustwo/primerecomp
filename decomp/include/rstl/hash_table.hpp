#pragma once

#include "rstl/list.hpp"
#include "rstl/pair.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace rstl {

// Items in one list, those of a bucket next to each other. A bucket ends where the next one starts.
// Multi: whether two items can have the same key.
template < typename Key, typename Value, bool Multi, typename KeyOf, typename Hash, typename Equal,
           typename Alloc = rmemory_allocator >
class hash_table {
public:
  typedef list< Value, Alloc > list_type;
  typedef typename list< Value, Alloc >::iterator iterator;

  inline explicit hash_table(ulong buckets) : mBuckets(buckets + 1, mItems.end()) {}

  inline iterator begin() const { return mItems.begin(); }
  inline iterator end() const { return mItems.end(); }
  inline iterator find(const Key& key) const {
    const ulong bucket = bucket_of(key);
    const iterator last = mBuckets[bucket + 1];
    for (iterator it = mBuckets[bucket]; it != last; ++it) {
      if (mEqual(key, mKeyOf(*it))) {
        return it;
      }
    }
    return end();
  }
  // False when there is one with that key.
  pair< iterator, bool > insert(const Value& item);

private:
  inline ulong bucket_of(const Key& key) const {
    return mHash(key) % (ulong(long(mBuckets.size())) - 1);
  }

  list_type mItems;
  vector< iterator, Alloc > mBuckets;
  Hash mHash;
  Equal mEqual;
  KeyOf mKeyOf;
};

template < typename Key, typename Value, bool Multi, typename KeyOf, typename Hash, typename Equal,
           typename Alloc >
pair< typename hash_table< Key, Value, Multi, KeyOf, Hash, Equal, Alloc >::iterator, bool >
hash_table< Key, Value, Multi, KeyOf, Hash, Equal, Alloc >::insert(const Value& item) {
  ulong bucket = bucket_of(mKeyOf(item)) + 1;
  const iterator last = mBuckets[bucket];
  for (iterator it = mBuckets[bucket - 1]; it != last; ++it) {
    if (mEqual(mKeyOf(item), mKeyOf(*it))) {
      return pair< iterator, bool >(it, false);
    }
  }
  const iterator added = mItems.insert(last, item);
  // The empty buckets before it start there too.
  do {
    --bucket;
    if (mBuckets[bucket] != last) {
      break;
    }
    mBuckets[bucket] = added;
  } while (bucket != 0);
  return pair< iterator, bool >(added, true);
}

} // namespace rstl
