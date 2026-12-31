#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/CObjectContainer.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CVParamTransfer.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/deque.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IObjectStore;

struct SLoaderDefinition {
  uint mType;
  TFunctorR< rstl::ncrc_ptr< IResourceLoader > > mProvider;
};
CHECK_SIZEOF(SLoaderDefinition, 0x28);

// Loads and destroys resources on a thread of its own. Anyone may ask for it; the requests are sorted into lists there.
class CResourceLoaderManager {
public:
  typedef TFunctorR< rstl::ncrc_ptr< IResourceLoader > > FLoaderProvider; // the name is a guess

  // The names are guesses.
  enum ELoaderRequest { kLR_Load, kLR_Reload, kLR_Destroy, kLR_DestroyReloaded };

  struct SLoaderRequest {
    SLoaderRequest(ELoaderRequest request, const CObjectTag& tag, int storeId, const CVParamTransfer& params,
                   CObjectContainer* container, bool upToDate);

    ELoaderRequest mRequest;
    CObjectTag mTag;
    int mStoreId;
    CVParamTransfer mParams;
    CObjectContainer* mContainer;
    bool mUpToDate;
  };
  CHECK_SIZEOF(SLoaderRequest, 0x60);

  // A resource being loaded.
  struct SResourceLoaderDef {
    inline SResourceLoaderDef(const SLoaderRequest& request)
    : mTag(request.mTag)
    , mStoreId(request.mStoreId)
    , mParams(request.mParams)
    , mContainer(request.mContainer)
    , x68_(false)
    , mIsReload(request.mRequest == kLR_Reload) {}

    CObjectTag mTag;
    int mStoreId;
    CVParamTransfer mParams;
    rstl::single_ptr< IResourceReader > mReader;
    rstl::ncrc_ptr< IResourceLoader > mLoader;
    CObjectContainer* mContainer;
    bool x68_;
    bool mIsReload;
  };
  CHECK_SIZEOF(SResourceLoaderDef, 0x70);

  // One that is loaded again. The name of the class is a guess.
  struct SReloadDef {
    CObjectTag mTag;
    int mStoreId;
    CObjectContainer* mContainer;
  };
  CHECK_SIZEOF(SReloadDef, 0x40);

  // One whose loader takes its time to destroy it. The name of the class is a guess.
  struct SUnloadDef {
    inline SUnloadDef(rstl::ncrc_ptr< IResourceLoader > loader, CObjectContainer* container)
    : mLoader(loader), mContainer(container) {}

    rstl::ncrc_ptr< IResourceLoader > mLoader;
    CObjectContainer* mContainer;
  };
  CHECK_SIZEOF(SUnloadDef, 0x18);

  CResourceLoaderManager();
  virtual ~CResourceLoaderManager();

  virtual void LoadAsync(const CObjectTag& tag, int storeId, const CVParamTransfer& params,
                         CObjectContainer* container);
  virtual void Destroy(const CObjectTag& tag, int storeId, CObjectContainer* container);
  virtual void DestroyReloaded(const CObjectTag& tag, int storeId, CObjectContainer* container);
  virtual void ThreadMain();
  virtual void ProcessRequestQueue();
  virtual void Shutdown();
  virtual void ProcessBuildList();
  virtual void ProcessLoadList();
  virtual void ProcessUnloadList();
  virtual bool GetLoadUpToDate(int storeId) const;
  virtual void DestroyAsset(const CObjectTag& tag, CObjectContainer* container, bool reloaded);
  virtual bool IsThreadWorkDone() const;
  virtual void ProcessLoadAssetRequest(const SLoaderRequest& request);
  virtual void ProcessReloadAssetRequest(const SLoaderRequest& request);
  virtual rstl::optional_object< CFactoryFnReturn > LoadFromFactory(const SResourceLoaderDef& def,
                                                                    IObjectStore* store,
                                                                    rstl::optional_object< float > seconds);

  bool SetupSharedPtr(const rstl::strong_ptr< CResourceLoaderManager >& self);
  void AddFactory(const SFactoryDefinition& definition);
  void RemoveFactory(const SFactoryDefinition& definition);
  void AddResourceLoaderProvider(uint type, const FLoaderProvider& provider);
  rstl::ncrc_ptr< IResourceLoader > FindResourceLoaderForType(uint type);
  bool ValidateCanLoad(const CObjectTag& tag);

  static bool IsLoaderThread();
  static int StaticThreadMain(void* self);

  static CResourceLoaderManager* sInstance;

private:
  typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(35) > TAllocator;
  typedef rstl::vector< SFactoryDefinition > TFactories;
  typedef rstl::vector< SLoaderDefinition > TProviders;
  typedef rstl::list< SResourceLoaderDef, TAllocator > TLoadList;
  typedef rstl::list< SUnloadDef, TAllocator > TUnloadList;

  // The names of these are guesses: the game inlines them.
  rstl::ncrc_ptr< IResourceLoader > MakeProvidedLoader(uint type);
  void AddRequest(ELoaderRequest request, const CObjectTag& tag, int storeId, const CVParamTransfer& params,
                  CObjectContainer* container, bool upToDate);
  TLoadList::iterator EraseLoad(TLoadList::iterator at);

  CReaderWriterLock mFactoryLock;
  TFactories mFactories; // by type
  CReaderWriterLock mProviderLock;
  TProviders mProviders; // by type
  rstl::deque< SLoaderRequest > mRequests;
  rstl::deque< SLoaderRequest > mProcessing; // the ones the thread has taken
  TLoadList mLoads;
  rstl::list< SReloadDef, TAllocator > mReloads;
  TUnloadList mUnloads;
  int mLoadsDone;
  bool mShutdown;
  bool mReleasing; // the program is to give up the foreground
  CThread mThread;
  CSynchronizationEvent mWork;
  CMutex mRequestLock;
  int mStoreId; // whose objects are being loaded
  rstl::weak_ptr< IObjectStore > mStore;
  rstl::weak_ptr< CResourceLoaderManager > mSelf;
};
CHECK_SIZEOF(CResourceLoaderManager, 0x1f8);
