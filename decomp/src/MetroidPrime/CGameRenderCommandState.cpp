#include "MetroidPrime/CGameRenderCommandState.hpp"

#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

CGameRenderCommand::CGameRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node)
: mId(id), mNode(node), mPriority(0) {}

CGameRenderCommand::CGameRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node, int priority)
: mId(id), mNode(node), mPriority(priority) {}

CGameRenderCommand::~CGameRenderCommand() {}

SGameCommandThermalState::SGameCommandThermalState() : mColor(0.0f, 0.0f, 0.0f, 1.0f), mScale(0.0f), mTime(0.0f) {}

SGameCommandXRayState::SGameCommandXRayState() : mAmount(0.0f), x4_(0.0f), x8_(0.0f), mTime(0.0f) {}

template < typename T >
static inline void store(rstl::vector< T, CGameRenderCommandState::TAllocator >& items, T&& item) {
  rstl::reserve_by_doubling(items, ulong(long(items.size()) + 1), 1);
  items.push_back(rstl::move(item));
}

template < typename T >
static inline void store(rstl::vector< T, CGameRenderCommandState::TAllocator >& items, const T& item) {
  rstl::reserve_by_doubling(items, ulong(long(items.size()) + 1), 1);
  items.push_back(item);
}

template < typename T >
static inline rstl::memory_array< const T >
as_array(const rstl::vector< T, CGameRenderCommandState::TAllocator >& items) {
  return rstl::memory_array< const T >(items.data(), items.size());
}

CGameRenderCommandState::CGameRenderCommandState(ulong pageSize, const rstl::ncrc_ptr< TCachedPages >& pages)
: mAllocator(pageSize, *pages), mPageSize(pageSize), mPages(pages), mFrameCount(0) {}

CGameRenderCommandState::~CGameRenderCommandState() {}

void CGameRenderCommandState::Reset() {
  mAllocator.reset(mPageSize);
  mPreRenderHandles.clear();
  mDepthPrePassCommands.clear();
  mUnsortedCommands.clear();
  mDepthSortedCommands.clear();
  mUnsortedThermalCommands.clear();
  mDepthSortedThermalCommands.clear();
  mPrioritySortedCommands.clear();
  mSamusFaceReflectionCommands.clear();
  mPauseScreenModelCommands.clear();
  mPostGUICommands.clear();
  mPostOpaqueCommands.clear();
  mSilhouetteCommands.clear();
  mUnsortedDecalCommands.clear();
  mDepthSortedDecalCommands.clear();
  mShadowNodeHandles.clear();
  mSortedDepthInfo.clear();
  mSortedPlaneBinInfo.clear();
  mSortedDepthCounts.clear();
  mState = SState();
}

void CGameRenderCommandState::AddPreRenderHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) {
  store(mPreRenderHandles, node);
}

void CGameRenderCommandState::StoreDepthPrePassCommand(TCommandPtr&& command) {
  store(mDepthPrePassCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreUnsortedCommand(TCommandPtr&& command) {
  store(mUnsortedCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreDepthSortedCommand(TCommandPtr&& command) {
  store(mDepthSortedCommands, rstl::move(command));
}

void CGameRenderCommandState::StorePrioritySortedCommand(TCommandPtr&& command) {
  store(mPrioritySortedCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreUnsortedThermalCommand(TCommandPtr&& command) {
  store(mUnsortedThermalCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreDepthSortedThermalCommand(TCommandPtr&& command) {
  store(mDepthSortedThermalCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreSamusFaceReflectionCommand(TCommandPtr&& command) {
  store(mSamusFaceReflectionCommands, rstl::move(command));
}

void CGameRenderCommandState::StorePauseScreenModelCommand(TCommandPtr&& command) {
  store(mPauseScreenModelCommands, rstl::move(command));
}

void CGameRenderCommandState::StorePostGUICommand(TCommandPtr&& command) {
  store(mPostGUICommands, rstl::move(command));
}

void CGameRenderCommandState::StorePostOpaqueCommand(TCommandPtr&& command) {
  store(mPostOpaqueCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreSilhouetteCommand(TCommandPtr&& command) {
  store(mSilhouetteCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreUnsortedDecalCommand(TCommandPtr&& command) {
  store(mUnsortedDecalCommands, rstl::move(command));
}

void CGameRenderCommandState::StoreDepthSortedDecalCommand(TCommandPtr&& command) {
  store(mDepthSortedDecalCommands, rstl::move(command));
}

void CGameRenderCommandState::AddShadowCommand(const CShadowDecalSceneNodeProxy& shadow) {
  store(mShadowNodeHandles, shadow.GetNode());
}

CGameRenderCommandState::SState::SState()
: mNumRecordedDepthSorted(0)
, mUnknownDepth(FLT_MAX)
, mActiveVisor(-1)
, mPauseScreen(-1)
, mGameRender(kGR_None)
, mDefaultCameraVerticalFOV(55.0f) {}

void CGameRenderCommandState::SetUnknownDepthSortedDepth(float depth) { mState.mUnknownDepth = depth; }

void CGameRenderCommandState::AddSortedDepthRecord(float depth, NSceneRenderSort::ESortType type, ushort count) {
  rstl::reserve_by_doubling(mSortedDepthInfo, ulong(long(mSortedDepthInfo.size()) + 1), 1);
  rstl::reserve_by_doubling(mSortedPlaneBinInfo, ulong(long(mSortedPlaneBinInfo.size()) + 1), 1);
  rstl::reserve_by_doubling(mSortedDepthCounts, ulong(long(mSortedDepthCounts.size()) + 1), 1);
  mSortedDepthInfo.push_back(depth);
  mSortedPlaneBinInfo.push_back(type);
  mSortedDepthCounts.push_back(count);
}

void CGameRenderCommandState::AddUnknownDepthSortedCommands() {
  const int count = mDepthSortedCommands.size() - mState.mNumRecordedDepthSorted;
  if (count > 0) {
    AddSortedDepthRecord(mState.mUnknownDepth, NSceneRenderSort::ESortType(0), count);
    RecordKnownDepthSortedCommands();
  }
}

void CGameRenderCommandState::RecordKnownDepthSortedCommands() {
  mState.mNumRecordedDepthSorted = mDepthSortedCommands.size();
}

void CGameRenderCommandState::SetRenderMasks(TMeshFlags inclusion, TMeshFlags exclusion) {
  mState.mInclusionMask = inclusion;
  mState.mExclusionMask = exclusion;
}

void CGameRenderCommandState::SetPortalData(
    const CPortalFrustumManager::TGroupIdToFrustumIndex& groupIdToFrustumIndex,
    CPortalFrustumManager::TFrustums&& frustums) {
  mState.mGroupIdToFrustumIndex = groupIdToFrustumIndex;
  mState.mFrustums = rstl::move(frustums);
}

void CGameRenderCommandState::SetGameRenderState(EGameRenderMPT render, int visor, int pauseScreen,
                                                 float verticalFov) {
  mState.mGameRender = render;
  mState.mActiveVisor = (render == kGR_Two ? 8 : render == kGR_One ? 4 : 0) + visor;
  mState.mPauseScreen = (render == kGR_Two ? 13 : render == kGR_One ? 6 : 0) + pauseScreen;
  mState.mDefaultCameraVerticalFOV = verticalFov;
}

void CGameRenderCommandState::SetThermalRenderState(const SGameCommandThermalState& state) {
  mState.mThermalState = state;
}

void CGameRenderCommandState::SetXRayRenderState(const SGameCommandXRayState& state) { mState.mXRayState = state; }

void CGameRenderCommandState::SetOverrideFlags(TModelFlags flags) { mState.mOverrideFlags = flags; }

void CGameRenderCommandState::FinalizeForRenderer() { AddUnknownDepthSortedCommands(); }

rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > CGameRenderCommandState::GetPreRenderHandles() const {
  return as_array(mPreRenderHandles);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetDepthPrePassCommands() const {
  return as_array(mDepthPrePassCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetUnsortedCommands() const {
  return as_array(mUnsortedCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetDepthSortedCommands() const {
  return as_array(mDepthSortedCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetPrioritySortedCommands() const {
  return as_array(mPrioritySortedCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetUnsortedThermalCommands() const {
  return as_array(mUnsortedThermalCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetDepthSortedThermalCommands() const {
  return as_array(mDepthSortedThermalCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetSamusFaceReflectionCommands() const {
  return as_array(mSamusFaceReflectionCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetPauseScreenModelCommands() const {
  return as_array(mPauseScreenModelCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetPostGUICommands() const {
  return as_array(mPostGUICommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetPostOpaqueCommands() const {
  return as_array(mPostOpaqueCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetSilhouetteCommands() const {
  return as_array(mSilhouetteCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetUnsortedDecalCommands() const {
  return as_array(mUnsortedDecalCommands);
}

rstl::memory_array< const CGameRenderCommandState::TCommandPtr >
CGameRenderCommandState::GetDepthSortedDecalCommands() const {
  return as_array(mDepthSortedDecalCommands);
}

rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > CGameRenderCommandState::GetShadowNodeHandles() const {
  return as_array(mShadowNodeHandles);
}

rstl::memory_array< const float > CGameRenderCommandState::GetSortedDepthInfo() const {
  return as_array(mSortedDepthInfo);
}

rstl::memory_array< const NSceneRenderSort::ESortType > CGameRenderCommandState::GetSortedPlaneBinInfo() const {
  return as_array(mSortedPlaneBinInfo);
}

rstl::memory_array< const ushort > CGameRenderCommandState::GetSortedDepthCounts() const {
  return as_array(mSortedDepthCounts);
}

const TMeshFlags& CGameRenderCommandState::GetExclusionMask() const { return mState.mExclusionMask; }

const TMeshFlags& CGameRenderCommandState::GetInclusionMask() const { return mState.mInclusionMask; }

int CGameRenderCommandState::GetActiveVisor() const { return mState.mActiveVisor; }

int CGameRenderCommandState::GetPauseScreen() const { return mState.mPauseScreen; }

EGameRenderMPT CGameRenderCommandState::GetGameRender() const { return mState.mGameRender; }

CGameRenderCommandState::TModelFlags CGameRenderCommandState::GetOverrideFlags() const {
  return mState.mOverrideFlags;
}

rstl::memory_array< const uchar > CGameRenderCommandState::GetGroupIdToFrustumIndexArray() const {
  return as_array(mState.mGroupIdToFrustumIndex);
}

rstl::memory_array< const CFrustumPlanes > CGameRenderCommandState::GetFrustumArray() const {
  return as_array(mState.mFrustums);
}

const CFrustumPlanes& CGameRenderCommandState::GetFrustum(uchar groupId) const {
  return mState.mFrustums[mState.mGroupIdToFrustumIndex[groupId]];
}

bool CGameRenderCommandState::CanUsePortalFrustums() const { return !mState.mFrustums.empty(); }

const SGameCommandThermalState& CGameRenderCommandState::GetThermalState() const { return mState.mThermalState; }

const SGameCommandXRayState& CGameRenderCommandState::GetXRayState() const { return mState.mXRayState; }

float CGameRenderCommandState::GetDefaultCameraVerticalFOV() const { return mState.mDefaultCameraVerticalFOV; }

const ulong CGameRenderCommandStateCache::skCommandAllocatorPageSize = 0x8000;

CGameRenderCommandStateCache::CGameRenderCommandStateCache()
: mPages(rstl::make_ncrc_ptr< CGameRenderCommandState::TCachedPages >(skCommandAllocatorPageSize)) {}

CGameRenderCommandStateCache::~CGameRenderCommandStateCache() {}

void CGameRenderCommandStateCache::FindAndResetFreeCommandState(rstl::ncrc_ptr< CGameRenderCommandState >& out) {
  for (const rstl::ncrc_ptr< CGameRenderCommandState >& state : mStates) {
    if (state.unique()) {
      out = state;
      out->Reset();
      return;
    }
  }
  rstl::reserve_by_doubling(mStates, ulong(long(mStates.size()) + 1), 1);
  mStates.push_back(rstl::make_ncrc_ptr< CGameRenderCommandState >(skCommandAllocatorPageSize, mPages));
  out = mStates.back();
}
