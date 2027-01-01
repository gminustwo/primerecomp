#include "GuiSys/CAuiImagePaneSceneNode.hpp"

#include "GuiSys/CImagePaneRenderCommand.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "MetroidPrime/NContainerUtils.hpp"

static inline rstl::single_ptr< CMaterialInstanceData > build_instance(const CVector4f& frame, const CColor4f& color,
                                                                       float mipLevel) {
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(NMaterialSimpleTexture::get_texcoord_anim_data_id(), CColor4f::FromVector4f(frame))
      .AddColor(NMaterialSimpleTexture::get_color_sample_data_id(), color)
      .AddFloat(NMaterialSimpleTexture::get_mip_level_data_id(), mipLevel);
  return builder.Finalize(skUnknownMaterialId, TMaterialFlags());
}

CAuiImagePaneSceneNode::CAuiImagePaneSceneNode(TNodeId id, const CAuiImagePaneSceneNodeCreateData& createData,
                                               const rstl::ncrc_ptr< CAuiImagePaneSceneNodeData >& data)
: CSimpleGeomSceneNode(id, createData.mData, data) {
  mTexture->Lock();
  float mipLevelCount = 1.f;
  if (mTexture->TryToCache()) {
    mipLevelCount = float(mTexture->GetLast()->GetMipLevelRange().mCount);
  }
  mTexture->UnlockAndForget();
  mMipLevelCount = mipLevelCount;
  mGrid = CVector2i(mTextureSize.GetX() / mTileSize.GetX(), mTextureSize.GetY() / mTileSize.GetY());
  NContainerUtils::make_room(mFrames, mGrid.GetX() * mGrid.GetY());
  const float columns = float(mGrid.GetX());
  const float rows = float(mGrid.GetY());
  float left = 0.f; // goes on from row to row: the texture repeats
  float top = 0.f;
  for (int y = 0; y < mGrid.GetY(); ++y) {
    for (int x = 0; x < mGrid.GetX(); ++x) {
      mFrames.push_back(CVector4f(left, top, 1.f / columns, 1.f / rows));
      left += 1.f / columns;
    }
    top += 1.f / rows;
  }
}

CAuiImagePaneSceneNode::~CAuiImagePaneSceneNode() {}

void CAuiImagePaneSceneNode::PullTransferData(CScene& scene) {
  CSimpleGeomSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CAuiImagePaneSceneNodeData& data = static_cast< CAuiImagePaneSceneNodeData& >(*mData);
  if (mTextureSize != data.mImageSize) {
    data.mImageSize = mTextureSize;
    data.mImageSizeChanged = true;
  }
}

void CAuiImagePaneSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                            const CSceneRenderContext& renderContext,
                                                            const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  if (data->GetId() == 0) {
    RenderImagePane(scene, context, renderContext,
                    static_cast< const NCustomRender::CImagePaneRenderCommand& >(*data));
  }
}

void CAuiImagePaneSceneNode::RenderImagePane(const CScene& scene, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext,
                                             const NCustomRender::CImagePaneRenderCommand& command) const {
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(GetTransform());
  const CScopedCullMode cullMode(context, kCM_None);
  const rstl::single_ptr< CMaterialInstanceData > material =
      build_instance(mFrames[command.mFrame], command.mColor, (mMipLevelCount - 1.f) * command.mDeRes);
  mRenderable.RenderUnsorted(context, renderContext, material.get());
}
