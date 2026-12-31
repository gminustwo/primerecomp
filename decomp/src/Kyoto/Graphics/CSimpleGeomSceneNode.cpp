#include "Kyoto/Graphics/CSimpleGeomSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NGraphicsUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace {
// The names of these are guesses.
inline CVector2i GetTextureSize(const CSimpleGeomSceneNodeCreateData& createData,
                                rstl::optional_object< TCachedToken< CGraphicsTextureToken > >& texture) {
  uint width = 0;
  uint height = 0;
  if (const CGraphicsTextureToken* token = createData.TextureToken().get()) {
    width = token->GetFullTextureWidth();
    height = createData.TextureToken()->GetFullTextureHeight();
  } else if (texture.valid()) {
    texture->Lock();
    if (const CGraphicsTextureToken* loaded = texture->TryCache()) {
      width = loaded->GetFullTextureWidth();
      height = texture->GetLast()->GetFullTextureHeight();
    }
    texture->UnlockAndForget();
  }
  return CVector2i(width, height);
}

inline CSimpleGeomSceneNodeCreateData::TCorners GetCorners(const CVector2i& grid, const CVector2i& tileSize) {
  CSimpleGeomSceneNodeCreateData::TCorners corners;
  const float x = float(tileSize.GetX()) * 0.5f;
  const float y = float(tileSize.GetY()) * 0.5f;
  // Only one tile's fit; what is behind them isn't made yet.
  for (int i = grid.GetX() * grid.GetY(); i != 0; --i) {
    corners.push_back(CVector3f(-x, -y, 0.f));
    corners.push_back(CVector3f(-x, y, 0.f));
    corners.push_back(CVector3f(x, -y, 0.f));
    corners.push_back(CVector3f(x, y, 0.f));
  }
  return corners;
}

inline rstl::single_ptr< CMaterialInstanceData >
BuildMaterial(const CSimpleGeomSceneNodeCreateData& createData,
              const rstl::optional_object< TCachedToken< CGraphicsTextureToken > >& texture, bool depthOnly) {
  if (createData.TextureToken()) {
    return NMaterialSimpleTexture::build_transform_texture_sample_mod_color_instance(
        createData.TextureToken(), CVector4f(0.f, 0.f, 1.f, 1.f), createData.mColor);
  }
  if (depthOnly) {
    return NMaterialSimpleDepth::build_depth_only_texture_alpha_test_instance(*texture);
  }
  return NMaterialSimpleTexture::build_transform_texture_sample_mod_color_mip_instance(
      *texture, CVector4f(0.f, 0.f, 1.f, 1.f), createData.mColor);
}

// Four vertices for each tile, all of them in the same place.
inline CMeshRenderable BuildRenderable(const CVector2i& grid, uint frame, bool flipVertically,
                                       const CSimpleGeomSceneNodeCreateData::TCorners& corners,
                                       const rstl::auto_ptr< CMaterialInstanceData >& material) {
  const uint count = grid.GetX() * grid.GetY();
  CGraphicsStreamBuilder builder;
  builder.ReserveIndexBufferSpace(count * 4);
  const float du = 1.f / float(uint(grid.GetX()));
  const float dv = 1.f / float(uint(grid.GetY()));
  for (uint i = 0; i < count; ++i) {
    const float u = du * float(i % uint(grid.GetX()));
    const float v = dv * float((count - 1 - i) / uint(grid.GetX()));
    const float bottom = flipVertically ? dv + v : v;
    const float top = flipVertically ? v : dv + v;
    builder.StreamPosition(corners[0]);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(u, bottom));
    builder.StreamPosition(corners[1]);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(u, top));
    builder.StreamPosition(corners[2]);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(du + u, bottom));
    builder.StreamPosition(corners[3]);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(du + u, top));
    builder.StreamIndex(i * 4);
    builder.StreamIndex(i * 4 + 1);
    builder.StreamIndex(i * 4 + 2);
    builder.StreamIndex(i * 4 + 3);
  }
  CAABox bounds = CAABox::skInvertedBox;
  bounds.AccumulateBounds(corners[0]);
  bounds.AccumulateBounds(corners[1]);
  bounds.AccumulateBounds(corners[2]);
  bounds.AccumulateBounds(corners[3]);
  return CMeshRenderable(CTransform4f::skIdentity, TDrawFlags(), builder.BuildVertexBuffer(EBufferType(0)),
                         builder.BuildIndexBuffer(EBufferType(0)), bounds, material, kPrim_TriangleStrip, frame * 4,
                         4);
}

// In the middle of a pixel when an odd number of them has to fit.
inline float SnapToPixel(float position, float scale, int size) {
  const float pixels = position / scale;
  return scale * ((size & 1) != 0 ? __builtin_floorf(pixels) + 0.5f : __builtin_floorf(pixels + 0.5f));
}
} // namespace

static inline TCachedToken< CGraphicsTextureToken > LoadTexture(const CSimpleGeomSceneNodeCreateData& createData) {
  return TCachedToken< CGraphicsTextureToken >(
      createData.mStore->GetObj(CObjectTag('TXTR', createData.mTexture, createData.mId, nullptr)));
}

CSimpleGeomSceneNode::CSimpleGeomSceneNode(TNodeId id, const CSimpleGeomSceneNodeCreateData& createData,
                                           const rstl::ncrc_ptr< CSimpleGeomSceneNodeData >& data)
: CRenderSceneNode(id, createData.mData, data)
, mTexture(createData.TextureToken()
               ? rstl::optional_object< TCachedToken< CGraphicsTextureToken > >()
               : rstl::optional_object< TCachedToken< CGraphicsTextureToken > >(
                     static_cast< const TCachedToken< CGraphicsTextureToken >& >(LoadTexture(createData))))
, mPixelPerfect(!createData.mTileSize.valid() && !createData.mCorners.valid())
, mDepthOnly(createData.mOptions.Has(NSimpleGeom::kSGO_WriteDepth))
, mWriteDepth(createData.mOptions.Has(NSimpleGeom::kSGO_WriteDepth) ||
              createData.mOptions.Has(NSimpleGeom::kSGO_WriteDepthToo))
, mTestDepth(createData.mOptions.Has(NSimpleGeom::kSGO_TestDepth))
, mMultiply(createData.mOptions.Has(NSimpleGeom::kSGO_Multiply))
, mSnapToPixels(createData.mOptions.Has(NSimpleGeom::kSGO_SnapToPixels))
, mFlipVertically(createData.mOptions.Has(NSimpleGeom::kSGO_FlipVertically))
, mTextureSize(GetTextureSize(createData, mTexture))
, mFrame(createData.mFrame)
, mGrid(createData.mGrid)
, mTileSize(createData.mTileSize.valid()
                ? *createData.mTileSize
                : CVector2i(mTextureSize.GetX() / mGrid.GetX(), mTextureSize.GetY() / mGrid.GetY()))
, mCorners(createData.mCorners.valid() ? *createData.mCorners : GetCorners(mGrid, mTileSize))
, mMaterial(BuildMaterial(createData, mTexture, mDepthOnly).release())
, mRenderable(BuildRenderable(mGrid, mFrame, mFlipVertically, mCorners, mMaterial))
, mDepthBias(createData.mDepthBias)
, mScale(CTransform4f::skIdentity) {
  mRenderable.State().SetCullMode(kCM_None);
  mRenderable.State().SetDepthMode(
      SDepthModeState(EDepthTestEnabled(createData.mOptions.Has(NSimpleGeom::kSGO_TestDepth)), ECompareFunction(4),
                      EDepthWriteEnabled(createData.mOptions.Has(NSimpleGeom::kSGO_WriteDepth) ||
                                         createData.mOptions.Has(NSimpleGeom::kSGO_WriteDepthToo))));
  mRenderable.State().SetBlendMode(
      SBlendModeState(createData.mOptions.Has(NSimpleGeom::kSGO_Additive)   ? kBM_Additive
                      : createData.mOptions.Has(NSimpleGeom::kSGO_Multiply) ? kBM_Multiply
                                                                             : kBM_Alpha));
  if (mPixelPerfect) {
    mScale.Set(0, 0, NGraphicsUtil::NativePixelPerfectScaleX());
    mScale.Set(1, 1, NGraphicsUtil::NativePixelPerfectScaleY());
  }
}

CSimpleGeomSceneNode::~CSimpleGeomSceneNode() {}

void CSimpleGeomSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CSimpleGeomSceneNodeData& data = static_cast< CSimpleGeomSceneNodeData& >(*mData);
  if (data.mColorChanged) {
    mMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), data.mColor);
    data.mColorChanged = false;
  }
  if (data.mFrameChanged) {
    mFrame = data.mFrame;
    mRenderable.SetIndexOffset(mFrame * 4);
    data.mFrameChanged = false;
  }
  if (mPixelPerfect && mSnapToPixels) {
    data.mTransform.Set(0, 3, SnapToPixel(data.mTransform.Get(0, 3), mScale.Get(0, 0), mTileSize.GetX()));
    data.mTransform.Set(1, 3, SnapToPixel(data.mTransform.Get(1, 3), mScale.Get(1, 1), mTileSize.GetY()));
  }
  mRenderable.SetTransform(data.mTransform * mScale);
  mRenderable.SetDrawFlags(data.mDrawFlags);

  const CAABox local = mRenderable.GetLocalBounds();
  const CAABox bounds = local.GetTransformedAABox(GetTransform());
  if (!mBounds.GetMinPoint().IsEqualTo(bounds.GetMinPoint(), 1.1920929e-07f) ||
      !mBounds.GetMaxPoint().IsEqualTo(bounds.GetMaxPoint(), 1.1920929e-07f)) {
    mBounds = bounds;
    data.mBounds = local.GetTransformedAABox(mScale);
    data.mBoundsChanged = true;
  }
}

void CSimpleGeomSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                         const CSceneRenderContext& renderContext,
                                                         CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (x31_2_) {
    bins.Sort(mDepthOnly ? kSRS_UnsortedConcurrent : kSRS_Sorted)
        .AddSortEntry(SSceneRenderSortEntry(this, 0, 0.f, mRenderable.GetBounds()));
  }
}

void CSimpleGeomSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                  CSceneRenderContext& renderContext,
                                                  const SSceneRenderSortEntry& entry) const {
  CRenderSceneNode::RenderDepthSortedEntry(scene, context, renderContext, entry);
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  if (mDepthBias.x0_.valid() && *mDepthBias.x0_ != 0.f) {
    depthBias.emplace(context, mBounds, *mDepthBias.x0_);
  }
  mRenderable.RenderUnsorted(context, renderContext, nullptr);
}

void CSimpleGeomSceneNode::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                       const CSceneRenderContext& renderContext,
                                       const SSceneRenderSortEntry& entry) const {
  if (x31_2_ && !mDepthBias.x0_.valid()) {
    mRenderable.RenderZPass(context, renderContext);
  }
}

const CTransform4f& CSimpleGeomSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

float CSimpleGeomSceneNode::GetDepthBias() const { return mDepthBias.x0_.valid() ? *mDepthBias.x0_ : 0.f; }

const CAABox& CSimpleGeomSceneNode::GetBounds() const { return mBounds; }

CSimpleGeomSceneNodeData::CSimpleGeomSceneNodeData()
: mColorChanged(false), mFrameChanged(false), mBoundsChanged(false), mColor(1.f, 1.f, 1.f, 1.f), mFrame(0) {}
