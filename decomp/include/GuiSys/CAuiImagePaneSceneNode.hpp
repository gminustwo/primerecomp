#pragma once

#include "GuiSys/CAuiImagePaneSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNode.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NCustomRender {
class CImagePaneRenderCommand;
}

// What both sides leave for each other. The names of the fields of both classes are guesses.
class CAuiImagePaneSceneNodeData : public CSimpleGeomSceneNodeData {
public:
  CAuiImagePaneSceneNodeData();

  bool x6c_0_ : 1;
  bool mImageSizeChanged : 1;
  float x70_;
  CVector2i mImageSize;
};
CHECK_SIZEOF(CAuiImagePaneSceneNodeData, 0x80);

// A picture of the HUD, one of several in its texture.
class CAuiImagePaneSceneNode : public CSimpleGeomSceneNode {
public:
  CAuiImagePaneSceneNode(TNodeId id, const CAuiImagePaneSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CAuiImagePaneSceneNodeData >& data);
  ~CAuiImagePaneSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;

private:
  void RenderImagePane(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                       const NCustomRender::CImagePaneRenderCommand& command) const;

  rstl::vector< CVector4f > mFrames; // where each picture is, and its size
  float mMipLevelCount;
};
CHECK_SIZEOF(CAuiImagePaneSceneNode, 0x2d0);
