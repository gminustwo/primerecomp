#pragma once

#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CXRayContextSceneNode.hpp"

// How the X-Ray Visor shows a room, on the game's side. The names of the fields are guesses.
class CXRayContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CXRayContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                           const CXRayContextSceneNodeCreateData& createData);
  CXRayContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CXRayContextSceneNodeData >& data, bool active, ushort list);
  ~CXRayContextSceneNodeProxy() override;
  void PushTransferData() override;

  inline SXRayData& XRayData() { return mXRayData; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SXRayData mXRayData;
};
CHECK_SIZEOF(CXRayContextSceneNodeProxy, 0x78);
