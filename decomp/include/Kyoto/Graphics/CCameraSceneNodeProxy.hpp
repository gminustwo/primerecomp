#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CCameraSceneNodeData.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A camera in a scene, on the game's side.
class CCameraSceneNodeProxy : public CSceneNodeProxy {
public:
  static CCameraSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                      const CTransform4f& xf, const SProjectionState& state,
                                      CCameraSceneNodeData::TFlags flags, bool active);
  CCameraSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                        const rstl::ncrc_ptr< CCameraSceneNodeData >& data, const CTransform4f& xf,
                        const SProjectionState& state, CCameraSceneNodeData::TFlags flags,
                        bool active);
  ~CCameraSceneNodeProxy() override;
  void PushTransferData() override;

  // The names are guesses.
  inline const CTransform4f& GetCameraToWorld() const { return mCameraToWorld; }
  inline const SProjectionState& GetProjectionState() const { return mProjectionState; }
  inline void SetCameraToWorld(const CTransform4f& xf) { mCameraToWorld = xf; }
  inline void SetProjectionState(const SProjectionState& state) { mProjectionState = state; }
  inline void SetFlags(CCameraSceneNodeData::TFlags flags) { mFlags = flags; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  rstl::ncrc_ptr< CCameraSceneNodeData > mData;
  CTransform4f mCameraToWorld;
  SProjectionState mProjectionState;
  CCameraSceneNodeData::TFlags mFlags;
};
CHECK_SIZEOF(CCameraSceneNodeProxy, 0xb8);
