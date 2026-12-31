#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SShadowDecalInfo.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CShadowDecalSceneNodeCreateData;
class CShadowDecalSceneNodeData;

// A shadow that is a decal on what is below its caster, on the game's side.
class CShadowDecalSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CShadowDecalSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                           const CShadowDecalSceneNodeCreateData& createData);
  CShadowDecalSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CShadowDecalSceneNodeData >& data, bool active, ushort priority);
  ~CShadowDecalSceneNodeProxy() override;
  void PushTransferData() override;

  void SetShadowInfo(const SShadowDecalInfo& info);
  void SetShadowAlpha(float alpha);
  void SetFadeOutStartPercentFromTop(float percent);
  void SetDepthBiasPushMeters(float push);
  void SetLodParams(const NCustomRender::SShadowMapLodParams& params);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SShadowDecalInfo mInfo;
};
CHECK_SIZEOF(CShadowDecalSceneNodeProxy, 0x140);
