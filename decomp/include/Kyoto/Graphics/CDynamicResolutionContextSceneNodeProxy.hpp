#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CDynamicResolutionContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CDynamicResolutionContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CDynamicResolutionContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                        ushort priority,
                                                        const CDynamicResolutionContextSceneNodeCreateData& createData);
  CDynamicResolutionContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                          const rstl::ncrc_ptr< CDynamicResolutionContextSceneNodeData >& data,
                                          bool active, ushort priority);
  ~CDynamicResolutionContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline NDynamicResolution::SDesc& Desc() { return mDesc; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  NDynamicResolution::SDesc mDesc;
};
CHECK_SIZEOF(CDynamicResolutionContextSceneNodeProxy, 0x88);
