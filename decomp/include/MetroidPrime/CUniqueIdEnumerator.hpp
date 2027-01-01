#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/functional.hpp"
#include "rstl/pair.hpp"
#include "rstl/red_black_tree.hpp"
#include "types.h"

// The objects by their numbers in the editor. Generated ones have the number of what they were made from.
typedef rstl::red_black_tree< CGuid, rstl::pair< CGuid, TUniqueId >, true,
                              rstl::select1st< rstl::pair< CGuid, TUniqueId > >, rstl::less< CGuid >,
                              rstl::fixed_allocator< 65534, 48 > >
    TEditorIdMap; // the name is a guess

// The objects a connection leads to: one id, or all that have an editor's number.
class CUniqueIdEnumerator {
public:
  typedef rstl::pair< TEditorIdMap::const_iterator, TEditorIdMap::const_iterator > TRange; // the name is a guess

  CUniqueIdEnumerator(TUniqueId id, const TRange& range);

  bool HasNext() const;
  TUniqueId GetNext();
  ulong RemainingCount() const;

private:
  static inline bool Same(const TEditorIdMap::const_iterator& a, const TEditorIdMap::const_iterator& b) {
    return a.mNode == b.mNode && a.mHeader == b.mHeader;
  }

  TUniqueId mId;
  TRange mRange;
};
CHECK_SIZEOF(CUniqueIdEnumerator, 0x28);
