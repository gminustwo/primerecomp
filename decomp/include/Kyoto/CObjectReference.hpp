#pragma once

#include "Kyoto/CObjectContainer.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class IObj;
class IObjectStore;

// What all tokens of one resource share.
class CObjectReference {
public:
  CObjectReference(IObjectStore& store, const rstl::auto_ptr< IObj >& object, const CObjectTag& tag);
  CObjectReference(IObjectStore& store, const rstl::auto_ptr< IObj >& object);
  // One without a store.
  CObjectReference(const rstl::auto_ptr< IObj >& object, const CObjectTag* tag);
  ~CObjectReference();

  void AddReference();
  // Whether that was the last one, so this is to be deleted.
  bool RemoveReference();
  void Lock();
  void Unlock();
  IObj* GetObject();
  void Unload();
  // Returns the old one.
  CObjectContainer* SwapContainer(CObjectContainer* container);

  int IncRefCount();
  int DecRefCount();
  int IncLockCount();
  int DecLockCount();

  bool IsLoading() const;
  // These are -1 when nothing is loaded or loading.
  CObjectContainer::ELoadStatus GetLoadStatus() const;
  CObjectContainer::ELoadResult GetLoadResult() const;
  CObjectContainer::EObjectFailureCause GetFailureCause() const;

  // The game inlines it; the name is a guess.
  inline bool IsLoaded() const {
    const CObjectContainer* container = GetContainer();
    return container != nullptr && container->GetObject() != nullptr;
  }

  inline const CObjectTag& GetObjectTag() const { return mTag; }
  inline int GetStoreId() const { return mStoreId; } // the name is a guess

  // The name is a guess, as is that of the next one.
  inline int GetRefCount() const { return __atomic_load_n(&mRefCount, __ATOMIC_ACQUIRE); }

private:
  inline CObjectContainer* GetContainer() const { return __atomic_load_n(&mContainer, __ATOMIC_ACQUIRE); }
  void DestroyContainer(CObjectContainer* container);

  int mRefCount;
  int mLockCount;
  CObjectTag mTag;
  CObjectContainer* mContainer;
  int mStoreId; // -1 without a store
};
CHECK_SIZEOF(CObjectReference, 0x48);
