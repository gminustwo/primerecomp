#include "Kyoto/Graphics/CSceneProxy.hpp"

#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/CSceneHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeCommand.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CSceneNodeTransitions.hpp"
#include "Kyoto/Graphics/CSceneTransferLock.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "rstl/reserve_by_doubling.hpp"

// The name is a guess.
static ISceneGameData* (*sBuildSceneGameData)(CScene&);

// The name is a guess.
static inline void add_command(CSceneNodeCommand* command) {
  CGraphicsThreadProxy::AddGraphicsCommand(rstl::single_ptr< CGraphicsCommand >(command));
}

void NSceneProxy::set_scene_game_data_builder_fn(ISceneGameData* (*build)(CScene&)) { sBuildSceneGameData = build; }

CSceneProxy::CSceneProxy(const rstl::ncrc_ptr< CSceneProxy >& parent, bool active)
: mParent(parent)
, mActive(active)
, mGroupId(0)
, mMutex(CMutex::kR_Yes)
, mBatchMode(kBM_None)
, mChildGroupIds(1) {
  if (IsRootSceneProxy()) {
    mTransferLock = rstl::make_ncrc_ptr< CSceneTransferLock >(CSceneTransferLock::kP_Alternate);
    mHandle = rstl::make_ncrc_ptr< CSceneHandle >();
    add_command(CSceneNodeCommand::BuildCreateSceneCommand(mHandle, mTransferLock, sBuildSceneGameData));
  }
}

bool CSceneProxy::IsRootSceneProxy() const { return mParent.get() == nullptr; }

CSceneProxy::~CSceneProxy() {
  if (IsRootSceneProxy()) {
    FlushQueuedCommands();
    add_command(CSceneNodeCommand::BuildDestroySceneCommand(mHandle));
  }
  if (!IsRootSceneProxy() && mGroupId != 0) {
    mParent->FreeChildGroupId(mGroupId);
    mGroupId = 0;
  }
}

void CSceneProxy::FlushQueuedCommands() {
  mMutex.Lock();
  for (const SQueuedGraphicsCommand& command : mQueuedCommands) {
    switch (command.mType) {
    case SQueuedGraphicsCommand::kT_Create:
      add_command(CSceneNodeCommand::BuildCreateSceneNodeCommand(mHandle, command.mNode, command.mBuilder));
      break;
    case SQueuedGraphicsCommand::kT_Destroy:
      add_command(CSceneNodeCommand::BuildDestroySceneNodeCommand(mHandle, command.mNode));
      break;
    default:
      break;
    }
  }
  mQueuedCommands.clear();
  mMutex.Unlock();
}

void CSceneProxy::FreeChildGroupId(uchar id) {
  if (id == 0) {
    return;
  }
  mMutex.Lock();
  mChildGroupIds &= ~(1u << id);
  mMutex.Unlock();
}

void CSceneProxy::SetActive(bool active) {
  mMutex.Lock();
  if (mActive != active) {
    mActive = active;
    for (CSceneNodeProxy* node = mNodes.first(); node != nullptr; node = mNodes.next(*node)) {
      node->__SetSceneActive(active);
    }
  }
  mMutex.Unlock();
}

bool CSceneProxy::HasDefaultGroupId() const { return mGroupId == 0; }

rstl::ncrc_ptr< ISceneNodeHandle >
CSceneProxy::BuildSceneNode(CSceneNodeProxy& node, const rstl::auto_ptr< ISceneNodeBuilder >& builder) {
  mMutex.Lock();
  mNodes.push_back(node);
  mMutex.Unlock();

  rstl::ncrc_ptr< ISceneNodeHandle > handle = rstl::allocate_ncrc_ptr< CSceneNodeHandle >(
      rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >());
  CSceneProxy* root = RootSceneProxy();
  if (CGraphicsThreadProxy::IsThisMainThread()) {
    root->FlushQueuedCommands();
    add_command(CSceneNodeCommand::BuildCreateSceneNodeCommand(root->mHandle, handle, builder));
  } else {
    SQueuedGraphicsCommand command;
    command.mType = SQueuedGraphicsCommand::kT_Create;
    command.mNode = handle;
    command.mBuilder = builder;
    root->AddQueuedCommand(command);
  }
  return handle;
}

CSceneProxy* CSceneProxy::RootSceneProxy() {
  CSceneProxy* scene = this;
  while (scene->mParent.get() != nullptr) {
    scene = scene->mParent.get();
  }
  return scene;
}

void CSceneProxy::AddQueuedCommand(const SQueuedGraphicsCommand& command) {
  mMutex.Lock();
  rstl::reserve_by_doubling(mQueuedCommands, mQueuedCommands.size() + 1, 1);
  mQueuedCommands.push_back(command);
  mMutex.Unlock();
}

void CSceneProxy::DestroySceneNode(CSceneNodeProxy& node) {
  mMutex.Lock();
  if (node.mInSyncList) {
    node.mInSyncList = false;
    RemoveSyncNode(node);
  }
  mNodes.remove(node);
  if (mBatchMode == kBM_None) {
    CSceneProxy* root = RootSceneProxy();
    if (CGraphicsThreadProxy::IsThisMainThread()) {
      root->FlushQueuedCommands();
      add_command(CSceneNodeCommand::BuildDestroySceneNodeCommand(root->mHandle, node.mNode));
    } else {
      SQueuedGraphicsCommand command;
      command.mType = SQueuedGraphicsCommand::kT_Destroy;
      command.mNode = node.mNode;
      root->AddQueuedCommand(command);
    }
  } else {
    mBatch.push_back(node.mNode);
  }
  mMutex.Unlock();
}

void CSceneProxy::RemoveSyncNode(CSceneNodeProxy& node) {
  CSceneProxy* root = RootSceneProxy();
  root->mMutex.Lock();
  root->mSyncNodes.remove(node);
  root->mMutex.Unlock();
}

void CSceneProxy::SyncNodesToTransferBin() {
  if (!IsRootSceneProxy()) {
    return;
  }
  FlushQueuedCommands();
  CScopedSceneTransferLock lock(*mTransferLock, CScopedSceneTransferLock::kLT_Push);
  mMutex.Lock();
  for (CSceneNodeProxy* node = mSyncNodes.first(); node != nullptr;) {
    CSceneNodeProxy* next = mSyncNodes.next(*node); // the node may leave the list
    node->__SyncToTransferBin();
    node = next;
  }
  mMutex.Unlock();
}

void CSceneProxy::RequestRemoteNodeSync() {
  if (!IsRootSceneProxy()) {
    return;
  }
  TScopedMutexLock< CMutex > lock(mMutex);
  FlushQueuedCommands();
  rstl::ncrc_ptr< CSceneNodeTransitions >& transitions = CurrentTransitionNodesList();
  rstl::single_ptr< CGraphicsCommand > command(CSceneNodeCommand::BuildSyncSceneCommand(mHandle, transitions));
  CGraphicsThreadProxy::AddGraphicsCommand(rstl::move(command));
  transitions.reset();
}

rstl::ncrc_ptr< CSceneNodeTransitions >& CSceneProxy::CurrentTransitionNodesList() {
  if (mCurrentTransitions.get() == nullptr) {
    for (const rstl::ncrc_ptr< CSceneNodeTransitions >& transitions : mTransitions) {
      if (transitions.unique()) {
        mCurrentTransitions = transitions;
        break;
      }
    }
    if (mCurrentTransitions.get() == nullptr) {
      rstl::reserve_by_doubling(mTransitions, mTransitions.size() + 1, 1);
      mTransitions.push_back(rstl::make_ncrc_ptr< CSceneNodeTransitions >());
      mCurrentTransitions = mTransitions.back();
    }
  }
  return mCurrentTransitions;
}

void CSceneProxy::RequestRemoteNodeSimulate(float dt) {
  if (!IsRootSceneProxy()) {
    return;
  }
  FlushQueuedCommands();
  add_command(CSceneNodeCommand::BuildSimulateSceneCommand(mHandle, dt));
}

void CSceneProxy::AddSyncNode(CSceneNodeProxy& node) {
  CSceneProxy* root = RootSceneProxy();
  root->mMutex.Lock();
  root->mSyncNodes.push_back(node);
  root->CurrentTransitionNodesList()->AddActivationHandle(node.mNode);
  root->mMutex.Unlock();
}

void CSceneProxy::DeliverSceneNodeMsg(const rstl::ncrc_ptr< ISceneNodeHandle >& node, const CSceneNodeMsg& msg) {
  CSceneProxy* root = RootSceneProxy();
  root->FlushQueuedCommands();
  add_command(CSceneNodeCommand::BuildDeliverMsgSceneNodeCommand(root->mHandle, node, msg));
}

void CSceneProxy::RequestGroupIdFromParent() {
  if (!IsRootSceneProxy()) {
    mGroupId = mParent->AllocateChildGroupId();
  }
}

void CSceneProxy::SetGroupId(uchar id) { mGroupId = id; }

uchar CSceneProxy::AllocateChildGroupId() {
  uchar id = 0;
  mMutex.Lock();
  for (uint i = 0; i < 32; ++i) {
    if ((mChildGroupIds & (1u << i)) == 0) {
      mChildGroupIds |= 1u << i;
      id = uchar(i);
      break;
    }
  }
  mMutex.Unlock();
  return id;
}

void CSceneProxy::BeginBatchMode(EBatchMode mode, uint count) {
  mMutex.Lock();
  mBatchMode = mode;
  mBatch.clear();
  mBatch.reserve(count);
  mMutex.Unlock();
}

void CSceneProxy::EndBatchMode() {
  mMutex.Lock();
  if (!mBatch.empty()) {
    if (mBatchMode == kBM_Destroy) {
      CSceneProxy* root = RootSceneProxy();
      root->FlushQueuedCommands();
      add_command(CSceneNodeCommand::BuildBatchDestroySceneNodeCommand(root->mHandle, mBatch));
    }
    mBatch.clear();
  }
  mBatchMode = kBM_None;
  mMutex.Unlock();
}

void CSceneProxy::UpdateForShutdown() { FlushQueuedCommands(); }

void CSceneProxy::ValidateReadyForDelete() {}

const CSceneProxy* CSceneProxy::GetRootSceneProxy() const {
  const CSceneProxy* scene = this;
  while (scene->mParent.get() != nullptr) {
    scene = scene->mParent.get();
  }
  return scene;
}

CSceneProxy::SQueuedGraphicsCommand::SQueuedGraphicsCommand() : mType(kT_Invalid) {}

CSceneProxy::SQueuedGraphicsCommand::~SQueuedGraphicsCommand() {}
