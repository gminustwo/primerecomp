#include "Kyoto/CResourceLoaderManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CFactoryResourceLoader.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/algorithm.hpp"
#include "Kyoto/Threads/CScopedReaderLock.hpp"
#include "rstl/reserve_more.hpp"

static const ulong kRequestCount = 0x400;

CResourceLoaderManager* CResourceLoaderManager::sInstance;
static CThreadId sLoaderThread;

// The names are guesses.
struct CCompareFactory {
  inline bool operator()(const SFactoryDefinition& a, uint type) const { return a.mType < type; }
  inline bool operator()(uint type, const SFactoryDefinition& b) const { return type < b.mType; }
};
struct CCompareProvider {
  inline bool operator()(const SLoaderDefinition& a, uint type) const {
    return a.mType < type;
  }
  inline bool operator()(uint type, const SLoaderDefinition& b) const {
    return type < b.mType;
  }
};
CResourceLoaderManager::SLoaderRequest::SLoaderRequest(ELoaderRequest request, const CObjectTag& tag,
                                                       int storeId, const CVParamTransfer& params,
                                                       CObjectContainer* container, bool upToDate)
: mRequest(request)
, mTag(tag)
, mStoreId(storeId)
, mParams(params)
, mContainer(container)
, mUpToDate(upToDate) {}

CResourceLoaderManager::CResourceLoaderManager()
: mLoadsDone(0)
, mShutdown(false)
, mReleasing(false)
, mWork(CSynchronizationEvent::kS_Cleared, CSynchronizationEvent::kM_Automatic)
, mRequestLock(CMutex::kR_Yes)
, mStoreId(0) {
  mRequests.reserve(kRequestCount);
  mThread.Run(rstl::string_l("Loading Thread"), StaticThreadMain, this, CThread::kRH_Core2);
  mThread.SetPriority(CThread::kP_BelowNormal);
  if (sInstance == nullptr) {
    sInstance = this;
  }
}

int CResourceLoaderManager::StaticThreadMain(void* self) {
  sLoaderThread = CThread::GetCurrentThreadId();
  static_cast< CResourceLoaderManager* >(self)->ThreadMain();
  sLoaderThread = CThreadId();
  return 0;
}

CResourceLoaderManager::~CResourceLoaderManager() {
  mSelf = rstl::weak_ptr< CResourceLoaderManager >();
  Shutdown();
  if (sInstance == this) {
    sInstance = nullptr;
  }
}

bool CResourceLoaderManager::SetupSharedPtr(const rstl::strong_ptr< CResourceLoaderManager >& self) {
  if (self.get() != this) {
    return false;
  }
  mSelf = self;
  return true;
}

bool CResourceLoaderManager::IsLoaderThread() {
  return sLoaderThread.IsValid() && CThread::GetCurrentThreadId() == sLoaderThread;
}

inline void CResourceLoaderManager::AddRequest(ELoaderRequest request, const CObjectTag& tag, int storeId,
                                               const CVParamTransfer& params, CObjectContainer* container,
                                               bool upToDate) {
  mRequests.push_back(SLoaderRequest(request, tag, storeId, params, container, upToDate));
}

void CResourceLoaderManager::LoadAsync(const CObjectTag& tag, int storeId, const CVParamTransfer& params,
                                       CObjectContainer* container) {
  {
    TScopedMutexLock< CMutex > lock(mRequestLock);
    rstl::reserve_more(mRequests, 1);
    AddRequest(kLR_Load, tag, storeId, params, container, GetLoadUpToDate(storeId));
  }
  mWork.Signal();
}

void CResourceLoaderManager::Destroy(const CObjectTag& tag, int storeId, CObjectContainer* container) {
  {
    TScopedMutexLock< CMutex > lock(mRequestLock);
    rstl::reserve_more(mRequests, 1);
    AddRequest(kLR_Destroy, tag, storeId, CVParamTransfer(), container, false);
  }
  mWork.Signal();
}

void CResourceLoaderManager::DestroyReloaded(const CObjectTag& tag, int storeId, CObjectContainer* container) {
  {
    TScopedMutexLock< CMutex > lock(mRequestLock);
    rstl::reserve_more(mRequests, 1);
    AddRequest(kLR_DestroyReloaded, tag, storeId, CVParamTransfer(), container, true);
  }
  mWork.Signal();
}

void CResourceLoaderManager::AddFactory(const SFactoryDefinition& definition) {
  CScopedWriterLock lock(mFactoryLock);
  mFactories.reserve(mFactories.size() + 1);
  const TFactories::iterator at =
      rstl::lower_bound(mFactories.begin(), mFactories.end(), definition.mType, CCompareFactory());
  mFactories.insert_into(at, 1, rstl::const_counting_iterator< SFactoryDefinition >(&definition, 0));
}

void CResourceLoaderManager::RemoveFactory(const SFactoryDefinition& definition) {
  CScopedWriterLock lock(mFactoryLock);
  const TFactories::iterator at =
      rstl::binary_find(mFactories.begin(), mFactories.end(), definition.mType, CCompareFactory());
  if (at != mFactories.end()) {
    mFactories.erase(at);
  }
}

void CResourceLoaderManager::AddResourceLoaderProvider(uint type, const FLoaderProvider& provider) {
  CScopedWriterLock lock(mProviderLock);
  mProviders.reserve(mProviders.size() + 1);
  const TProviders::iterator at =
      rstl::lower_bound(mProviders.begin(), mProviders.end(), type, CCompareProvider());
  mProviders.emplace(at, SLoaderDefinition{type, provider});
}

inline rstl::ncrc_ptr< IResourceLoader > CResourceLoaderManager::MakeProvidedLoader(uint type) {
  CScopedReaderLock lock(mProviderLock);
  const TProviders::iterator at =
      rstl::binary_find(mProviders.begin(), mProviders.end(), type, CCompareProvider());
  if (at != mProviders.end()) {
    return at->mProvider();
  }
  return rstl::ncrc_ptr< IResourceLoader >();
}

rstl::ncrc_ptr< IResourceLoader > CResourceLoaderManager::FindResourceLoaderForType(uint type) {
  {
    CScopedReaderLock lock(mFactoryLock);
    const TFactories::iterator at =
        rstl::binary_find(mFactories.begin(), mFactories.end(), type, CCompareFactory());
    if (at != mFactories.end()) {
      return rstl::allocate_ncrc_ptr< CFactoryResourceLoader >(TAllocator(), at->mFactory, at->mType);
    }
  }
  return MakeProvidedLoader(type);
}

void CResourceLoaderManager::Shutdown() {
  if (!mShutdown) {
    mShutdown = true;
    mWork.Signal();
    mThread.Join();
  }
}

void CResourceLoaderManager::ThreadMain() {
  while (!mShutdown || !mLoads.empty() || !mReloads.empty() || !mUnloads.empty()) {
    ProcessRequestQueue();
    ProcessBuildList();
    ProcessLoadList();
    ProcessUnloadList();
    if (IsThreadWorkDone()) {
      mWork.Wait();
    } else {
      CThread::YieldCurrentThread();
    }
  }
}

bool CResourceLoaderManager::IsThreadWorkDone() const {
  return mLoads.empty() && mRequests.empty() && mUnloads.empty() && mReloads.empty() && !mShutdown;
}

void CResourceLoaderManager::ProcessLoadAssetRequest(const SLoaderRequest& request) {
  mLoads.push_back(SResourceLoaderDef(request));
}

void CResourceLoaderManager::ProcessReloadAssetRequest(const SLoaderRequest& request) {
  ProcessLoadAssetRequest(request);
  mReloads.push_back(SReloadDef{request.mTag, request.mStoreId, request.mContainer});
}

void CResourceLoaderManager::ProcessRequestQueue() {
  if (CThread::AllowReleaseToBackgroundAndWait(CThread::kIBR_No)) {
    mReleasing = true;
  }
  {
    TScopedMutexLock< CMutex > lock(mRequestLock);
    mProcessing.swap(mRequests);
  }
  while (!mProcessing.empty()) {
    const SLoaderRequest& request = mProcessing.front();
    switch (request.mRequest) {
    case kLR_Load:
      ProcessLoadAssetRequest(request);
      break;
    case kLR_Reload:
      ProcessReloadAssetRequest(request);
      break;
    case kLR_Destroy:
      DestroyAsset(request.mTag, request.mContainer, false);
      break;
    case kLR_DestroyReloaded:
      DestroyAsset(request.mTag, request.mContainer, true);
      break;
    }
    mProcessing.pop_front();
  }
  if (ulong(mProcessing.capacity()) > kRequestCount) {
    rstl::deque< SLoaderRequest >().swap(mProcessing);
    mProcessing.reserve(kRequestCount);
  }
}

rstl::optional_object< CFactoryFnReturn >
CResourceLoaderManager::LoadFromFactory(const SResourceLoaderDef& def, IObjectStore* store,
                                        rstl::optional_object< float > seconds) {
  return def.mLoader->LoadObject(def.mTag, *def.mReader, store, seconds);
}

inline CResourceLoaderManager::TLoadList::iterator
CResourceLoaderManager::EraseLoad(TLoadList::iterator at) {
  const TLoadList::iterator next = mLoads.erase(at);
  __atomic_fetch_add(&mLoadsDone, 1, __ATOMIC_ACQ_REL);
  return next;
}

void CResourceLoaderManager::ProcessLoadList() {
  if (mReleasing || mLoads.empty()) {
    return;
  }
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  rstl::strong_ptr< IObjectStore > store = mStore.lock();
  for (TLoadList::iterator it = mLoads.begin(); it != mLoads.end();) {
    CStopwatch watch;
    if (store.get() == nullptr || mStoreId != it->mStoreId) {
      mStore = CStoreManager::GetStoreById(it->mStoreId);
      mStoreId = it->mStoreId;
      store = mStore.lock();
      if (store.get() == nullptr) {
        it->mContainer->SetFailure(CObjectContainer::kOFC_NoStore);
        it = EraseLoad(it);
        continue;
      }
    }
    if (it->mReader.get() == nullptr) {
      it->mReader.reset(store->GetFactory()->FindResourceReader(it->mTag));
      if (it->mReader.get() == nullptr) {
        it->mContainer->SetFailure(CObjectContainer::kOFC_NoReader);
        it = EraseLoad(it);
        continue;
      }
    }
    if (it->mLoader.get() == nullptr) {
      it->mLoader = FindResourceLoaderForType(it->mTag.GetType());
      if (it->mLoader.get() == nullptr) {
        it->mContainer->SetFailure(CObjectContainer::kOFC_NoLoader);
        it = EraseLoad(it);
        continue;
      }
    }
    const rstl::optional_object< CFactoryFnReturn > result =
        LoadFromFactory(*it, store.get(), rstl::optional_object< float >());
    if (!result.valid()) {
      it->mContainer->SetFailure(CObjectContainer::kOFC_LoaderFailed);
      it = EraseLoad(it);
      continue;
    }
    if (result->GetObj() != nullptr) {
      it->mReader.reset();
      const rstl::auto_ptr< IObj >& object = result->GetObjForTransfer();
      it->mContainer->SetObject(object.owns() ? object.release() : nullptr);
      it->mContainer->SetSuccess();
      it = EraseLoad(it);
    } else {
      ++it;
    }
    if (CThread::AllowReleaseToBackgroundAndWait(CThread::kIBR_No)) {
      mReleasing = true;
      break;
    }
  }
}

void CResourceLoaderManager::ProcessUnloadList() {
  for (TUnloadList::iterator it = mUnloads.begin(); it != mUnloads.end();) {
    CStopwatch watch;
    if (it->mLoader->UnloadObject(it->mContainer->GetObject(), rstl::optional_object< float >())) {
      delete it->mContainer;
      it = mUnloads.erase(it);
    } else {
      ++it;
    }
    if (CThread::AllowReleaseToBackgroundAndWait(CThread::kIBR_No)) {
      mReleasing = true;
    }
  }
}

void CResourceLoaderManager::DestroyAsset(const CObjectTag& tag, CObjectContainer* container, bool) {
  rstl::ncrc_ptr< IResourceLoader > loader;
  for (TLoadList::iterator it = mLoads.begin(); it != mLoads.end(); ++it) {
    if (it->mTag == tag && it->mContainer == container) {
      loader = it->mLoader;
      mLoads.erase(it);
      break;
    }
  }
  if (loader.get() == nullptr && container->GetObject() != nullptr) {
    CScopedReaderLock lock(mProviderLock);
    const TProviders::iterator at =
        rstl::binary_find(mProviders.begin(), mProviders.end(), tag.GetType(), CCompareProvider());
    if (at != mProviders.end()) {
      loader = at->mProvider();
    }
  }
  if (loader.get() == nullptr) {
    delete container->GetObject();
  } else if (!loader->UnloadObject(container->GetObject(), rstl::optional_object< float >())) {
    mUnloads.push_back(SUnloadDef(loader, container));
    return;
  }
  delete container;
}

bool CResourceLoaderManager::ValidateCanLoad(const CObjectTag& tag) {
  return FindResourceLoaderForType(tag.GetType()).get() != nullptr;
}

void CResourceLoaderManager::ProcessBuildList() {}

bool CResourceLoaderManager::GetLoadUpToDate(int) const { return false; }
