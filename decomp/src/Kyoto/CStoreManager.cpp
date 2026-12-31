#include "Kyoto/CStoreManager.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/vector.hpp"

typedef rstl::weak_ptr< IObjectStore > CWeakStore;

// The stores and their numbers.
class CStoreManagerInternal {
public:
  CStoreManagerInternal() {}
  ~CStoreManagerInternal();

  const rstl::weak_ptr< IObjectStore >& GetStoreById(int id);
  void AddStore(const rstl::strong_ptr< IObjectStore >& store);
  bool RemoveStore(int id);

private:
  rstl::vector< int > mIds;
  rstl::vector< CWeakStore > mStores;
};
CHECK_SIZEOF(CStoreManagerInternal, 0x20);

static int sLastStoreId;
static CSpinLock sStoreLock(32);
static CWeakStore sNoStore;
static CStoreManagerInternal sStores;

namespace {
// The name is a guess.
class CScopedSpinLock {
public:
  inline explicit CScopedSpinLock(CSpinLock& lock) : mLock(lock) { mLock.Lock(); }
  inline ~CScopedSpinLock() { mLock.Unlock(); }

private:
  CSpinLock& mLock;
};
} // namespace

CStoreManagerInternal::~CStoreManagerInternal() {}

const CWeakStore& CStoreManagerInternal::GetStoreById(int id) {
  for (int i = 0; i < mIds.size(); ++i) {
    if (mIds[i] == id) {
      return mStores[i];
    }
  }
  return sNoStore;
}

void CStoreManagerInternal::AddStore(const rstl::strong_ptr< IObjectStore >& store) {
  mIds.reserve_back(1);
  mStores.reserve_back(1);
  mIds.push_back(store->GetStoreId());
  mStores.push_back(CWeakStore(store));
}

bool CStoreManagerInternal::RemoveStore(int id) {
  bool removed = false;
  for (int i = 0; i < mIds.size(); ++i) {
    if (mIds[i] == id) {
      mIds.erase(mIds.begin() + i);
      mStores.erase(mStores.begin() + i);
      removed = true;
      break;
    }
  }
  if (mIds.empty()) {
    mIds = rstl::vector< int >();
    mStores = rstl::vector< CWeakStore >();
  }
  return removed;
}

int CStoreManager::GetNewStoreId() { return __atomic_add_fetch(&sLastStoreId, 1, __ATOMIC_ACQ_REL); }

const CWeakStore CStoreManager::GetStoreById(int id) {
  CScopedSpinLock lock(sStoreLock);
  return sStores.GetStoreById(id);
}

bool CStoreManager::AddStore(const rstl::strong_ptr< IObjectStore >& store) {
  CScopedSpinLock lock(sStoreLock);
  sStores.AddStore(store);
  return true;
}

bool CStoreManager::RemoveStore(int id) {
  CScopedSpinLock lock(sStoreLock);
  return sStores.RemoveStore(id);
}

rstl::optional_object< CToken > CStoreManager::GetObj(int id, const CObjectTag& tag) {
  const CWeakStore weak = GetStoreById(id);
  const rstl::strong_ptr< IObjectStore > store = weak.lock();
  if (store.get() != nullptr) {
    return store->GetObj(tag);
  }
  return rstl::optional_object< CToken >();
}
