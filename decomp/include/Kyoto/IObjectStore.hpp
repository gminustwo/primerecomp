#pragma once

#include "Kyoto/CToken.hpp"
#include "types.h"

class CObjectContainer;
class CObjectId;
class CObjectReference;
class CObjectTag;
class CVParamTransfer;
class IFactory;
class IResourceStoreVisitor;

// Where tokens come from.
class IObjectStore {
public:
  // An object and the one that loads it.
  struct SRequesterHierarchyPair {
    CObjectId mRequester;
    CObjectId mParent;
  };

  // What became of an object nobody refers to. The names are guesses.
  enum EUnreferenced { kUR_Removed, kUR_StillUsed, kUR_Unknown };

  virtual ~IObjectStore() {}
  virtual CToken GetObj(const CObjectTag& tag, const CVParamTransfer& params) = 0;
  virtual CToken GetObj(const char* name, const CVParamTransfer& params) = 0;
  virtual CToken GetObj(const CObjectTag& tag) = 0;
  virtual CToken GetObj(const char* name) = 0;
  virtual EUnreferenced ObjectUnreferenced(const CObjectTag& tag, const CObjectReference& reference) = 0;
  virtual bool Destroy(const CObjectTag& tag, CObjectContainer* container) = 0;
  virtual void VisitObjs(IResourceStoreVisitor& visitor) const = 0;
  virtual bool HasObject(const CObjectTag& tag) const = 0;
  virtual bool ObjectIsLive(const CObjectTag& tag) const = 0;
  virtual bool ObjectInStore(const CObjectTag& tag) const = 0;
  virtual IFactory* GetFactory() const = 0;
  virtual void Flush() = 0;
  virtual bool ObsoleteToken(const CObjectTag& tag) = 0;
  virtual bool ReloadToken(const CObjectTag& tag) = 0;
  virtual int GetStoreId() const = 0;
  virtual const CVParamTransfer& GetDefaultVParamTransfer() const = 0;
  virtual bool IsEmpty() const = 0;
  virtual void AddRequesterHierarchyPair(const SRequesterHierarchyPair& pair) = 0;
  virtual void RemoveHierarchyPairs(const CObjectId& requester) = 0;
  virtual bool GetEnsureBuiltOnLoad() const = 0;
  virtual bool HoldDataReference(const CObjectTag& tag) = 0;
  virtual bool UpdateDependencies(const CObjectTag& tag) = 0;
};

extern IObjectStore* gpResourceStore;
