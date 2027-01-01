#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "types.h"

class CAuiImagePaneSceneNodeData;
class CGuiRenderCommandState;
struct SBlendModeState;
struct SDepthModeState;

class CAuiImagePaneSceneNodeCreateData {
public:
  CAuiImagePaneSceneNodeCreateData(const CSimpleGeomSceneNodeCreateData& data, float interval);

  CSimpleGeomSceneNodeCreateData mData;
  float mInterval;
};
CHECK_SIZEOF(CAuiImagePaneSceneNodeCreateData, 0xb8);

// An image pane in its scene.
class CAuiImagePaneSceneNodeProxy : public CSimpleGeomSceneNodeProxy {
public:
  static CAuiImagePaneSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const CAuiImagePaneSceneNodeCreateData& data,
                                            const CTransform4f& xf, bool active);

  CAuiImagePaneSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const rstl::ncrc_ptr< CAuiImagePaneSceneNodeData >& data, const CTransform4f& xf,
                              bool active);
  ~CAuiImagePaneSceneNodeProxy() override;
  void PushTransferData() override;

  void QueueRender(CGuiRenderCommandState& state, uint frame, const CColor4f& color, float deRes,
                   const SDepthModeState& depth, const SBlendModeState& blend) const;
  bool GetImageSizeIfChanged(CVector2i& size);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  bool xc4_0_ : 1;
  bool mImageSizeChanged : 1;
  CVector2i mImageSize;
};
CHECK_SIZEOF(CAuiImagePaneSceneNodeProxy, 0xd0);
