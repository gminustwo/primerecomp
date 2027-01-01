#pragma once

#include "Kyoto/CVParamTransfer.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/NObjectTagUtils.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "rstl/red_black_tree.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Sorted by type and id.
typedef rstl::red_black_tree< CObjectTag, CObjectReference*, true, NObjectTagUtils::CExtractKeyFromObjectReference,
                              NObjectTagUtils::CObjectTagTypeAndIdLess >
    CObjectReferenceTree;
// Spelled out: the checker doesn't see through the name above.
typedef rstl::red_black_tree< CObjectTag, CObjectReference*, true, NObjectTagUtils::CExtractKeyFromObjectReference,
                              NObjectTagUtils::CObjectTagTypeAndIdLess >::iterator
    CObjectReferenceIterator;
typedef rstl::red_black_tree< CObjectTag, CObjectReference*, true, NObjectTagUtils::CExtractKeyFromObjectReference,
                              NObjectTagUtils::CObjectTagTypeAndIdLess >::const_iterator
    CObjectReferenceConstIterator;

// Gives out the resources of a factory. An area has its own copies of some: then the tag says who asked for it.
class CResourceStore : public IObjectStore {
public:
  explicit CResourceStore(IFactory& factory);
  ~CResourceStore() override;

  CToken GetObj(const CObjectTag& tag, const CVParamTransfer& params) override;
  CToken GetObj(const char* name, const CVParamTransfer& params) override;
  CToken GetObj(const CObjectTag& tag) override;
  CToken GetObj(const char* name) override;
  EUnreferenced ObjectUnreferenced(const CObjectTag& tag, const CObjectReference& reference) override;
  bool Destroy(const CObjectTag& tag, CObjectContainer* container) override;
  void VisitObjs(IResourceStoreVisitor& visitor) const override;
  bool HasObject(const CObjectTag& tag) const override;
  bool ObjectIsLive(const CObjectTag& tag) const override;
  bool ObjectInStore(const CObjectTag& tag) const override;
  IFactory* GetFactory() const override;
  void Flush() override;
  bool ObsoleteToken(const CObjectTag& tag) override;
  bool ReloadToken(const CObjectTag& tag) override;
  int GetStoreId() const override;
  const CVParamTransfer& GetDefaultVParamTransfer() const override;
  bool IsEmpty() const override;
  void AddRequesterHierarchyPair(const SRequesterHierarchyPair& pair) override;
  void RemoveHierarchyPairs(const CObjectId& requester) override;
  bool GetEnsureBuiltOnLoad() const override;
  bool HoldDataReference(const CObjectTag& tag) override;
  bool UpdateDependencies(const CObjectTag& tag) override;

private:
  CObjectReferenceConstIterator FindObjectTagInStore(const CObjectTag& tag) const;
  CObjectReferenceIterator FindObjectTagInStore_NonConst(const CObjectTag& tag);
  bool IsValidRequesterId(const CObjectId& has, const CObjectId& wants) const;
  bool IsParentOfRequester(const CObjectId& parent, const CObjectId& requester) const;

  IFactory& mFactory;
  int mStoreId;
  CObjectReferenceTree mObjects;
  rstl::vector< SRequesterHierarchyPair > mHierarchy;
  CVParamTransfer mDefaultParams;
  mutable CReaderWriterLock mLock;
};
CHECK_SIZEOF(CResourceStore, 0x88);
