#include "GuiSys/CGuiMorphSpriteSceneNode.hpp"

#include "GuiSys/CGuiMorphSpriteRenderCommands.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialMorphSprite.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CColor4i.hpp"

using NGuiMorphSpriteRender::CGuiMorphSpriteRangeRenderCommand;
using NGuiMorphSpriteRender::CGuiMorphSpriteRenderCommand;

static const int kMaxCopyWidth = 1600;
static const int kMaxCopyHeight = 900;
static const CColor4i kCheckerOdd(uchar(0xaa), uchar(0xaa), uchar(0xaa), uchar(0xff));
static const CColor4i kCheckerEven(uchar(0), uchar(0), uchar(0), uchar(0xff));

CGuiMorphSpriteSceneNode::CGuiMorphSpriteSceneNode(TNodeId id, const CGuiMorphSpriteSceneNodeCreateData& createData,
                                                   const rstl::ncrc_ptr< CGuiMorphSpriteSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mPrimitive(createData.mPrimitive)
, mTexture(createData.mTexture.empty()
               ? rstl::optional_object< TCachedToken< CGraphicsTextureToken > >()
               : rstl::optional_object< TCachedToken< CGraphicsTextureToken > >(
                     TCachedToken< CGraphicsTextureToken >(createData.mStore->GetObj(createData.mTexture.data()))))
, mBounds(CAABox::skInvertedBox)
, mZoom(createData.mZoom)
, mCopy(SScalableTextureDesc::RenderTarget())
, mCopyFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer()) {
  if (mTexture.valid()) {
    mTexture->Lock();
    if (mTexture->TryToCache()) {
      mMaterial = NMaterialMorphSprite::build_texture_sample_instance(*mTexture);
    }
  } else if (mZoom) {
    // Until the first copy is there
    mMaterial = NMaterialMorphSprite::build_zoom_texture_sample_instance(CGraphicsUtil::BuildCheckerTexture(
        16, 16, 4, kCheckerOdd, kCheckerEven, ETextureFilter(1)));
  } else {
    mMaterial = NMaterialMorphSprite::build_transformed_instance();
  }
  {
    const int count = createData.mPositions.size();
    const bool tangents = !createData.mTangents.empty();
    CGraphicsStreamBuilder builder;
    builder.ReserveVertexBufferSpace(count);
    for (int i = 0; i < count; ++i) {
      builder.StreamPosition(createData.mPositions[i]);
      builder.StreamColor(createData.mColors[i]);
      if (tangents) {
        builder.StreamTangent(createData.mTangents[i]);
      }
      builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, createData.mTexCoords[i]);
    }
    const rstl::ncrc_ptr< CGraphicsVertexBufferToken > vertices = builder.BuildVertexBuffer(kBT_0);
    mVertices = vertices;
  }
  if (mZoom) {
    mCopy.InitializeMaximumTexture(SScalableTextureDim(kMaxCopyWidth, kMaxCopyHeight, 1, 1), ETextureFormat(13));
  }
}

CGuiMorphSpriteSceneNode::~CGuiMorphSpriteSceneNode() {}

void CGuiMorphSpriteSceneNode::PullTransferData(CScene& scene) { CRenderSceneNode::PullTransferData(scene); }

void CGuiMorphSpriteSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  x31_2_ = mVertices->GetVertexCount() != 0;
}

void CGuiMorphSpriteSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                              const CSceneRenderContext& renderContext,
                                                              const IRenderSceneNodeCustomData* data) const {
  if (!x31_2_ || data == nullptr || mMaterial.get() == nullptr) {
    return;
  }
  switch (data->GetId()) {
  case NGuiMorphSpriteRender::kGMC_Render:
    RenderInternal(context, renderContext, static_cast< const CGuiMorphSpriteRenderCommand& >(*data), 0,
                   mVertices->GetVertexCount());
    break;
  case NGuiMorphSpriteRender::kGMC_RenderRanges:
    RenderRanges(context, renderContext, static_cast< const CGuiMorphSpriteRangeRenderCommand& >(*data));
    break;
  }
}

void CGuiMorphSpriteSceneNode::RenderRanges(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            const CGuiMorphSpriteRangeRenderCommand& command) const {
  CGraphicsState state;
  state.SetDepthMode(command.mData.mDepth);
  state.SetBlendMode(command.mData.mBlend);
  state.SetCullMode(kCM_None);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(command.mTransform);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(mMaterial.get());
  mMaterial->BindScalarData(NMaterialMorphSprite::get_lerp_value_data_id(), command.mData.mLerp);
  mMaterial->BindVec4Data(NMaterialMorphSprite::get_uv_params_data_id(), command.mData.mUvParams);
  mMaterial->BindColorData(NMaterialMorphSprite::get_model_color_data_id(), command.mData.mColor);
  SMaterialDrawInfo info;
  info.mTechnique = renderContext.mTechnique;
  const rstl::memory_array< const SDrawInstancedIndirectData > ranges(command.mRanges.data(), command.mRanges.size());
  if (context.BindVertexBuffer(*mVertices)) {
    if (const CMaterial* material = CMaterialExec::ApplyMaterial(context, instance, info)) {
      context.DrawInstancedPrimitivesMulti(mPrimitive, ranges);
      material->DetachMaterial(context, info);
    }
  }
}

void CGuiMorphSpriteSceneNode::RenderInternal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                              const CGuiMorphSpriteRenderCommand& command, uint firstVertex,
                                              uint vertexCount) const {
  if (mZoom) {
    const rstl::ncrc_ptr< CGraphicsTextureToken > copy = CopyFrameBuffer(context);
    mMaterial->BindTextureData(NMaterialMorphSprite::get_texture_sample_data_id(), copy);
  }
  CGraphicsState state;
  state.SetDepthMode(command.mData.mDepth);
  state.SetBlendMode(command.mData.mBlend);
  state.SetCullMode(kCM_None);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(command.mTransform);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(mMaterial.get());
  mMaterial->BindScalarData(NMaterialMorphSprite::get_lerp_value_data_id(), command.mData.mLerp);
  mMaterial->BindVec4Data(NMaterialMorphSprite::get_uv_params_data_id(), command.mData.mUvParams);
  mMaterial->BindColorData(NMaterialMorphSprite::get_model_color_data_id(), command.mData.mColor);
  CMaterialExec::DrawMesh(context, *mVertices, instance, mPrimitive, firstVertex, vertexCount,
                          renderContext.mTechnique);
}

rstl::ncrc_ptr< CGraphicsTextureToken >
CGuiMorphSpriteSceneNode::CopyFrameBuffer(CGraphicsDeviceContext& context) const {
  CGraphicsFrameBufferToken* const bound = context.GetBoundFrameBuffer();
  if (bound == nullptr) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  const rstl::ncrc_ptr< CGraphicsTextureToken > source = bound->GetColorAttachment(0);
  rstl::ncrc_ptr< CGraphicsTextureToken > copy;
  mCopy.InitializeScaledTexture(SScalableTextureDim(source->GetWidth(), source->GetHeight(), 1, 1), &copy);
  mCopyFrameBuffer->ReplaceAttachments(copy, rstl::ncrc_ptr< CGraphicsTextureToken >());
  const rstl::single_ptr< CMaterialInstanceData > material =
      NMaterialSimpleTexture::build_texture_sample_untransformed_instance(source);
  const CMaterialInstance instance({material.get()}); // not used
  {
    const CGraphicsState state = context.GetBoundState();
    const CGraphicsTransformCache transforms = context.TransformCache();
    CRender2D::BindState(context, EBlendMode(0));
    CRender2D::SetupTransforms(context.TransformCache());
    context.InsertBarrier(EBarrierType(1));
    context.BindFrameBuffer(*mCopyFrameBuffer);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *material);
    context.InsertBarrier(EBarrierType(1));
    context.TransformCache() = transforms;
    context.BindState(state);
    context.BindFrameBuffer(*bound);
  }
  return mCopyFrameBuffer->GetColorAttachment(0);
}

const CAABox& CGuiMorphSpriteSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CGuiMorphSpriteSceneNode::GetTransform() const { return CTransform4f::skIdentity; }
