#include "GuiSys/CAuiImagePaneSceneNodeProxy.hpp"

#include "GuiSys/CAuiImagePaneSceneNode.hpp"
#include "GuiSys/CImagePaneRenderCommand.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "rstl/auto_ptr.hpp"

CAuiImagePaneSceneNodeCreateData::CAuiImagePaneSceneNodeCreateData(const CSimpleGeomSceneNodeCreateData& data,
                                                                   float interval)
: mData(data), mInterval(interval) {}

CAuiImagePaneSceneNodeData::CAuiImagePaneSceneNodeData()
: x6c_0_(false), mImageSizeChanged(false), x70_(0.f), mImageSize(0, 0) {}

CAuiImagePaneSceneNodeProxy* CAuiImagePaneSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                const CAuiImagePaneSceneNodeCreateData& createData,
                                                                const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CAuiImagePaneSceneNode, CAuiImagePaneSceneNodeCreateData,
                                                    CAuiImagePaneSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CAuiImagePaneSceneNodeData > data(new CAuiImagePaneSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CAuiImagePaneSceneNodeProxy(scene, builder, data, xf, active);
}

CAuiImagePaneSceneNodeProxy::CAuiImagePaneSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                         const rstl::ncrc_ptr< CAuiImagePaneSceneNodeData >& data,
                                                         const CTransform4f& xf, bool active)
: CSimpleGeomSceneNodeProxy(scene, builder, data, xf, active, data->mColor, data->mFrame)
, xc4_0_(false)
, mImageSizeChanged(false)
, mImageSize(0, 0) {}

CAuiImagePaneSceneNodeProxy::~CAuiImagePaneSceneNodeProxy() {}

void CAuiImagePaneSceneNodeProxy::QueueRender(CGuiRenderCommandState& state, uint frame, const CColor4f& color,
                                              float deRes, const SDepthModeState& depth,
                                              const SBlendModeState& blend) const {
  state.AddVisorHUDCommand< NCustomRender::CImagePaneRenderCommand >(GetNode(), frame, color, deRes, depth, blend);
}

bool CAuiImagePaneSceneNodeProxy::GetImageSizeIfChanged(CVector2i& size) {
  if (!mImageSizeChanged) {
    return false;
  }
  size = mImageSize;
  mImageSizeChanged = false;
  return true;
}

void CAuiImagePaneSceneNodeProxy::PushTransferData() {
  CSimpleGeomSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CAuiImagePaneSceneNodeData& data = static_cast< CAuiImagePaneSceneNodeData& >(*GetSharedData());
  if (data.mImageSizeChanged) {
    mImageSize = data.mImageSize;
    mImageSizeChanged = true;
    data.mImageSizeChanged = false;
  }
}
