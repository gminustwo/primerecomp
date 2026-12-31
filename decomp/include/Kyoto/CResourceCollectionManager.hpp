#pragma once

#include "Kyoto/IResourceCollection.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// All collections of resources, in the order in which they are searched.
class CResourceCollectionManager {
public:
  // Six of them; what they are for isn't known. The names are guesses.
  enum EResourceCollectionPriority {
    kRCP_0,
    kRCP_1,
    kRCP_2,
    kRCP_Default,
    kRCP_4,
    kRCP_5,
    kRCP_Count
  };

  CResourceCollectionManager();

  void AddCollection(const rstl::ncrc_ptr< IResourceCollection >& collection);
  // Not twice under the same name.
  void AddCollectionByPriority(EResourceCollectionPriority priority,
                               const rstl::ncrc_ptr< IResourceCollection >& collection);
  bool CheckAllCollectionsLoaded();
  const CObjectTag* GetResIdByName(const char* name) const;
  const char* GetResNameById(const CObjectId& id) const;
  // Rather from where the requester is, too.
  IResourceReader* GetReaderForResource(const CObjectTag& tag) const;
  bool HaveResource(const CObjectId& id) const;
  ulong GetResourceSize(const CObjectId& id) const;
  uint GetTypeById(const CObjectId& id) const;
  // Of all collections.
  rstl::vector< IResourceCollection::CNameTagEntry > GetNameTagTable() const;
  void UnloadResourceCollection(const IResourceCollection& collection);
  void UnloadResourceCollectionByName(const char* name);
  const IResourceCollection* GetResourceCollectionByName(const rstl::string& name) const;
  IResourceCollection* ResourceCollectionByName(const rstl::string& name);
  const IResourceCollection* GetResourceCollectionByContentId(const CObjectId& id) const;

private:
  typedef rstl::vector< rstl::ncrc_ptr< IResourceCollection > > TCollections;
  typedef rstl::reserved_vector< TCollections, kRCP_Count > TPriorities;

  TPriorities mCollections;
  mutable CReaderWriterLock mLock;
};
CHECK_SIZEOF(CResourceCollectionManager, 0x98);
