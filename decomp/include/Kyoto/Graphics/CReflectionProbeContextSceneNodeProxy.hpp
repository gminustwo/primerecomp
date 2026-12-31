#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CReflectionProbeContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CReflectionProbeContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CReflectionProbeContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                      ushort priority,
                                                      const CReflectionProbeContextSceneNodeCreateData& createData);

  CReflectionProbeContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                        const rstl::ncrc_ptr< CReflectionProbeContextSceneNodeData >& data, bool active,
                                        ushort priority);
  ~CReflectionProbeContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetCapturePosition(const CVector3f& position);
  void SetDebugMask(TReflectionProbeDebugMask mask);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SReflectionProbeTransferData mTransfer; // the name is a guess
};
CHECK_SIZEOF(CReflectionProbeContextSceneNodeProxy, 0x78);
