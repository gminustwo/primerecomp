#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CChromaticAberrationContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CChromaticAberrationContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CChromaticAberrationContextSceneNodeProxy*
  Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
        const CChromaticAberrationContextSceneNodeCreateData& createData);
  CChromaticAberrationContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                            const rstl::ncrc_ptr< CChromaticAberrationContextSceneNodeData >& data,
                                            bool active, ushort priority);
  ~CChromaticAberrationContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline SChromaticAberrationParams& Params() { return mParams; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SChromaticAberrationParams mParams;
};
CHECK_SIZEOF(CChromaticAberrationContextSceneNodeProxy, 0x78);
