#include "Kyoto/CObjectReference.hpp"

#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/CVParamTransfer.hpp"
#include "Kyoto/IObjectStore.hpp"

CObjectReference::CObjectReference(IObjectStore& store, const rstl::auto_ptr< IObj >& object,
                                   const CObjectTag& tag)
: mRefCount(0)
, mLockCount(0)
, mTag(tag)
, mContainer(object.get() != nullptr ? NEW CObjectContainer(object.owns() ? object.release() : nullptr) : nullptr)
, mStoreId(store.GetStoreId()) {}

CObjectReference::CObjectReference(IObjectStore& store, const rstl::auto_ptr< IObj >& object)
: mRefCount(0)
, mLockCount(0)
, mContainer(object.get() != nullptr ? NEW CObjectContainer(object.owns() ? object.release() : nullptr) : nullptr)
, mStoreId(store.GetStoreId()) {}

CObjectReference::CObjectReference(const rstl::auto_ptr< IObj >& object, const CObjectTag* tag)
: mRefCount(0)
, mLockCount(0)
, mTag(tag != nullptr ? *tag : CObjectTag())
, mContainer(object.get() != nullptr ? NEW CObjectContainer(object.owns() ? object.release() : nullptr) : nullptr)
, mStoreId(-1) {}

CObjectReference::~CObjectReference() {
  CObjectContainer* const container = SwapContainer(nullptr);
  if (container != nullptr) {
    container->SetLoadStatus(CObjectContainer::kLS_Unloading);
    container->SetLoadResult(CObjectContainer::kLR_None);
    DestroyContainer(container);
  }
}

// The name is a guess: the game inlines it.
inline void CObjectReference::DestroyContainer(CObjectContainer* container) {
  if (mStoreId > 0) {
    CResourceLoaderManager::sInstance->Destroy(mTag, mStoreId, container);
  } else {
    delete container->GetObject();
    delete container;
  }
}

void CObjectReference::Lock() {
  IncLockCount();
  static CObjectContainer sLoading(nullptr); // there while the first one to come makes the real one
  CObjectContainer* expected = nullptr;
  if (__atomic_compare_exchange_n(&mContainer, &expected, &sLoading, false, __ATOMIC_ACQ_REL,
                                  __ATOMIC_ACQUIRE)) {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
    __atomic_store_n(&mContainer, NEW CObjectContainer(nullptr), __ATOMIC_RELEASE);
    GetContainer()->SetLoadStatus(CObjectContainer::kLS_Queued);
    CVParamTransfer params;
    {
      const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(mStoreId).lock();
      if (store.get() != nullptr) {
        params = store->GetDefaultVParamTransfer();
      }
    }
    CResourceLoaderManager::sInstance->LoadAsync(mTag, mStoreId, params, GetContainer());
  }
}

int CObjectReference::IncLockCount() { return __atomic_add_fetch(&mLockCount, 1, __ATOMIC_ACQ_REL); }

IObj* CObjectReference::GetObject() { return GetContainer()->GetObject(); }

void CObjectReference::Unload() {
  CObjectContainer* const container = SwapContainer(nullptr);
  if (container != nullptr) {
    DestroyContainer(container);
  }
}

bool CObjectReference::RemoveReference() {
  const int count = DecRefCount();
  if (count == 0) {
    if (mStoreId > 0) {
      const rstl::weak_ptr< IObjectStore > weak = CStoreManager::GetStoreById(mStoreId);
      const rstl::strong_ptr< IObjectStore > store = weak.lock();
      if (store.get() != nullptr) {
        if (store->ObjectUnreferenced(mTag, *this) == IObjectStore::kUR_Removed) {
          if (GetContainer() != nullptr) {
            Unload();
          }
          return true;
        }
        return false;
      }
    } else if (GetContainer() != nullptr) {
      Unload();
    }
  }
  return count <= 0;
}

int CObjectReference::DecRefCount() { return __atomic_sub_fetch(&mRefCount, 1, __ATOMIC_ACQ_REL); }

void CObjectReference::Unlock() {
  if (DecLockCount() == 0 && GetContainer() != nullptr) {
    Unload();
  }
}

int CObjectReference::DecLockCount() { return __atomic_sub_fetch(&mLockCount, 1, __ATOMIC_ACQ_REL); }

bool CObjectReference::IsLoading() const {
  const CObjectContainer* const container = GetContainer();
  return container != nullptr && container->GetObject() == nullptr;
}

void CObjectReference::AddReference() { IncRefCount(); }

int CObjectReference::IncRefCount() { return __atomic_add_fetch(&mRefCount, 1, __ATOMIC_ACQ_REL); }

CObjectContainer* CObjectReference::SwapContainer(CObjectContainer* container) {
  return __atomic_exchange_n(&mContainer, container, __ATOMIC_ACQ_REL);
}

CObjectContainer::ELoadStatus CObjectReference::GetLoadStatus() const {
  const CObjectContainer* const container = GetContainer();
  return container != nullptr ? container->GetLoadStatus() : CObjectContainer::ELoadStatus(-1);
}

CObjectContainer::ELoadResult CObjectReference::GetLoadResult() const {
  const CObjectContainer* const container = GetContainer();
  return container != nullptr ? container->GetLoadResult() : CObjectContainer::ELoadResult(-1);
}

CObjectContainer::EObjectFailureCause CObjectReference::GetFailureCause() const {
  const CObjectContainer* const container = GetContainer();
  return container != nullptr ? container->GetFailureCause() : CObjectContainer::EObjectFailureCause(-1);
}
