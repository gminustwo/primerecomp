#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CHandleIndexer.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CVolumetricFogSceneNode.hpp"
#include "Kyoto/Graphics/SVolumetricFogData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The fog of a scene, of which there is one.
class CVolumetricFogSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static float CalculateDensityForParams(float distance, float visibility);
  static CVolumetricFogSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const CVolumetricFogSceneNodeCreateData& createData,
                                             const SVolumetricFogDynamicData& dynamicData, bool active);

  CVolumetricFogSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                               const CVolumetricFogSceneNodeCreateData& createData,
                               const rstl::ncrc_ptr< CVolumetricFogSceneNodeData >& data, bool active);
  ~CVolumetricFogSceneNodeProxy() override;
  void PushTransferData() override;
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  // They give the region's handle.
  uint AddRegion(const SVolumetricFogCreateState& createState, const SVolumetricFogRegionState& state);
  void AddRegionForHandle(uint handle, const SVolumetricFogCreateState& createState,
                          const SVolumetricFogRegionState& state);
  void RemoveRegion(uint handle);
  void ChangeRegion(uint handle, const SVolumetricFogRegionState& state);

  // The names are guesses.
  static inline CVolumetricFogSceneNodeProxy* Get() { return spInstance; }
  inline const SVolumetricFogDynamicData& GetDynamicData() const { return mDynamicData; }
  inline SVolumetricFogDynamicData& DynamicData() { return mDynamicData; }
  inline void SetDynamicData(const SVolumetricFogDynamicData& data) { mDynamicData = data; }

private:
  static CVolumetricFogSceneNodeProxy* spInstance;

  SVolumetricFogDynamicData mDynamicData;
  rstl::single_ptr< CHandleIndexer > mHandles;
};
CHECK_SIZEOF(CVolumetricFogSceneNodeProxy, 0x200);
