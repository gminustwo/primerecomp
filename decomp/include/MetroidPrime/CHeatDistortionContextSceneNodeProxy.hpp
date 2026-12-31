#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "MetroidPrime/CHeatDistortionContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CHeatDistortionContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CHeatDistortionContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                     ushort priority,
                                                     const CHeatDistortionContextSceneNodeCreateData& createData);
  CHeatDistortionContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                       const rstl::ncrc_ptr< CHeatDistortionContextSceneNodeData >& data, bool active,
                                       ushort priority);
  ~CHeatDistortionContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline SHeatDistortionData& HeatDistortionData() { return mDistortion; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SHeatDistortionData mDistortion;
};
CHECK_SIZEOF(CHeatDistortionContextSceneNodeProxy, 0x90);
