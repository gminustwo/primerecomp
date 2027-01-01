#include "Kyoto/CResourceCollectionManager.hpp"

#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Threads/CScopedReaderLock.hpp"

CResourceCollectionManager::CResourceCollectionManager() : mCollections(kRCP_Count, TCollections()) {}

void CResourceCollectionManager::AddCollection(const rstl::ncrc_ptr< IResourceCollection >& collection) {
  AddCollectionByPriority(kRCP_Default, collection);
}

void CResourceCollectionManager::AddCollectionByPriority(EResourceCollectionPriority priority,
                                                         const rstl::ncrc_ptr< IResourceCollection >& collection) {
  CScopedWriterLock lock(mLock);
  TCollections& collections = mCollections[priority];
  for (TCollections::const_iterator it = collections.begin(); it != collections.end(); ++it) {
    if ((*it)->GetCollectionName() == collection->GetCollectionName()) {
      return;
    }
  }
  collections.reserve_back(1);
  collections.push_back(collection);
}

bool CResourceCollectionManager::CheckAllCollectionsLoaded() {
  CScopedReaderLock lock(mLock);
  bool loaded = true;
  for (TPriorities::iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::iterator it = (*list).begin(); it != (*list).end(); ++it) {
      loaded &= (*it)->CheckLoaded();
    }
  }
  return loaded;
}

const CObjectTag* CResourceCollectionManager::GetResIdByName(const char* name) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        const CObjectTag* tag = collection.GetResIdByName(name);
        if (tag != nullptr) {
          return tag;
        }
      }
    }
  }
  return nullptr;
}

const char* CResourceCollectionManager::GetResNameById(const CObjectId& id) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        const char* name = collection.GetResNameById(id);
        if (name != nullptr) {
          return name;
        }
      }
    }
  }
  return nullptr;
}

IResourceReader* CResourceCollectionManager::GetReaderForResource(const CObjectTag& tag) const {
  CScopedReaderLock lock(mLock);
  if (tag.GetRequester() == CObjectId::Invalid()) {
    for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
      for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
        const IResourceCollection& collection = **it;
        if (collection.IsLoaded()) {
          IResourceReader* reader = collection.GetReaderForResource(tag.GetId());
          if (reader != nullptr) {
            return reader;
          }
        }
      }
    }
  } else {
    for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
      for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
        const IResourceCollection& collection = **it;
        if (collection.IsLoaded() && collection.HasResource(tag.GetRequester())) {
          IResourceReader* reader = collection.GetReaderForResource(tag.GetId());
          if (reader != nullptr) {
            return reader;
          }
        }
      }
      for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
        const IResourceCollection& collection = **it;
        if (collection.IsLoaded()) {
          IResourceReader* reader = collection.GetReaderForResource(tag.GetId());
          if (reader != nullptr) {
            return reader;
          }
        }
      }
    }
  }
  return nullptr;
}

bool CResourceCollectionManager::HaveResource(const CObjectId& id) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded() && collection.HasResource(id)) {
        return true;
      }
    }
  }
  return false;
}

ulong CResourceCollectionManager::GetResourceSize(const CObjectId& id) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        const ulong size = collection.GetResourceSize(id);
        if (size != 0) {
          return size;
        }
      }
    }
  }
  return 0;
}

uint CResourceCollectionManager::GetTypeById(const CObjectId& id) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        const uint type = collection.GetTypeById(id);
        if (type != '----') {
          return type;
        }
      }
    }
  }
  return '----';
}

rstl::vector< IResourceCollection::CNameTagEntry > CResourceCollectionManager::GetNameTagTable() const {
  rstl::vector< IResourceCollection::CNameTagEntry > entries;
  CScopedReaderLock lock(mLock);
  int count = 0;
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        count += collection.GetNameTagTable()->size();
      }
    }
  }
  entries.reserve(ulong(count));
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded()) {
        const rstl::vector< IResourceCollection::CNameTagEntry >& table = *collection.GetNameTagTable();
        entries.insert_into(entries.end(), ulong(table.size()), table.begin());
      }
    }
  }
  return entries;
}

void CResourceCollectionManager::UnloadResourceCollection(const IResourceCollection& collection) {
  CScopedWriterLock lock(mLock);
  for (TPriorities::iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::iterator it = (*list).begin(); it != (*list).end();) {
      if ((*it).get() == &collection) {
        it = (*list).erase(it);
      } else {
        ++it;
      }
    }
  }
}

void CResourceCollectionManager::UnloadResourceCollectionByName(const char* name) {
  CScopedWriterLock lock(mLock);
  for (TPriorities::iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::iterator it = (*list).begin(); it != (*list).end();) {
      if ((*it)->GetCollectionName().compare(name) == 0) {
        it = (*list).erase(it);
      } else {
        ++it;
      }
    }
  }
}

const IResourceCollection* CResourceCollectionManager::GetResourceCollectionByName(const rstl::string& name) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.GetCollectionName() == name) {
        return &collection;
      }
    }
  }
  return nullptr;
}

IResourceCollection* CResourceCollectionManager::ResourceCollectionByName(const rstl::string& name) {
  CScopedReaderLock lock(mLock);
  for (TPriorities::iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::iterator it = (*list).begin(); it != (*list).end(); ++it) {
      IResourceCollection& collection = *(*it).get();
      if (collection.GetCollectionName() == name) {
        return &collection;
      }
    }
  }
  return nullptr;
}

const IResourceCollection* CResourceCollectionManager::GetResourceCollectionByContentId(const CObjectId& id) const {
  CScopedReaderLock lock(mLock);
  for (TPriorities::const_iterator list = mCollections.begin(); list != mCollections.end(); ++list) {
    for (TCollections::const_iterator it = (*list).begin(); it != (*list).end(); ++it) {
      const IResourceCollection& collection = **it;
      if (collection.IsLoaded() && collection.HasResource(id)) {
        return &collection;
      }
    }
  }
  return nullptr;
}
