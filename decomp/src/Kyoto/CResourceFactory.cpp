#include "Kyoto/CResourceFactory.hpp"

#include "Kyoto/CPakFile.hpp"
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/IResourceReader.hpp"

CResourceFactory::CResourceFactory() : mLoaderManager(NEW CResourceLoaderManager()) {
  mLoaderManager->SetupSharedPtr(mLoaderManager);
}

CResourceFactory::~CResourceFactory() {}

bool CResourceFactory::CanBuild(const CObjectTag& tag) { return mCollections.HaveResource(tag.GetId()); }

const CObjectTag* CResourceFactory::GetResourceIdByName(const char* name) const {
  return mCollections.GetResIdByName(name);
}

const char* CResourceFactory::GetResourceNameById(const CObjectId& id) const { return mCollections.GetResNameById(id); }

IResourceReader* CResourceFactory::FindResourceReader(const CObjectTag& tag) {
  return mCollections.GetReaderForResource(tag);
}

void CResourceFactory::AddCollection(const rstl::ncrc_ptr< IResourceCollection >& collection) {
  mCollections.AddCollection(collection);
}

void CResourceFactory::AddCollectionWithPriority(const rstl::ncrc_ptr< IResourceCollection >& collection,
                                                 CResourceCollectionManager::EResourceCollectionPriority priority) {
  mCollections.AddCollectionByPriority(priority, collection);
}

IResourceCollection* CResourceFactory::LoadPakFile(const rstl::string& path,
                                                   CResourceCollectionManager::EResourceCollectionPriority priority) {
  IResourceCollection* collection = mCollections.ResourceCollectionByName(path);
  if (collection == nullptr) {
    const rstl::ncrc_ptr< CPakFile > pak = rstl::make_ncrc_ptr< CPakFile >(path);
    AddCollectionWithPriority(pak, priority);
    collection = pak.get();
  }
  return collection;
}

bool CResourceFactory::CheckAllCollectionsLoaded() { return mCollections.CheckAllCollectionsLoaded(); }

rstl::ncrc_ptr< CFileSystemRequest > CResourceFactory::LoadResourcePartAsyncPrio(const CObjectTag& tag, ulong offset,
                                                                                 ulong size, void* to,
                                                                                 IFileBase::EPriority priority) {
  const rstl::single_ptr< IResourceReader > reader(mCollections.GetReaderForResource(tag));
  return reader->AsyncSeekReadPrio(to, size, IFileBase::kSO_Set, long(offset), priority);
}

ulong CResourceFactory::GetResourceSize(const CObjectTag& tag) const {
  return mCollections.GetResourceSize(tag.GetId());
}

uint CResourceFactory::GetTypeById(const CObjectId& id) const { return mCollections.GetTypeById(id); }

rstl::vector< IResourceCollection::CNameTagEntry > CResourceFactory::GetNameTagTable() const {
  return mCollections.GetNameTagTable();
}

void CResourceFactory::UnloadResourceCollection(const IResourceCollection& collection) {
  mCollections.UnloadResourceCollection(collection);
}

void CResourceFactory::UnloadResourceCollectionByName(const char* name) {
  mCollections.UnloadResourceCollectionByName(name);
}

const IResourceCollection* CResourceFactory::GetResourceCollectionByName(const rstl::string& name) const {
  return mCollections.GetResourceCollectionByName(name);
}

const IResourceCollection* CResourceFactory::GetResourceCollectionByContentId(const CObjectId& id) const {
  return mCollections.GetResourceCollectionByContentId(id);
}

void CResourceFactory::SetStore(const rstl::strong_ptr< IObjectStore >& store) { mStore = store; }
