#pragma once

#include "rstl/red_black_tree.hpp"
#include "types.h"

namespace rstl {

template < typename K, typename V, typename Cmp = less< K >, typename Alloc = rmemory_allocator >
class map : public red_black_tree< K, pair< K, V >, false, select1st< pair< K, V > >, Cmp, Alloc > {
  typedef red_black_tree< K, pair< K, V >, false, select1st< pair< K, V > >, Cmp, Alloc > base;

public:
  map() = default;
  inline explicit map(const Alloc& alloc) : base(alloc) {}

  // What belongs to the key, made if it isn't there.
  inline V& operator[](const K& key) {
    const typename base::CInsertLocation location = this->find_insert_location(key);
    if (location.mKind == base::CInsertLocation::kK_Found) {
      return location.mNode->get_value()->second;
    }
    return this->insert_at_location(location, pair< K, V >(key, V()))->second;
  }
};

typedef map< uint, void* > unk_map;
CHECK_SIZEOF(unk_map, 0x20);

} // namespace rstl
