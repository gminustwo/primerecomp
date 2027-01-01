#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/IObjectStore.hpp"

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CSimpleGeomSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >,
    void (*)(CSceneNodeProxy*), &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;

CSimpleGeomSceneNodeCreateData::CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                               IObjectStore& store, const CObjectId& texture,
                                                               const CObjectId& id, const CVector2i& grid, uint frame,
                                                               const SRenderDepthBiasOverrideData& depthBias,
                                                               const CColor4f& color,
                                                               const NSimpleGeom::TOptions& options)
: mData(data)
, mStore(&store)
, mTexture(texture)
, mId(id)
, mGrid(grid)
, mFrame(frame)
, mDepthBias(depthBias)
, mColor(color)
, mOptions(options) {}

CSimpleGeomSceneNodeCreateData::CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                               IObjectStore& store, const CObjectId& texture,
                                                               const CObjectId& id,
                                                               const SRenderDepthBiasOverrideData& depthBias,
                                                               const CColor4f& color,
                                                               const NSimpleGeom::TOptions& options)
: mData(data)
, mStore(&store)
, mTexture(texture)
, mId(id)
, mGrid(1, 1)
, mFrame(0)
, mDepthBias(depthBias)
, mColor(color)
, mOptions(options) {}

CSimpleGeomSceneNodeCreateData::CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                               const SRenderDepthBiasOverrideData& depthBias,
                                                               const CColor4f& color,
                                                               const NSimpleGeom::TOptions& options,
                                                               rstl::optional_object< CVector2i > size)
: mData(data)
, mStore(nullptr)
, mTexture(CObjectId::Invalid())
, mId(CObjectId::Invalid())
, mGrid(1, 1)
, mFrame(0)
, mDepthBias(depthBias)
, mColor(color)
, mOptions(options)
, mTileSize(size) {}

CSimpleGeomSceneNodeCreateData::CSimpleGeomSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore& store, const CObjectId& texture, const CObjectId& id,
    const SRenderDepthBiasOverrideData& depthBias, const CColor4f& color, const NSimpleGeom::TOptions& options,
    rstl::optional_object< CVector2i > tileSize, rstl::optional_object< TCorners > corners)
: mData(data)
, mStore(&store)
, mTexture(texture)
, mId(id)
, mGrid(1, 1)
, mFrame(0)
, mDepthBias(depthBias)
, mColor(color)
, mOptions(options)
, mTileSize(tileSize)
, mCorners(corners) {}

CSimpleGeomSceneNodeProxy* CSimpleGeomSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                            const CSimpleGeomSceneNodeCreateData& createData,
                                                            const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CSimpleGeomSceneNode, CSimpleGeomSceneNodeCreateData,
                                                    CSimpleGeomSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CSimpleGeomSceneNodeData > data = rstl::make_ncrc_ptr< CSimpleGeomSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CSimpleGeomSceneNodeProxy(scene, builder, data, xf, active, createData.mColor, createData.mFrame);
}

CSimpleGeomSceneNodeProxy::~CSimpleGeomSceneNodeProxy() {}

CSimpleGeomSceneNodeProxy::CSimpleGeomSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                     const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                     const rstl::ncrc_ptr< CSimpleGeomSceneNodeData >& data,
                                                     const CTransform4f& xf, bool active, const CColor4f& color,
                                                     const uint& frame)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mColorChanged(false)
, mFrameChanged(false)
, mBoundsChanged(false)
, mColor(color)
, mFrame(frame) {}

void CSimpleGeomSceneNodeProxy::SetColorDiffuse(const CColor4f& color) {
  if (color.GetRed() == mColor.GetRed() && color.GetGreen() == mColor.GetGreen() &&
      color.GetBlue() == mColor.GetBlue() && color.GetAlpha() == mColor.GetAlpha()) {
    return;
  }
  mColor = color;
  mColorChanged = true;
}

void CSimpleGeomSceneNodeProxy::SetFrame(const uint& frame) {
  if (frame != mFrame) {
    mFrame = frame;
    mFrameChanged = true;
  }
}

bool CSimpleGeomSceneNodeProxy::GetBoundsIfChanged(CAABox& bounds) {
  if (!mBoundsChanged) {
    return false;
  }
  bounds = mBounds;
  mBoundsChanged = false;
  return true;
}

void CSimpleGeomSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CSimpleGeomSceneNodeData& data = static_cast< CSimpleGeomSceneNodeData& >(*GetSharedData());
  if (mColorChanged) {
    data.mColor = mColor;
    data.mColorChanged = true;
    mColorChanged = false;
  }
  if (mFrameChanged) {
    data.mFrame = mFrame;
    data.mFrameChanged = true;
    mFrameChanged = false;
  }
  if (data.mBoundsChanged) {
    mBounds = data.mBounds;
    mBoundsChanged = true;
    data.mBoundsChanged = false;
  }
}
