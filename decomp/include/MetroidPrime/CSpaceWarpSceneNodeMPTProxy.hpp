#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameRenderCommandState;
class CSceneProxy;
class CVector3f;

class CSpaceWarpSceneNodeMPTCreateData {
public:
  CSpaceWarpSceneNodeMPTCreateData(const CRenderSceneNodeCreateData& data);

  CRenderSceneNodeCreateData mBase;
};
CHECK_SIZEOF(CSpaceWarpSceneNodeMPTCreateData, 0x8);

class CSpaceWarpSceneNodeMPTData final : public CRenderSceneNodeData {
public:
  CSpaceWarpSceneNodeMPTData();
};
CHECK_SIZEOF(CSpaceWarpSceneNodeMPTData, 0x40);

// Bends the picture around a place, for explosions and the like.
class CSpaceWarpSceneNodeMPTProxy : public CRenderSceneNodeProxy {
public:
  ~CSpaceWarpSceneNodeMPTProxy() override;

  static CSpaceWarpSceneNodeMPTProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const char* name, bool visible);
  CSpaceWarpSceneNodeMPTProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const rstl::ncrc_ptr< CSpaceWarpSceneNodeMPTData >& data, bool visible);

  void DrawSpaceWarp(CGameRenderCommandState& state, const CVector3f& pos, float strength);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
};
CHECK_SIZEOF(CSpaceWarpSceneNodeMPTProxy, 0x98);
