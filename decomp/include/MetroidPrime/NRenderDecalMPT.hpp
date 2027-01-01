#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Graphics/CDecalStreamOutManager.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDecalContextSceneNodeMPT;
class CGraphicsDeviceContext;
class CScene;
class CSceneRenderContext;
class CRenderSceneNode;
namespace NGraphicsPerf {
class CGraphicsProfile;
}

// The decals that the graphics processor cuts out of the scene's triangles.
namespace NRenderDecalMPT {

struct SDecalRenderParams {
  explicit SDecalRenderParams(uint lists);

  uint mLists; // the name is a guess
};
CHECK_SIZEOF(SDecalRenderParams, 0x4);

// What the graphics processor is asked for, for one decal. The names of the fields are guesses.
struct SDecalPendingEntry {
  NRenderDecal::CDecalTraceCommand mTrace;
  NRenderDecal::CDecalStreamOutCommand mStreamOut;
};
CHECK_SIZEOF(SDecalPendingEntry, 0x268);

// The names of the fields are guesses.
class CDecalRenderGen {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;
  typedef rstl::single_ptr< SDecalPendingEntry > TPendingPtr;

  CDecalRenderGen();
  ~CDecalRenderGen();
  // Decals may lie on what is in that list of the scene.
  void AddToDecalReceiverQueryList(ushort list);
  void UpdatePendingData(CScene& scene, CGraphicsDeviceContext& context);
  void GenerateDecalGeometry(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void RenderDecalGeometry(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           const SDecalRenderParams& params);

private:
  typedef rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > TProfile;

  void ReserveCmdStorage(ulong count);
  void InitPendingDecalRenderCommands(CScene& scene);
  void ApplyDecalRenderCommands(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                rstl::memory_array< TPendingPtr >& entries, const rstl::vector< CRenderSceneNode* >& receivers);
  void UpdateTimers(CGraphicsDeviceContext& context);
  bool StartTiming(CGraphicsDeviceContext& context); // false when nothing is free
  void StopTiming(CGraphicsDeviceContext& context);
  CDecalContextSceneNodeMPT* DecalContextSceneNode(CScene& scene); // null when there is none

  rstl::reserved_vector< TProfile, 3 > mFreeProfiles;
  rstl::reserved_vector< TProfile, 3 > mWaitingProfiles;
  rstl::reserved_circular_buffer< float, 3 > mTimes; // in milliseconds, the newest first
  TProfile mProfile;                                 // while drawing
  NRenderDecal::CDecalStreamOutManager mStreamOut;
  rstl::growable_reserved_vector< TPendingPtr, 3, TAllocator > mEntries;
  rstl::memory_array< TPendingPtr > mActive; // the first ones of them
  rstl::vector< uint, TAllocator > mActiveDecals;
  rstl::growable_reserved_vector< ushort, 4, TAllocator > mReceiverLists;
};
CHECK_SIZEOF(CDecalRenderGen, 0x250);

// So that the first shot doesn't have to allocate it.
void pre_cache_weapon_decal_memory();

} // namespace NRenderDecalMPT
