#include "Kyoto/Graphics/CRenderManager.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContextCache.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneHandle.hpp"
#include "Kyoto/Graphics/CSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "rstl/reserve_by_doubling.hpp"

// The first free place, or a new one.
template < typename T >
static inline int store(rstl::vector< rstl::ncrc_ptr< T > >& items, const rstl::ncrc_ptr< T >& item) {
  for (int i = 0; i < items.size(); ++i) {
    if (!items[i]) {
      items[i] = item;
      return i;
    }
  }
  items.reserve(items.size() + 1);
  items.push_back(item);
  return items.size() - 1;
}

CRenderManager::CRenderManager() : mContexts(rstl::make_ncrc_ptr< CGraphicsDeviceContextCache >(2)) {
  NRenderMemory::initialize();
  mGraveyard.reserve(128);
}

CRenderManager::~CRenderManager() { NRenderMemory::shutdown(); }

bool CRenderManager::BuildScene(ISceneHandle& handle, const rstl::ncrc_ptr< CSceneTransferLock >& lock,
                                ISceneGameData* (*gameDataBuilder)(CScene&)) {
  const rstl::ncrc_ptr< CScene > scene = rstl::make_ncrc_ptr< CScene >(lock, mContexts, gameDataBuilder);
  static_cast< CSceneHandle& >(handle).SetIndex(store(mScenes, scene));
  return true;
}

bool CRenderManager::DestroyScene(ISceneHandle& handle) {
  mScenes[GetSceneIndex(handle)].reset();
  static_cast< CSceneHandle& >(handle).SetIndex(-1);
  return true;
}

int CRenderManager::GetSceneIndex(const ISceneHandle& handle) const {
  return static_cast< const CSceneHandle& >(handle).GetIndex();
}

bool CRenderManager::SyncScene(ISceneHandle& handle, CSceneNodeTransitions& transitions) {
  const rstl::ncrc_ptr< CScene > scene = SceneByHandle(handle);
  if (!scene) {
    return false;
  }
  scene->PullNodeTransferData(transitions);
  scene->PostPullUpdate();
  return true;
}

rstl::ncrc_ptr< CScene > CRenderManager::SceneByHandle(const ISceneHandle& handle) {
  return mScenes[GetSceneIndex(handle)];
}

bool CRenderManager::SimulateScene(ISceneHandle& handle, float dt) {
  const rstl::ncrc_ptr< CScene > scene = SceneByHandle(handle);
  if (!scene) {
    return false;
  }
  scene->SimulateScene(dt);
  return true;
}

bool CRenderManager::AddSceneNode(const ISceneHandle& sceneHandle, ISceneNodeHandle& node,
                                  const ISceneNodeBuilder& builder) {
  const rstl::ncrc_ptr< CScene > scene = SceneByHandle(sceneHandle);
  if (!scene) {
    return false;
  }
  scene->AddSceneNode(static_cast< CSceneNodeHandle& >(node), builder);
  return true;
}

bool CRenderManager::RemoveSceneNode(const ISceneHandle& sceneHandle, ISceneNodeHandle& handle) {
  const rstl::ncrc_ptr< CScene > scene = SceneByHandle(sceneHandle);
  if (!scene) {
    return false;
  }
  rstl::rc_ptr< CSceneNode > node = scene->RemoveNode(static_cast< CSceneNodeHandle& >(handle));
  if (node) {
    rstl::reserve_by_doubling(mGraveyard, ulong(long(mGraveyard.size()) + 1), 1);
    mGraveyard.push_back(rstl::move(node));
  }
  return true;
}

bool CRenderManager::DeliverSceneNodeMessage(const ISceneHandle& sceneHandle, ISceneNodeHandle& node,
                                             const CSceneNodeMsg& msg) {
  const rstl::ncrc_ptr< CScene > scene = SceneByHandle(sceneHandle);
  if (!scene) {
    return false;
  }
  scene->DeliverSceneNodeMsg(node, msg);
  return true;
}

bool CRenderManager::ProcessSceneNodeGraveyard(const rstl::optional_object< float >& timeLimit) {
  if (timeLimit.valid()) {
    const long start = CStopwatch::Now();
    while (CStopwatch::ToSeconds(CStopwatch::Now() - start) < *timeLimit && !mGraveyard.empty()) {
      mGraveyard.pop_back();
    }
    return !mGraveyard.empty();
  }
  mGraveyard.clear();
  return false;
}

bool CRenderManager::BuildRenderJob(IRenderJobHandle& handle, const IRenderJobBuilder& builder) {
  const rstl::ncrc_ptr< IRenderJob > job = builder.Build();
  if (!job) {
    return false;
  }
  static_cast< CRenderJobHandle& >(handle).SetIndex(store(mJobs, job));
  return true;
}

bool CRenderManager::DestroyRenderJob(IRenderJobHandle& handle) {
  mJobs[GetJobIndex(handle)].reset();
  static_cast< CRenderJobHandle& >(handle).SetIndex(-1);
  return true;
}

int CRenderManager::GetJobIndex(const IRenderJobHandle& handle) const {
  return static_cast< const CRenderJobHandle& >(handle).GetIndex();
}

bool CRenderManager::ExecuteJob(const IRenderJobHandle& handle, const ISceneHandle* sceneHandle) {
  rstl::ncrc_ptr< CScene > scene;
  if (sceneHandle != nullptr) {
    scene = SceneByHandle(*sceneHandle);
    if (!scene) {
      return false;
    }
  }
  const rstl::ncrc_ptr< IRenderJob > job = JobByHandle(handle);
  if (!job) {
    return false;
  }
  job->Execute(*this, scene.get());
  return true;
}

rstl::ncrc_ptr< IRenderJob > CRenderManager::JobByHandle(const IRenderJobHandle& handle) {
  return mJobs[GetJobIndex(handle)];
}

bool CRenderManager::DeliverJobMessage(IRenderJobHandle& handle, const CRenderJobMsg& msg) {
  const rstl::ncrc_ptr< IRenderJob > job = JobByHandle(handle);
  if (!job) {
    return false;
  }
  job->HandleMsg(*this, msg);
  return true;
}
