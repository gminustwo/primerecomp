#include "MetroidPrime/CGuiRenderCommandState.hpp"

#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGuiRenderCommand::CGuiRenderCommand(int id, const rstl::rc_ptr< ISceneNodeHandle >& node) : mId(id), mNode(node) {}

CGuiRenderCommand::~CGuiRenderCommand() {}

CGuiRenderCommandState::CGuiRenderCommandState(ulong pageSize, const rstl::ncrc_ptr< TCachedPages >& pages)
: mAllocator(pageSize, *pages), mPageSize(pageSize), mPages(pages), mFrameCount(uint(-1)) {}

CGuiRenderCommandState::~CGuiRenderCommandState() {}

void CGuiRenderCommandState::Reset() {
  mAllocator.reset(mPageSize);
  mPreRenderHandles.clear();
  mPreVisorGUICommands.clear();
  mVisorHUDCommands.clear();
  mVisorEffectCommands.clear();
  mSamusHelmetCommands.clear();
  mState = SState();
}

void CGuiRenderCommandState::AddPreRenderHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) {
  rstl::reserve_by_doubling(mPreRenderHandles, ulong(long(mPreRenderHandles.size()) + 1), 1);
  mPreRenderHandles.push_back(node);
}

rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > CGuiRenderCommandState::GetPreRenderHandles() const {
  return rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > >(mPreRenderHandles.data(),
                                                                      mPreRenderHandles.size());
}

rstl::memory_array< const CGuiRenderCommandState::TCommandPtr >
CGuiRenderCommandState::GetPreVisorGUICommands() const {
  return rstl::memory_array< const TCommandPtr >(mPreVisorGUICommands.data(), mPreVisorGUICommands.size());
}

rstl::memory_array< const CGuiRenderCommandState::TCommandPtr >
CGuiRenderCommandState::GetVisorHUDCommands() const {
  return rstl::memory_array< const TCommandPtr >(mVisorHUDCommands.data(), mVisorHUDCommands.size());
}

rstl::memory_array< const CGuiRenderCommandState::TCommandPtr >
CGuiRenderCommandState::GetVisorEffectCommands() const {
  return rstl::memory_array< const TCommandPtr >(mVisorEffectCommands.data(), mVisorEffectCommands.size());
}

rstl::memory_array< const CGuiRenderCommandState::TCommandPtr >
CGuiRenderCommandState::GetSamusHelmetCommands() const {
  return rstl::memory_array< const TCommandPtr >(mSamusHelmetCommands.data(), mSamusHelmetCommands.size());
}

static inline void store_command(CGuiRenderCommandState::TCommands& commands,
                                 CGuiRenderCommandState::TCommandPtr&& command) {
  rstl::reserve_by_doubling(commands, ulong(long(commands.size()) + 1), 1);
  commands.push_back(rstl::move(command));
}

void CGuiRenderCommandState::StorePreVisorGUICommand(TCommandPtr&& command) {
  store_command(mPreVisorGUICommands, rstl::move(command));
}

void CGuiRenderCommandState::StoreVisorHUDCommand(TCommandPtr&& command) {
  store_command(mVisorHUDCommands, rstl::move(command));
}

void CGuiRenderCommandState::StoreVisorEffectCommand(TCommandPtr&& command) {
  store_command(mVisorEffectCommands, rstl::move(command));
}

void CGuiRenderCommandState::StoreSamusHelmetCommand(TCommandPtr&& command) {
  store_command(mSamusHelmetCommands, rstl::move(command));
}

CGuiRenderCommandState::SState::SState()
: mViewToWorldHUD(CTransform4f::skIdentity)
, mViewToWorldPauseScreenModel(CTransform4f::skIdentity)
, mStaticStrength(0.f)
, mStaticRandom(0.f)
, xb0_(0)
, mGroupId(0) {}

const ulong CGuiRenderCommandStateCache::skCommandAllocatorPageSize = 0x8000;

CGuiRenderCommandStateCache::CGuiRenderCommandStateCache()
: mPages(rstl::make_ncrc_ptr< CGuiRenderCommandState::TCachedPages >(skCommandAllocatorPageSize)) {}

CGuiRenderCommandStateCache::~CGuiRenderCommandStateCache() {}

void CGuiRenderCommandStateCache::FindAndResetFreeCommandState(rstl::ncrc_ptr< CGuiRenderCommandState >& out) {
  for (const rstl::ncrc_ptr< CGuiRenderCommandState >& state : mStates) {
    if (state.unique()) {
      out = state;
      out->Reset();
      return;
    }
  }
  rstl::reserve_by_doubling(mStates, ulong(long(mStates.size()) + 1), 1);
  mStates.push_back(rstl::make_ncrc_ptr< CGuiRenderCommandState >(skCommandAllocatorPageSize, mPages));
  out = mStates.back();
}

void CGuiRenderCommandState::SetGroupId(uchar id) { mState.mGroupId = id; }

uchar CGuiRenderCommandState::GetGroupId() const { return mState.mGroupId; }

void CGuiRenderCommandState::SetHUDTransformData(const SProjectionState& projection,
                                                 const CTransform4f& viewToWorld) {
  mState.mProjectionStateHUD = projection;
  mState.mViewToWorldHUD = viewToWorld;
}

void CGuiRenderCommandState::SetPauseScreenModelTransformData(const SProjectionState& projection,
                                                              const CTransform4f& viewToWorld) {
  mState.mProjectionStatePauseScreenModel = projection;
  mState.mViewToWorldPauseScreenModel = viewToWorld;
}

const SProjectionState& CGuiRenderCommandState::GetProjectionStateHUD() const { return mState.mProjectionStateHUD; }

const CTransform4f& CGuiRenderCommandState::GetViewToWorldHUD() const { return mState.mViewToWorldHUD; }

const SProjectionState& CGuiRenderCommandState::GetProjectionStatePauseScreenModel() const {
  return mState.mProjectionStatePauseScreenModel;
}

const CTransform4f& CGuiRenderCommandState::GetViewToWorldPauseScreenModel() const {
  return mState.mViewToWorldPauseScreenModel;
}
