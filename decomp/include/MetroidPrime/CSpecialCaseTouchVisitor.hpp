#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/bitset.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_set.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

// By the ids' low halves: the objects that have been tested against everything near them.
typedef rstl::bitset< 65534 > TTestedTouchables;
// The pairs that have been tested, the lower id first.
typedef rstl::reserved_set< rstl::pair< TUniqueId, TUniqueId >, 8096 > TTestedPairs;

// For touches that need more than the objects' bounds: whoever gets it adds the objects in question, then tests one
// against them.
class CSpecialCaseTouchVisitor {
public:
  CSpecialCaseTouchVisitor(TTestedTouchables& tested, TTestedPairs& pairs);
  void DoTouchTests(CStateManager& mgr, TUniqueId id);

  inline void Add(const TUniqueId& id) { mCandidates.push_back(id); }
  inline rstl::vector< TUniqueId >& Candidates() { return mCandidates; }

private:
  TTestedTouchables& mTested;
  TTestedPairs& mPairs;
  rstl::vector< TUniqueId > mCandidates; // everything of their entities counts
};
CHECK_SIZEOF(CSpecialCaseTouchVisitor, 0x20);
