#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CVertexBlendContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The palette for the paint on vertices, on the game's side. The names of the fields are guesses.
class CVertexBlendContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CVertexBlendContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                                  NVertexBlend::EPaletteResourceType type, ushort priority,
                                                  int objectStoreId);
  CVertexBlendContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                    const rstl::ncrc_ptr< CVertexBlendNodeData >& data,
                                    NVertexBlend::EPaletteResourceType type, ushort priority);
  ~CVertexBlendContextSceneNodeProxy() override;
  void PushTransferData() override;

  CVertexBlendNodeData& NodeData();
  const CVertexBlendNodeData& GetNodeData() const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CVertexBlendNodeData mNodeData;
};
CHECK_SIZEOF(CVertexBlendContextSceneNodeProxy, 0xc0);
