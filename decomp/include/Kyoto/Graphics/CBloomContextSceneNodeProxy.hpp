#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CBloomContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CBloomContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CBloomContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name, bool active,
                                            ushort priority);
  CBloomContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const rstl::ncrc_ptr< CBloomContextSceneNodeData >& data, bool active, ushort priority);
  ~CBloomContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline SBloomData& BloomData() { return mBloom; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SBloomData mBloom;
};
CHECK_SIZEOF(CBloomContextSceneNodeProxy, 0xc0);
