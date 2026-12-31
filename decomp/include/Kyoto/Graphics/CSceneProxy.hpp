#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CScene;
class CSceneNodeMsg;
class CSceneNodeTransitions;
class CSceneTransferLock;
class ISceneGameData;
class ISceneHandle;

namespace NSceneProxy {
void set_scene_game_data_builder_fn(ISceneGameData* (*build)(CScene&));
} // namespace NSceneProxy

// A renderer's scene, for the game's side. One inside another is only a group of its nodes that can be turned off
// together: everything that the graphics thread hears comes from the outermost. The names of the fields, and of the
// functions that are inline, are guesses.
class CSceneProxy {
public:
  // What happens to the nodes that are destroyed until it ends.
  enum EBatchMode {
    kBM_None = -1,
    kBM_Destroy, // one command for all of them
  };

  // What another thread than the main one wants to be done.
  struct SQueuedGraphicsCommand {
    enum EType { kT_Invalid = -1, kT_Create, kT_Destroy };

    SQueuedGraphicsCommand();
    ~SQueuedGraphicsCommand();
    inline SQueuedGraphicsCommand(const SQueuedGraphicsCommand& other)
    : mType(other.mType), mNode(other.mNode), mBuilder(other.mBuilder) {}

    EType mType;
    rstl::ncrc_ptr< ISceneNodeHandle > mNode;
    rstl::auto_ptr< ISceneNodeBuilder > mBuilder;
  };

  CSceneProxy(const rstl::ncrc_ptr< CSceneProxy >& parent, bool active);
  ~CSceneProxy();

  bool IsRootSceneProxy() const;
  CSceneProxy* RootSceneProxy();
  const CSceneProxy* GetRootSceneProxy() const;
  void SetActive(bool active);
  void UpdateForShutdown();
  void ValidateReadyForDelete();

  bool HasDefaultGroupId() const;
  void RequestGroupIdFromParent();
  void SetGroupId(uchar id);
  uchar AllocateChildGroupId();
  void FreeChildGroupId(uchar id);

  rstl::ncrc_ptr< ISceneNodeHandle > BuildSceneNode(CSceneNodeProxy& node,
                                                    const rstl::auto_ptr< ISceneNodeBuilder >& builder);
  void DestroySceneNode(CSceneNodeProxy& node);
  void AddSyncNode(CSceneNodeProxy& node);
  void RemoveSyncNode(CSceneNodeProxy& node);
  void DeliverSceneNodeMsg(const rstl::ncrc_ptr< ISceneNodeHandle >& node, const CSceneNodeMsg& msg);
  void BeginBatchMode(EBatchMode mode, uint count);
  void EndBatchMode();

  void SyncNodesToTransferBin();
  void RequestRemoteNodeSync();
  void RequestRemoteNodeSimulate(float dt);

  inline bool IsActive() const { return mActive; }
  inline uchar GetGroupId() const { return mGroupId; }
  inline const rstl::ncrc_ptr< ISceneHandle >& GetHandle() const { return mHandle; } // the name is a guess

private:
  void AddQueuedCommand(const SQueuedGraphicsCommand& command);
  void FlushQueuedCommands();
  rstl::ncrc_ptr< CSceneNodeTransitions >& CurrentTransitionNodesList();

  rstl::ncrc_ptr< CSceneProxy > mParent;
  rstl::intrusive_list< rstl::intrusive_member_hook_accessor< CSceneNodeProxy, CSceneNodeProxy::TSceneHook,
                                                              &CSceneNodeProxy::mSceneHook > >
      mNodes;
  // The active ones, of the scenes in it too.
  rstl::intrusive_list< rstl::intrusive_member_hook_accessor< CSceneNodeProxy, CSceneNodeProxy::TSyncHook,
                                                              &CSceneNodeProxy::mSyncHook > >
      mSyncNodes;
  rstl::ncrc_ptr< CSceneTransferLock > mTransferLock;
  rstl::ncrc_ptr< ISceneHandle > mHandle;
  bool mActive;
  uchar mGroupId;
  rstl::vector< SQueuedGraphicsCommand > mQueuedCommands;
  CMutex mMutex;
  rstl::ncrc_ptr< CSceneNodeTransitions > mCurrentTransitions;
  rstl::vector< rstl::ncrc_ptr< CSceneNodeTransitions > > mTransitions; // used again when the scene is done with them
  EBatchMode mBatchMode;
  rstl::vector< rstl::ncrc_ptr< ISceneNodeHandle > > mBatch;
  uint mChildGroupIds; // a bit for each that is taken
};
CHECK_SIZEOF(CSceneProxy, 0xd8);
CHECK_SIZEOF(CSceneProxy::SQueuedGraphicsCommand, 0x28);
