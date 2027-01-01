#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSSAOContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Turns screen space ambient occlusion on for a scene.
class CSSAOContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CSSAOContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name, bool active,
                                           ushort priority);

  CSSAOContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CSSAOContextSceneNodeData >& data, bool active, ushort priority);
  ~CSSAOContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetSSAOData(const SSSAOData& data);

  // The game inlines this; the name is a guess.
  inline SSSAOData& Data() { return mSSAO; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SSSAOData mSSAO;
};
CHECK_SIZEOF(CSSAOContextSceneNodeProxy, 0x78);
