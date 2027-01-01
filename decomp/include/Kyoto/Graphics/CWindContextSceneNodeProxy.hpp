#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CWindContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CWindContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CWindContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name, bool active,
                                           ushort priority);

  CWindContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CWindContextSceneNodeData >& data, bool active, ushort priority);
  ~CWindContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline SWindExternalData& Wind() { return mWind; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SWindExternalData mWind;
};
CHECK_SIZEOF(CWindContextSceneNodeProxy, 0xc8);
