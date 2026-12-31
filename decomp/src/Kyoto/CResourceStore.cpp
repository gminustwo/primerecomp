#include "Kyoto/CResourceStore.hpp"

#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IResourceStoreVisitor.hpp"
#include "Kyoto/Threads/CScopedReaderLock.hpp"
#include "rstl/reserve_more.hpp"

CResourceStore::CResourceStore(IFactory& factory)
: mFactory(factory), mStoreId(CStoreManager::GetNewStoreId()) {
  mDefaultParams = CVParamTransfer(NEW TObjOwnerParam< IObjectStore* >(this));
}

CResourceStore::~CResourceStore() { CStoreManager::RemoveStore(mStoreId); }

CToken CResourceStore::GetObj(const CObjectTag& tag, const CVParamTransfer&) {
  CScopedWriterLock lock(mLock);
  const CObjectReferenceIterator found = FindObjectTagInStore_NonConst(tag);
  CObjectReference* reference;
  if (found != mObjects.end()) {
    reference = *found;
  } else {
    reference = NEW CObjectReference(*this, rstl::auto_ptr< IObj >(), tag);
    mObjects.insert(reference);
  }
  return CToken(reference);
}

CObjectReferenceConstIterator CResourceStore::FindObjectTagInStore(const CObjectTag& tag) const {
  return const_cast< CResourceStore* >(this)->FindObjectTagInStore_NonConst(tag);
}

CToken CResourceStore::GetObj(const char* name, const CVParamTransfer& params) {
  return GetObj(*mFactory.GetResourceIdByName(name), params);
}

CToken CResourceStore::GetObj(const CObjectTag& tag) { return GetObj(tag, mDefaultParams); }

CToken CResourceStore::GetObj(const char* name) { return GetObj(name, mDefaultParams); }

void CResourceStore::VisitObjs(IResourceStoreVisitor& visitor) const {
  CScopedReaderLock lock(mLock);
  for (CObjectReferenceConstIterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    if (*it != nullptr) {
      visitor.Visit(*this, *it);
    }
  }
}

bool CResourceStore::HasObject(const CObjectTag& tag) const {
  CScopedReaderLock lock(mLock);
  return FindObjectTagInStore(tag) != mObjects.end() || mFactory.CanBuild(tag);
}

bool CResourceStore::ObjectIsLive(const CObjectTag& tag) const {
  CScopedReaderLock lock(mLock);
  const CObjectReferenceConstIterator found = FindObjectTagInStore(tag);
  return found != mObjects.end() && (*found)->IsLoaded();
}

bool CResourceStore::ObjectInStore(const CObjectTag& tag) const {
  CScopedReaderLock lock(mLock);
  return FindObjectTagInStore(tag) != mObjects.end();
}

bool CResourceStore::Destroy(const CObjectTag& tag, CObjectContainer* container) {
  if (container != nullptr) {
    CResourceLoaderManager::sInstance->Destroy(tag, mStoreId, container);
  }
  return true;
}

IFactory* CResourceStore::GetFactory() const { return &mFactory; }

void CResourceStore::Flush() {}

IObjectStore::EUnreferenced CResourceStore::ObjectUnreferenced(const CObjectTag& tag, const CObjectReference&) {
  CScopedWriterLock lock(mLock);
  const CObjectReferenceIterator found = FindObjectTagInStore_NonConst(tag);
  if (found == mObjects.end()) {
    return kUR_Unknown;
  }
  if ((*found)->GetRefCount() != 0) {
    return kUR_StillUsed;
  }
  ++CObjectReferenceIterator(found);
  mObjects.erase(found);
  return kUR_Removed;
}

CObjectReferenceIterator CResourceStore::FindObjectTagInStore_NonConst(const CObjectTag& tag) {
  const CObjectReferenceIterator first = mObjects.lower_bound(tag);
  const CObjectReferenceIterator last = mObjects.upper_bound(tag);
  for (CObjectReferenceIterator it = first; it != last; ++it) {
    if ((*it)->GetObjectTag().GetRequester() == tag.GetRequester()) {
      return it;
    }
  }
  for (CObjectReferenceIterator it = first; it != last; ++it) {
    if (IsValidRequesterId((*it)->GetObjectTag().GetRequester(), tag.GetRequester())) {
      return it;
    }
  }
  return mObjects.end();
}

const CVParamTransfer& CResourceStore::GetDefaultVParamTransfer() const { return mDefaultParams; }

bool CResourceStore::IsEmpty() const {
  CScopedReaderLock lock(mLock);
  return mObjects.size() == 0;
}

// An object that nobody asked for in particular is for all, the others for those below the one who did.
bool CResourceStore::IsValidRequesterId(const CObjectId& has, const CObjectId& wants) const {
  if (has == CObjectId::Invalid() || has == wants) {
    return true;
  }
  return !(wants == CObjectId::Invalid()) && IsParentOfRequester(has, wants);
}

bool CResourceStore::IsParentOfRequester(const CObjectId& parent, const CObjectId& requester) const {
  const CObjectId* below = &requester;
  for (rstl::vector< SRequesterHierarchyPair >::const_iterator it = mHierarchy.begin(); it != mHierarchy.end();) {
    if (it->mRequester == *below) {
      below = &it->mParent;
      if (*below == parent) {
        return true;
      }
      it = mHierarchy.begin();
    } else {
      ++it;
    }
  }
  return false;
}

void CResourceStore::AddRequesterHierarchyPair(const SRequesterHierarchyPair& pair) {
  CScopedWriterLock lock(mLock);
  rstl::reserve_more(mHierarchy, 1);
  mHierarchy.push_back(pair);
}

void CResourceStore::RemoveHierarchyPairs(const CObjectId& requester) {
  CScopedWriterLock lock(mLock);
  for (rstl::vector< SRequesterHierarchyPair >::iterator it = mHierarchy.begin(); it != mHierarchy.end();) {
    if (it->mRequester == requester) {
      mHierarchy.erase(it);
    } else {
      ++it;
    }
  }
}

bool CResourceStore::HoldDataReference(const CObjectTag&) { return false; }

bool CResourceStore::UpdateDependencies(const CObjectTag&) { return false; }

bool CResourceStore::ObsoleteToken(const CObjectTag&) { return false; }

bool CResourceStore::ReloadToken(const CObjectTag&) { return false; }

int CResourceStore::GetStoreId() const { return mStoreId; }

bool CResourceStore::GetEnsureBuiltOnLoad() const { return false; }

template const rstl::pair< CObjectReferenceTree::iterator, bool >
CObjectReferenceTree::insert_into< CObjectReference* const& >(CObjectReferenceTree::node* start, CObjectReference* const& item);
