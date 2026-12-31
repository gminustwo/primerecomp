#pragma once

#include "Kyoto/Graphics/CRenderTimer.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContextCache;
class CRenderJobMsg;
class CScene;
class CSceneNode;
class CSceneNodeMsg;
class CSceneNodeTransitions;
class CSceneTransferLock;
class IRenderJob;
class IRenderJobBuilder;
class IRenderJobHandle;
class ISceneGameData;
class ISceneHandle;
class ISceneNodeBuilder;
class ISceneNodeHandle;

// The graphics thread's side of everything: its scenes and the jobs that draw them. The game's side has handles for
// them. False from a function: there is no such scene or job. The names of the fields are guesses.
class CRenderManager {
public:
  CRenderManager();
  ~CRenderManager();

  bool BuildScene(ISceneHandle& handle, const rstl::ncrc_ptr< CSceneTransferLock >& lock,
                  ISceneGameData* (*gameDataBuilder)(CScene&));
  bool DestroyScene(ISceneHandle& handle);
  int GetSceneIndex(const ISceneHandle& handle) const;
  bool SyncScene(ISceneHandle& handle, CSceneNodeTransitions& transitions);
  rstl::ncrc_ptr< CScene > SceneByHandle(const ISceneHandle& handle);
  bool SimulateScene(ISceneHandle& handle, float dt);
  bool AddSceneNode(const ISceneHandle& scene, ISceneNodeHandle& node, const ISceneNodeBuilder& builder);
  bool RemoveSceneNode(const ISceneHandle& scene, ISceneNodeHandle& node);
  bool DeliverSceneNodeMessage(const ISceneHandle& scene, ISceneNodeHandle& node, const CSceneNodeMsg& msg);
  // True when some are left. Without a time in seconds it takes all of them.
  bool ProcessSceneNodeGraveyard(const rstl::optional_object< float >& timeLimit);

  bool BuildRenderJob(IRenderJobHandle& handle, const IRenderJobBuilder& builder);
  bool DestroyRenderJob(IRenderJobHandle& handle);
  int GetJobIndex(const IRenderJobHandle& handle) const;
  bool ExecuteJob(const IRenderJobHandle& handle, const ISceneHandle* scene);
  rstl::ncrc_ptr< IRenderJob > JobByHandle(const IRenderJobHandle& handle);
  bool DeliverJobMessage(IRenderJobHandle& handle, const CRenderJobMsg& msg);

  // The names are guesses.
  inline CGraphicsDeviceContextCache& ContextCache() { return *mContexts; }
  inline NRenderUtil::CRenderTimer& Timer() { return mTimer; }

private:
  rstl::vector< rstl::ncrc_ptr< CScene > > mScenes;
  rstl::vector< rstl::ncrc_ptr< IRenderJob > > mJobs;
  rstl::ncrc_ptr< CGraphicsDeviceContextCache > mContexts;
  NRenderUtil::CRenderTimer mTimer;
  // Nodes that are out of their scenes: taking them apart may wait.
  rstl::vector< rstl::rc_ptr< CSceneNode >,
                rstl::tracked_allocator< (IAllocator::ECategory)7, (IAllocator::EHint)0, 8 > >
      mGraveyard;
};
CHECK_SIZEOF(CRenderManager, 0xf8);
