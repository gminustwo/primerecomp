#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CModConSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModConSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

struct SModConVisualEditBatch;

// Many models that never move, for the game's side.
class CModConSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  typedef CModConSceneNodeProxy* (*FBuilder)(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const CModConSceneNodeCreateData& createData, const CTransform4f& xf,
                                             bool active);

  static FBuilder sModConSceneNodeProxyBuilder; // Build, or a game's own

  static CModConSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                      const CModConSceneNodeCreateData& createData, const CTransform4f& xf, bool active);
  CModConSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                        const rstl::ncrc_ptr< CModConSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CModConSceneNodeProxy() override;
  void EditVisuals(const SModConVisualEditBatch& batch);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
};
CHECK_SIZEOF(CModConSceneNodeProxy, 0x98);
