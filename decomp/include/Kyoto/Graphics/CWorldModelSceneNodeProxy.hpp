#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A room's own model in a scene.
class CWorldModelSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  typedef CWorldModelSceneNodeProxy* (*FBuilder)(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const CModelSceneNodeCreateData& createData, const CTransform4f& xf,
                                                 bool active);

  static FBuilder sWorldModelSceneNodeProxyBuilder; // Build, or a game's own

  static CWorldModelSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                          const CModelSceneNodeCreateData& createData, const CTransform4f& xf,
                                          bool active);
  CWorldModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                            const rstl::ncrc_ptr< CModelSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CWorldModelSceneNodeProxy() override;
  void PushTransferData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CModelRenderState mState;
};
CHECK_SIZEOF(CWorldModelSceneNodeProxy, 0xe0);
