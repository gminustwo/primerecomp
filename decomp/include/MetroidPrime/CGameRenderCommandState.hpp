#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Alloc/TCachedPageAllocator.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Graphics/CMeshDrawFilter.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "MetroidPrime/CPortalFrustumManagerMP1.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CShadowDecalSceneNodeProxy;
class ISceneNodeHandle;

namespace NSceneRenderSort {
enum ESortType : char;
} // namespace NSceneRenderSort

enum EGameRenderMPT { kGR_None = -1, kGR_MP1, kGR_One, kGR_Two }; // the names are guesses

// How the Thermal Visor shows a frame. The names of the fields are guesses.
struct SGameCommandThermalState {
  SGameCommandThermalState();

  CColor4f mColor;
  float mScale; // see CStateManagerGameLogicMP1::UpdateThermal
  float mTime;
};
CHECK_SIZEOF(SGameCommandThermalState, 0x18);

// The same for the X-Ray Visor.
struct SGameCommandXRayState {
  SGameCommandXRayState();

  float mAmount;
  float x4_; // like the next one, from the tweaks
  float x8_;
  float mTime;
};
CHECK_SIZEOF(SGameCommandXRayState, 0x10);

// What the game has asked to be drawn in one frame, for the thread that draws. The commands live in pages that the
// states share, and each list is drawn at its own time.
class CGameRenderCommandState {
public:
  typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > TAllocator;
  typedef TCachedPageAllocator< TAllocator > TCachedPages;
  typedef rstl::single_ptr< CGameRenderCommand, rstl::no_delete_single_threaded_sp_traits > TCommandPtr;
  typedef rstl::vector< TCommandPtr, TAllocator > TCommands;
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, TAllocator > THandles;
  typedef CModelFlagsMPT::TFlags TModelFlags;

  // The names of the fields are guesses.
  struct SState {
    SState();

    ushort mNumRecordedDepthSorted; // of the commands sorted by depth
    float mUnknownDepth;
    TMeshFlags mInclusionMask;
    TMeshFlags mExclusionMask;
    int mActiveVisor;
    int mPauseScreen;
    EGameRenderMPT mGameRender;
    TModelFlags mOverrideFlags;
    CPortalFrustumManager::TGroupIdToFrustumIndex mGroupIdToFrustumIndex;
    CPortalFrustumManager::TFrustums mFrustums;
    SGameCommandThermalState mThermalState;
    SGameCommandXRayState mXRayState;
    float mDefaultCameraVerticalFOV;
  };

  CGameRenderCommandState(ulong pageSize, const rstl::ncrc_ptr< TCachedPages >& pages);
  ~CGameRenderCommandState();

  void Reset();

  template < typename T, typename... Args >
  void AddDepthPrePassCommand(Args&&... args) {
    StoreDepthPrePassCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddUnsortedCommand(Args&&... args) {
    StoreUnsortedCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddDepthSortedCommand(Args&&... args) {
    StoreDepthSortedCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddPrioritySortedCommand(Args&&... args) {
    StorePrioritySortedCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddUnsortedThermalCommand(Args&&... args) {
    StoreUnsortedThermalCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddDepthSortedThermalCommand(Args&&... args) {
    StoreDepthSortedThermalCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddSamusFaceReflectionCommand(Args&&... args) {
    StoreSamusFaceReflectionCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddPauseScreenModelCommand(Args&&... args) {
    StorePauseScreenModelCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddPostGUICommand(Args&&... args) {
    StorePostGUICommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddPostOpaqueCommand(Args&&... args) {
    StorePostOpaqueCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddSilhouetteCommand(Args&&... args) {
    StoreSilhouetteCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddUnsortedDecalCommand(Args&&... args) {
    StoreUnsortedDecalCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  template < typename T, typename... Args >
  void AddDepthSortedDecalCommand(Args&&... args) {
    StoreDepthSortedDecalCommand(AllocCommand< T >(rstl::forward< Args >(args)...));
  }
  void AddPreRenderHandle(const rstl::rc_ptr< ISceneNodeHandle >& node);
  void AddShadowCommand(const CShadowDecalSceneNodeProxy& shadow);

  // The depth of the commands sorted by depth: a record is for the next few of them. Those that were added without
  // one get the unknown depth.
  void SetUnknownDepthSortedDepth(float depth);
  void AddSortedDepthRecord(float depth, NSceneRenderSort::ESortType type, ushort count);
  void AddUnknownDepthSortedCommands();
  void RecordKnownDepthSortedCommands();

  void SetRenderMasks(TMeshFlags inclusion, TMeshFlags exclusion);
  void SetPortalData(const CPortalFrustumManager::TGroupIdToFrustumIndex& groupIdToFrustumIndex,
                     CPortalFrustumManager::TFrustums&& frustums);
  // The visor and the pause screen are the game's own: they are counted on from those of the games before.
  void SetGameRenderState(EGameRenderMPT render, int visor, int pauseScreen, float verticalFov);
  void SetThermalRenderState(const SGameCommandThermalState& state);
  void SetXRayRenderState(const SGameCommandXRayState& state);
  void SetOverrideFlags(TModelFlags flags);
  void FinalizeForRenderer();

  rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > GetPreRenderHandles() const;
  rstl::memory_array< const TCommandPtr > GetDepthPrePassCommands() const;
  rstl::memory_array< const TCommandPtr > GetUnsortedCommands() const;
  rstl::memory_array< const TCommandPtr > GetDepthSortedCommands() const;
  rstl::memory_array< const TCommandPtr > GetPrioritySortedCommands() const;
  rstl::memory_array< const TCommandPtr > GetUnsortedThermalCommands() const;
  rstl::memory_array< const TCommandPtr > GetDepthSortedThermalCommands() const;
  rstl::memory_array< const TCommandPtr > GetSamusFaceReflectionCommands() const;
  rstl::memory_array< const TCommandPtr > GetPauseScreenModelCommands() const;
  rstl::memory_array< const TCommandPtr > GetPostGUICommands() const;
  rstl::memory_array< const TCommandPtr > GetPostOpaqueCommands() const;
  rstl::memory_array< const TCommandPtr > GetSilhouetteCommands() const;
  rstl::memory_array< const TCommandPtr > GetUnsortedDecalCommands() const;
  rstl::memory_array< const TCommandPtr > GetDepthSortedDecalCommands() const;
  rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > GetShadowNodeHandles() const;
  rstl::memory_array< const float > GetSortedDepthInfo() const;
  rstl::memory_array< const NSceneRenderSort::ESortType > GetSortedPlaneBinInfo() const;
  rstl::memory_array< const ushort > GetSortedDepthCounts() const;
  const TMeshFlags& GetExclusionMask() const;
  const TMeshFlags& GetInclusionMask() const;
  int GetActiveVisor() const;
  int GetPauseScreen() const;
  EGameRenderMPT GetGameRender() const;
  TModelFlags GetOverrideFlags() const;
  rstl::memory_array< const uchar > GetGroupIdToFrustumIndexArray() const;
  rstl::memory_array< const CFrustumPlanes > GetFrustumArray() const;
  const CFrustumPlanes& GetFrustum(uchar groupId) const;
  bool CanUsePortalFrustums() const;
  const SGameCommandThermalState& GetThermalState() const;
  const SGameCommandXRayState& GetXRayState() const;
  float GetDefaultCameraVerticalFOV() const;

  // The names are guesses.
  inline void SetFrameCount(uint count) { mFrameCount = count; }
  inline uint GetFrameCount() const { return mFrameCount; }
  inline TCommands& UnsortedCommands() { return mUnsortedCommands; } // the name is a guess

private:
  template < typename T, typename... Args >
  TCommandPtr AllocCommand(Args&&... args) {
    T* command;
    mAllocator.allocate(command, 1);
    ::new (static_cast< void* >(command)) T(rstl::forward< Args >(args)...);
    return TCommandPtr(command);
  }

  void StoreDepthPrePassCommand(TCommandPtr&& command);
  void StoreUnsortedCommand(TCommandPtr&& command);
  void StoreDepthSortedCommand(TCommandPtr&& command);
  void StorePrioritySortedCommand(TCommandPtr&& command);
  void StoreUnsortedThermalCommand(TCommandPtr&& command);
  void StoreDepthSortedThermalCommand(TCommandPtr&& command);
  void StoreSamusFaceReflectionCommand(TCommandPtr&& command);
  void StorePauseScreenModelCommand(TCommandPtr&& command);
  void StorePostGUICommand(TCommandPtr&& command);
  void StorePostOpaqueCommand(TCommandPtr&& command);
  void StoreSilhouetteCommand(TCommandPtr&& command);
  void StoreUnsortedDecalCommand(TCommandPtr&& command);
  void StoreDepthSortedDecalCommand(TCommandPtr&& command);

  rstl::stack_paged_allocator< TCachedPageAllocatorReference< TAllocator >, 8 > mAllocator;
  THandles mPreRenderHandles;
  TCommands mDepthPrePassCommands;
  TCommands mUnsortedCommands;
  TCommands mDepthSortedCommands;
  TCommands mPrioritySortedCommands;
  TCommands mUnsortedThermalCommands;
  TCommands mDepthSortedThermalCommands;
  TCommands mSamusFaceReflectionCommands;
  TCommands mPauseScreenModelCommands;
  TCommands mPostGUICommands;
  TCommands mPostOpaqueCommands;
  TCommands mSilhouetteCommands;
  TCommands mUnsortedDecalCommands;
  TCommands mDepthSortedDecalCommands;
  THandles mShadowNodeHandles;
  rstl::vector< float, TAllocator > mSortedDepthInfo;
  rstl::vector< NSceneRenderSort::ESortType, TAllocator > mSortedPlaneBinInfo;
  rstl::vector< ushort, TAllocator > mSortedDepthCounts;
  SState mState;
  ulong mPageSize;
  rstl::ncrc_ptr< TCachedPages > mPages;
  uint mFrameCount;
};
CHECK_SIZEOF(CGameRenderCommandState::SState, 0x70);
CHECK_SIZEOF(CGameRenderCommandState, 0x1d0);

// Keeps the states of the last frames, whose memory is used again.
class CGameRenderCommandStateCache {
public:
  CGameRenderCommandStateCache();
  ~CGameRenderCommandStateCache();
  void FindAndResetFreeCommandState(rstl::ncrc_ptr< CGameRenderCommandState >& out);

private:
  static const ulong skCommandAllocatorPageSize;

  rstl::ncrc_ptr< CGameRenderCommandState::TCachedPages > mPages;
  rstl::vector< rstl::ncrc_ptr< CGameRenderCommandState >, CGameRenderCommandState::TAllocator > mStates;
};
CHECK_SIZEOF(CGameRenderCommandStateCache, 0x20);
