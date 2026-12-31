#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDependencyGroup;
class IObjectStore;

// Loads and keeps everything that a list of resources names, at most so many at a time.
// The names of the fields are guesses.
class CDependencyGroupManager {
public:
  explicit CDependencyGroupManager(const TToken< CDependencyGroup >& group);
  ~CDependencyGroupManager();

  bool BuildTokenList(IObjectStore& store);
  bool BuildTokenListIfPossible(IObjectStore& store);
  void LockAndLoadAll(IObjectStore& store);
  bool ContinueLoading(IObjectStore& store, rstl::optional_object< int > most);
  bool ResourceLimitedLockAndLoadAll(IObjectStore& store, int most);
  bool LockTokenListIfPossible(IObjectStore& store, rstl::optional_object< int > most);
  void UnlockAll();
  bool AreLocked() const;
  bool AreLoaded() const;

private:
  TToken< CDependencyGroup > mGroup;
  rstl::vector< CToken > mTokens;
  int mLocked; // how many of the tokens were locked, from the first on
  int mLoaded; // how many of those have loaded; only the first ones count
  bool mStarted : 1;
  bool mFirstLocked : 1;
  bool mHasTokens : 1;
  bool mAllLoaded : 1;
};
CHECK_SIZEOF(CDependencyGroupManager, 0x30);
