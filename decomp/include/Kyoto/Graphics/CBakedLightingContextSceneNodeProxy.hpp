#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class CAABox;
class CBakedLightingContextSceneNodeData;
class CBakedLightingDataStorage;
class IBakedLightingProbeStorage;

// Gives a scene its light that was computed in advance.
class CBakedLightingContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CBakedLightingContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                                    bool active, ushort priority,
                                                    rstl::ncrc_ptr< CBakedLightingDataStorage >&& data,
                                                    bool wholeZone, const CAABox& bounds, const CColor4f& modulation,
                                                    int lightingPriority);
  CBakedLightingContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                      const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                      const rstl::ncrc_ptr< CBakedLightingContextSceneNodeData >& nodeData, bool active,
                                      ushort priority, rstl::ncrc_ptr< CBakedLightingDataStorage >&& data,
                                      const CColor4f& modulation, int lightingPriority);
  ~CBakedLightingContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetModulationColor(const CColor4f& color);
  void SetPriority(int priority);
  const IBakedLightingProbeStorage* GetBakedLightingProbeStorage() const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  rstl::ncrc_ptr< CBakedLightingDataStorage > mLighting;
  CColor4f mModulationColor;
  int mLightingPriority;
};
CHECK_SIZEOF(CBakedLightingContextSceneNodeProxy, 0x90);
