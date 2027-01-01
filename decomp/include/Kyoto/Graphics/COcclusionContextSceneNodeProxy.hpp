#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/COcclusionContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// What can be seen, on the game's side. The names of the fields are guesses.
class COcclusionContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static COcclusionContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                                bool active, ushort list);
  COcclusionContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                  const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                  const rstl::ncrc_ptr< COcclusionContextSceneNodeData >& data, bool active,
                                  ushort list);
  ~COcclusionContextSceneNodeProxy() override;
  void PushTransferData() override;

  const COcclusionBuffer& GetOcclusionBuffer() const;
  const COcclusionNodeDataCollection& GetOcclusionNodeData() const;
  COcclusionNodeDataCollection& OcclusionNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  COcclusionNodeDataCollection mCollection;
};
CHECK_SIZEOF(COcclusionContextSceneNodeProxy, 0xc8);
