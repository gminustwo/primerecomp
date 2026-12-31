#pragma once

#include "Kyoto/Alloc/TCachedPageAllocator.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ISceneNodeHandle;

// What the screens have asked to be drawn in one frame, for the thread that draws. The commands live in pages that
// the states share.
class CGuiRenderCommandState {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(16), IAllocator::EHint(0), 8 > TPageAllocator;
  typedef TCachedPageAllocator< TPageAllocator > TCachedPages;
  typedef rstl::single_ptr< CGuiRenderCommand, rstl::no_delete_single_threaded_sp_traits > TCommandPtr;
  typedef rstl::vector< TCommandPtr, TPageAllocator > TCommands;
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, TPageAllocator > THandles;

  struct SState {
    SState();

    CTransform4f mViewToWorldHUD;
    CTransform4f mViewToWorldPauseScreenModel;
    SProjectionState mProjectionStateHUD;
    SProjectionState mProjectionStatePauseScreenModel;
    float mStaticStrength; // both names are guesses
    float mStaticRandom;
    int xb0_;
    uchar mGroupId;
  };

  CGuiRenderCommandState(ulong pageSize, const rstl::ncrc_ptr< TCachedPages >& pages);
  ~CGuiRenderCommandState();

  void Reset();

  void AddPreRenderHandle(const rstl::rc_ptr< ISceneNodeHandle >& node);
  rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > GetPreRenderHandles() const;
  rstl::memory_array< const TCommandPtr > GetPreVisorGUICommands() const;
  rstl::memory_array< const TCommandPtr > GetVisorHUDCommands() const;
  rstl::memory_array< const TCommandPtr > GetVisorEffectCommands() const;
  rstl::memory_array< const TCommandPtr > GetSamusHelmetCommands() const;

  template < typename T, typename... Args >
  void AddPreVisorGUICommand(Args&&... args) {
    StorePreVisorGUICommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddVisorHUDCommand(Args&&... args) {
    StoreVisorHUDCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddVisorEffectCommand(Args&&... args) {
    StoreVisorEffectCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddSamusHelmetCommand(Args&&... args) {
    StoreSamusHelmetCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }

  void SetGroupId(uchar id);
  uchar GetGroupId() const;
  void SetHUDTransformData(const SProjectionState& projection, const CTransform4f& viewToWorld);
  void SetPauseScreenModelTransformData(const SProjectionState& projection, const CTransform4f& viewToWorld);
  const SProjectionState& GetProjectionStateHUD() const;
  const CTransform4f& GetViewToWorldHUD() const;
  const SProjectionState& GetProjectionStatePauseScreenModel() const;
  const CTransform4f& GetViewToWorldPauseScreenModel() const;

  // Random lines over the screens. The names are guesses.
  inline void SetStaticStrength(float strength) { mState.mStaticStrength = strength; }
  inline void SetStaticRandom(float random) { mState.mStaticRandom = random; }
  inline float GetStaticStrength() const { return mState.mStaticStrength; }
  inline float GetStaticRandom() const { return mState.mStaticRandom; }
  inline void SetFrameCount(uint count) { mFrameCount = count; } // the name is a guess
  inline uint GetFrameCount() const { return mFrameCount; }

private:
  template < typename T, typename... Args >
  TCommandPtr AllocCommand(Args&&... args) {
    T* command;
    mAllocator.allocate(command, 1);
    ::new (static_cast< void* >(command)) T(rstl::forward< Args >(args)...);
    return TCommandPtr(command);
  }

  void StorePreVisorGUICommand(TCommandPtr&& command);
  void StoreVisorHUDCommand(TCommandPtr&& command);
  void StoreVisorEffectCommand(TCommandPtr&& command);
  void StoreSamusHelmetCommand(TCommandPtr&& command);

  rstl::stack_paged_allocator< TCachedPageAllocatorReference< TPageAllocator >, 8 > mAllocator;
  THandles mPreRenderHandles;
  TCommands mPreVisorGUICommands;
  TCommands mVisorHUDCommands;
  TCommands mVisorEffectCommands;
  TCommands mSamusHelmetCommands;
  SState mState;
  ulong mPageSize;
  rstl::ncrc_ptr< TCachedPages > mPages;
  uint mFrameCount;
};
CHECK_SIZEOF(CGuiRenderCommandState::SState, 0xb8);
CHECK_SIZEOF(CGuiRenderCommandState, 0x148);

// Keeps the states of the last frames, whose memory is used again.
class CGuiRenderCommandStateCache {
public:
  CGuiRenderCommandStateCache();
  ~CGuiRenderCommandStateCache();
  void FindAndResetFreeCommandState(rstl::ncrc_ptr< CGuiRenderCommandState >& out);

private:
  static const ulong skCommandAllocatorPageSize;

  rstl::ncrc_ptr< CGuiRenderCommandState::TCachedPages > mPages;
  rstl::vector< rstl::ncrc_ptr< CGuiRenderCommandState >, CGuiRenderCommandState::TPageAllocator > mStates;
};
CHECK_SIZEOF(CGuiRenderCommandStateCache, 0x20);
