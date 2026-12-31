#include "MetroidPrime/CDependencyGroupManager.hpp"

#include "Kyoto/CDependencyGroup.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/algorithm.hpp"

CDependencyGroupManager::CDependencyGroupManager(const TToken< CDependencyGroup >& group)
: mGroup(group), mLocked(0), mLoaded(0), mStarted(false), mFirstLocked(false), mHasTokens(false), mAllLoaded(false) {
  mGroup.Lock();
}

CDependencyGroupManager::~CDependencyGroupManager() {
  for (int i = mTokens.size(); i != 0; --i) {
    mTokens[i - 1].Unlock();
  }
}

bool CDependencyGroupManager::BuildTokenList(IObjectStore& store) { return BuildTokenListIfPossible(store); }

bool CDependencyGroupManager::BuildTokenListIfPossible(IObjectStore& store) {
  if (!mHasTokens && mGroup.HasLoaded()) {
    TLockedToken< CDependencyGroup > group(mGroup);
    const rstl::vector< CObjectTag >& objects = group->GetObjects();
    mTokens.reserve(uint(objects.size()));
    for (int i = 0; i < objects.size(); ++i) {
      mTokens.push_back(store.GetObj(objects[i]));
    }
    mHasTokens = true;
  }
  return mHasTokens;
}

void CDependencyGroupManager::LockAndLoadAll(IObjectStore& store) {
  mStarted = true;
  ContinueLoading(store, rstl::optional_object< int >());
}

// Locks as many as may load at the same time, and more whenever some are done.
bool CDependencyGroupManager::ContinueLoading(IObjectStore& store, rstl::optional_object< int > most) {
  if (!mStarted) {
    return false;
  }
  if (mAllLoaded) {
    return true;
  }
  if (!LockTokenListIfPossible(store, most)) {
    return false;
  }
  int room = most.valid() ? *most : mTokens.size();
  for (int i = mLoaded; i < mLocked; ++i) {
    if (mTokens[i].HasLoaded()) {
      if (i == mLoaded) {
        ++mLoaded;
      }
    } else {
      --room;
    }
  }
  for (int i = mLocked; room > 0 && i < mTokens.size(); ++i) {
    CToken& token = mTokens[i];
    token.Lock();
    ++mLocked;
    if (token.HasLoaded()) {
      if (i == mLoaded) {
        ++mLoaded;
      }
    } else {
      --room;
    }
  }
  mAllLoaded = mLoaded == mTokens.size();
  return mAllLoaded;
}

bool CDependencyGroupManager::ResourceLimitedLockAndLoadAll(IObjectStore& store, int most) {
  mStarted = true;
  return ContinueLoading(store, rstl::optional_object< int >(most));
}

bool CDependencyGroupManager::LockTokenListIfPossible(IObjectStore& store, rstl::optional_object< int > most) {
  if (!mFirstLocked && BuildTokenListIfPossible(store)) {
    const int count = most.valid() ? rstl::min_val(*most, mTokens.size()) : mTokens.size();
    for (int i = 0; i < count; ++i) {
      mTokens[i].Lock();
    }
    mFirstLocked = true;
    mLocked = count;
    mLoaded = 0;
  }
  return mFirstLocked;
}

// Back to where it began.
void CDependencyGroupManager::UnlockAll() {
  if (mStarted) {
    const TToken< CDependencyGroup > group(mGroup);
    this->~CDependencyGroupManager();
    ::new (static_cast< void* >(this)) CDependencyGroupManager(group);
  }
}

bool CDependencyGroupManager::AreLocked() const { return mStarted && mFirstLocked && mLocked == mTokens.size(); }

bool CDependencyGroupManager::AreLoaded() const { return mStarted && mAllLoaded; }
