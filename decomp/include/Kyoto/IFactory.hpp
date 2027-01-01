#pragma once

#include "Kyoto/IFileBase.hpp"
#include "types.h"

class CFileSystemRequest;
class CObjectId;
class CObjectTag;
class CResourceFactory;
class IObjectStore;
class IResourceReader;

namespace rstl {
template < typename T >
class strong_ptr;
}

// What makes resources; the game's is CResourceFactory. What the functions return is known from it.
class IFactory {
public:
  virtual ~IFactory() {}
  virtual IResourceReader* FindResourceReader(const CObjectTag& tag) = 0;
  virtual rstl::ncrc_ptr< CFileSystemRequest > LoadResourcePartAsyncPrio(const CObjectTag& tag, ulong offset,
                                                                         ulong size, void* to,
                                                                         IFileBase::EPriority priority) = 0;
  virtual bool CanBuild(const CObjectTag& tag) = 0;
  // Null when nothing has that name.
  virtual const CObjectTag* GetResourceIdByName(const char* name) const = 0;
  virtual const char* GetResourceNameById(const CObjectId& id) const = 0;
  virtual ulong GetResourceSize(const CObjectTag& tag) const = 0;
  virtual uint GetTypeById(const CObjectId& id) const = 0;
  virtual void SetStore(const rstl::strong_ptr< IObjectStore >& store) = 0;
};

extern IFactory* gpResourceFactory;
extern CResourceFactory* gpResourceFactoryImpl; // the same one
