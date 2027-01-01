#pragma once

#include "Kyoto/CResourceCollectionManager.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/shared_ptr.hpp"

class CResourceLoaderManager;

// Finds resources in all collections, and has the manager that loads them.
class CResourceFactory : public IFactory {
public:
  CResourceFactory();
  ~CResourceFactory() override;
  IResourceReader* FindResourceReader(const CObjectTag& tag) override;
  rstl::ncrc_ptr< CFileSystemRequest > LoadResourcePartAsyncPrio(const CObjectTag& tag, ulong offset, ulong size,
                                                                 void* to, IFileBase::EPriority priority) override;
  bool CanBuild(const CObjectTag& tag) override;
  const CObjectTag* GetResourceIdByName(const char* name) const override;
  const char* GetResourceNameById(const CObjectId& id) const override;
  ulong GetResourceSize(const CObjectTag& tag) const override;
  uint GetTypeById(const CObjectId& id) const override;
  void SetStore(const rstl::strong_ptr< IObjectStore >& store) override;

  void AddCollection(const rstl::ncrc_ptr< IResourceCollection >& collection);
  void AddCollectionWithPriority(const rstl::ncrc_ptr< IResourceCollection >& collection,
                                 CResourceCollectionManager::EResourceCollectionPriority priority);
  // Starts to load it when it isn't there already.
  IResourceCollection* LoadPakFile(const rstl::string& path,
                                   CResourceCollectionManager::EResourceCollectionPriority priority);
  bool CheckAllCollectionsLoaded();
  rstl::vector< IResourceCollection::CNameTagEntry > GetNameTagTable() const;
  void UnloadResourceCollection(const IResourceCollection& collection);
  void UnloadResourceCollectionByName(const char* name);
  const IResourceCollection* GetResourceCollectionByName(const rstl::string& name) const;
  const IResourceCollection* GetResourceCollectionByContentId(const CObjectId& id) const;
  inline CResourceLoaderManager& LoaderManager() const { return *mLoaderManager; } // the name is a guess

private:
  rstl::strong_ptr< CResourceLoaderManager > mLoaderManager;
  CResourceCollectionManager mCollections;
  rstl::weak_ptr< IObjectStore > mStore;
};
CHECK_SIZEOF(CResourceFactory, 0xc0);
