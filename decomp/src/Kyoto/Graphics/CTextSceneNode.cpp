#include "Kyoto/Graphics/CTextSceneNode.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // for the checker
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/NGraphicsUtil.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialFont.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "rstl/reserve_by_doubling.hpp"

using namespace NRenderText;

namespace {
const int skIndicesPerQuad = 6;

inline bool HasShadow(const SRenderTextInfo& text) {
  return text.mOptions.Has(kTO_Shadow) && text.mColors.mShadow.GetAlpha() > 0.f;
}

inline bool HasOutline(const SRenderTextInfo& text) {
  return !HasShadow(text) && text.mOptions.Has(kTO_Outline) && text.mColors.mOutline.GetAlpha() > 0.f;
}

inline bool IsOdd(float size) { return int(__builtin_floorf(size + 0.5f)) & 1; }

// To the middle of a pixel when the size is odd, or else to its edge.
inline float SnapToPixel(float v, bool odd) {
  return odd ? __builtin_floorf(v) + 0.5f : __builtin_floorf(v + 0.5f);
}
} // namespace

CTextSceneNode::CTextSceneNode(TNodeId id, const CTextSceneNodeCreateData& createData,
                               const rstl::ncrc_ptr< CTextSceneNodeData >& data)
: CRenderSceneNode(id, createData.mData, data)
, mText(createData.mText.GetElements(), createData.mExtents, createData.mSpacing, createData.mResources,
        createData.mColors, createData.mOutlineSize, createData.mShadowOffset, createData.x28_, createData.mFadeTime,
        createData.mCharsPerSecond, createData.mAgeOffsets, createData.mOptions, createData.mAtlas)
, mFont(static_cast< const TCachedToken< CFont >& >(resolve_font_token(createData.mResources)))
, mTransform(CTransform4f::skIdentity)
, mDrawnTransform(CTransform4f::skIdentity)
, mPixelScale(CTransform4f::skIdentity)
, mTime(0.f)
, mAge(0.f)
, mPageNo(0)
, mNumShownCharacters(0)
, mNumShownQuads(0)
, mState(kS_Start)
, mBoundsChanged(false)
, mTypeWriteChanged(true)
, mPagesChanged(true) {
  TrySetup();
  mPixelScale.Set(0, 0, NGraphicsUtil::NativePixelPerfectScaleX());
  mPixelScale.Set(1, 1, NGraphicsUtil::NativePixelPerfectScaleY());
}

void CTextSceneNode::TrySetup() {
  if (mState == kS_Start || mState == kS_RebuildStart) {
    build_tagged_image_tokens(mText, mImageTextures);
    for (TCachedToken< CGraphicsTextureToken >& texture : mImageTextures) {
      texture.Lock();
    }
    mState = EState(mState + 1);
  }
  if (mState == kS_WaitForImages || mState == kS_RebuildWaitForImages) {
    for (TCachedToken< CGraphicsTextureToken >& texture : mImageTextures) {
      if (!texture.TryToCache()) {
        return;
      }
    }
    mState = kS_BuildMeshes;
  }

  mFont->Lock();
  if (!mFont->TryToCache()) {
    return;
  }
  const CFont* const font = mFont->GetLast();
  TCachedToken< CGraphicsTextureToken > texture =
      resolve_texture_token(mText.mResources, font->GetTextureFontId(mText.mAtlas));
  texture.Lock();
  if (!texture.TryToCache()) {
    return;
  }

  if (mText.mTextMesh.mMaterial.get() == nullptr) {
    NMaterialFont::TFeatureFlags features;
    int outlineSize = 0;
    if (font->IsDistanceField()) {
      features.Set(NMaterialFont::kFF_FSDF, true);
      if (HasOutline(mText)) {
        outlineSize = mText.mOutlineSize;
      }
    }
    if (mText.mOptions.Has(kTO_BlendMode9)) {
      features.Set(NMaterialFont::kFF_FMUL, true);
    }
    if (HasShadow(mText)) {
      mText.mShadowMesh.mMaterial = create_text_material(TMaterialFlags(1), features, outlineSize, texture);
      features.Set(NMaterialFont::kFF_FDEP, true);
    }
    if (HasOutline(mText)) {
      features.Set(NMaterialFont::kFF_FHOL, true);
      if (mText.mOptions.Has(kTO_Outline11)) {
        features.Set(NMaterialFont::kFF_FHIG, true);
      }
    }
    mText.mTextMesh.mMaterial = create_text_material(TMaterialFlags(1), features, outlineSize, texture);
  }

  if (mText.mTextMesh.mMaterial.get() != nullptr &&
      (!HasShadow(mText) || mText.mShadowMesh.mMaterial.get() != nullptr) && mState == kS_BuildMeshes) {
    BuildTextMeshes();
  }
}

CTextSceneNode::~CTextSceneNode() {}

void CTextSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CTextSceneNodeData& data = static_cast< CTextSceneNodeData& >(*mData);
  if (data.mChanges.GetBits() != 0) {
    if (data.mChanges.Has(CTextSceneNodeData::kC_Text)) {
      mText.mElements = data.mText.GetElements();
      mState = kS_RebuildStart;
      data.mChanges.Set(CTextSceneNodeData::kC_Text, false);
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_Options)) {
      mText.mOptions = data.mOptions;
      mState = kS_RebuildStart;
      data.mChanges.Set(CTextSceneNodeData::kC_Options, false);
    }
    // Kept until there is a material for it.
    if (data.mChanges.Has(CTextSceneNodeData::kC_Color)) {
      if (CMaterialInstanceData* const material = mText.mTextMesh.mMaterial.get()) {
        material->BindColorData(NMaterialFont::get_color_id(), data.mDiffuseColor);
        if (CMaterialInstanceData* const shadow = mText.mShadowMesh.mMaterial.get()) {
          shadow->BindColorData(NMaterialFont::get_color_id(), data.mDiffuseColor);
        }
        for (STaggedImage& image : mText.mImages) {
          image.mMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), data.mDiffuseColor);
        }
        data.mChanges.Set(CTextSceneNodeData::kC_Color, false);
      }
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_Age)) {
      mAge = data.mAge;
      data.mChanges.Set(CTextSceneNodeData::kC_Age, false);
      mTypeWriteChanged = true;
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_AgeOffsets)) {
      mText.mAgeOffsets = data.mAgeOffsets;
      data.mChanges.Set(CTextSceneNodeData::kC_AgeOffsets, false);
      mTypeWriteChanged = true;
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_PageNo)) {
      mPageNo = data.mPageNo;
      data.mChanges.Set(CTextSceneNodeData::kC_PageNo, false);
      mTypeWriteChanged = true;
      mPagesChanged = true;
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_TypeWrite)) {
      mText.mFadeTime = data.mFadeTime;
      mText.mCharsPerSecond = data.mCharsPerSecond;
      mText.mSecondsPerChar = 1.f / data.mCharsPerSecond;
      data.mChanges.Set(CTextSceneNodeData::kC_TypeWrite, false);
      mTypeWriteChanged = true;
    }
  }

  if (mBoundsChanged) {
    data.mBounds = GetLocalBounds().GetTransformedAABox(mPixelScale);
    data.mChanges.Set(CTextSceneNodeData::kC_Bounds, true);
    mBoundsChanged = false;
  }
  if (mPagesChanged) {
    if (mState == kS_Ready) {
      data.mNumPages = mText.mTextMesh.mPages.size();
      data.mNumCharacters = mText.mTextMesh.mPages[mPageNo].mNumCharacters;
      mPagesChanged = false;
    } else {
      data.mNumPages = 0;
      data.mNumCharacters = 0;
    }
    data.mChanges.Set(CTextSceneNodeData::kC_NumPages, true);
    data.mChanges.Set(CTextSceneNodeData::kC_NumCharacters, true);
  }

  if (!mText.mOptions.Has(kTO_PixelPerfect)) {
    mTransform = data.mTransform;
    return;
  }
  if (mText.mOptions.Has(kTO_SnapToPixels)) {
    const float scaleX = mPixelScale.Get(0, 0);
    const float scaleY = mPixelScale.Get(1, 1);
    const float x = data.mTransform.Get(0, 3) / scaleX;
    const float y = data.mTransform.Get(1, 3) / scaleY;
    bool oddWidth = false;
    if (mText.mOptions.Has(kTO_AlignCenter)) {
      const CAABox& bounds = GetLocalBounds();
      oddWidth = IsOdd(bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX());
    }
    bool oddHeight = false;
    if (mText.mOptions.Has(kTO_AlignMiddle)) {
      const CAABox& bounds = GetLocalBounds();
      oddHeight = IsOdd(bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY());
    }
    data.mTransform.Set(0, 3, SnapToPixel(x, oddWidth) * scaleX);
    data.mTransform.Set(1, 3, SnapToPixel(y, oddHeight) * scaleY);
  }
  mTransform = data.mTransform * mPixelScale;
}

const CAABox& CTextSceneNode::GetLocalBounds() const {
  if (!IsSafeToRender()) {
    return CAABox::skZeroBox;
  }
  return mText.mBounds.Invalid() ? mText.mTextMesh.mBounds : mText.mBounds;
}

void CTextSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mTime += dt;
  for (STaggedImage& image : mText.mImages) {
    image.mFrame = uint(mTime * mText.xa8_) % uint(image.mFrames.size());
  }
}

void CTextSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  if (mState != kS_Ready) {
    TrySetup();
    if (mState != kS_Ready) {
      return;
    }
    mTypeWriteChanged = true;
  }
  if (mText.mOptions.Has(kTO_FaceCamera)) {
    BuildCameraOrientedTransform(scene, mTransform, mDrawnTransform);
  } else {
    mDrawnTransform = mTransform;
  }
  mWorldBounds = GetLocalBounds().GetTransformedAABox(mDrawnTransform);
  for (STaggedImage& image : mText.mImages) {
    image.mRenderable.SetTransform(mDrawnTransform.WithTranslation(mDrawnTransform * image.mPosition));
  }

  if (mTypeWriteChanged) {
    mNumShownCharacters = 0;
    mFadingAlphas.clear();
    if (!mText.mOptions.Has(kTO_TypeWrite)) {
      mNumShownCharacters = mText.mTextMesh.mPages[mPageNo].mNumCharacters;
    } else {
      float start = 0.f;
      for (int i = 0; i < mText.mTextMesh.mPages[mPageNo].mNumCharacters; ++i) {
        for (const rstl::pair< float, int >& offset : mText.mAgeOffsets) {
          if (offset.second >= i) {
            if (offset.second == i) {
              start = offset.first;
            }
            break;
          }
        }
        const float alpha = __builtin_fminf(__builtin_fmaxf((mAge - start) / mText.mFadeTime, 0.f), 1.f);
        if (alpha == 1.f) {
          ++mNumShownCharacters;
        } else if (alpha > 0.f) {
          rstl::reserve_by_doubling(mFadingAlphas, ulong(long(mFadingAlphas.size()) + 1), 1);
          mFadingAlphas.push_back(alpha);
        } else {
          break;
        }
        start += mText.mSecondsPerChar;
      }
    }
    mNumShownQuads = mNumShownCharacters;
    for (const STaggedImage& image : mText.mImages) {
      if (image.mPage == mPageNo &&
          mNumShownCharacters > uint(image.mCharacter - mText.mTextMesh.mPages[mPageNo].mFirstCharacter)) {
        --mNumShownQuads;
      }
    }
    mTypeWriteChanged = false;
  }
  x31_2_ = true;
}

void CTextSceneNode::BuildCameraOrientedTransform(const CScene& scene, const CTransform4f& xf, CTransform4f& out) {
  const CTransform4f& camera = scene.GetDrawCamera()->GetCameraToWorld();
  if (xf.HasScale()) {
    const float scaleX = (-xf.GetColumn(0)).Magnitude();
    const float scaleZ = xf.GetColumn(2).Magnitude();
    const float scaleY = xf.GetColumn(1).Magnitude();
    out = CTransform4f::FromColumns(-camera.GetColumn(0) * scaleX, camera.GetColumn(1) * scaleY,
                                    camera.GetColumn(2) * -scaleZ, xf.GetTranslation());
  } else {
    out = CTransform4f::FromColumns(-camera.GetColumn(0), camera.GetColumn(1), -camera.GetColumn(2),
                                    xf.GetTranslation());
  }
}

void CTextSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                   const CSceneRenderContext& renderContext, CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (!IsSafeToRender()) {
    return;
  }
  bool visible = false;
  if (mText.mTextMesh.mVertexBuffer) {
    visible = CheckNodePassesQuery(*renderContext.mQuery,
                                   mText.mTextMesh.mBounds.GetTransformedAABox(mDrawnTransform));
  }
  for (const STaggedImage& image : mText.mImages) {
    visible |= CheckNodePassesQuery(*renderContext.mQuery, image.mRenderable);
  }
  if (mText.mShadowMesh.mVertexBuffer) {
    visible |= CheckNodePassesQuery(*renderContext.mQuery,
                                    mText.mShadowMesh.mBounds.GetTransformedAABox(mDrawnTransform));
  }
  x31_2_ = visible;
  if (visible) {
    bins.Sort(kSRS_Sorted).AddSortEntry(SSceneRenderSortEntry(this, 0, 0.f, GetBounds()));
  }
}

bool CTextSceneNode::IsSafeToRender() const {
  return mText.mOptions.Has(kTO_RenderDuringRebuild) ? mState >= kS_Ready : mState == kS_Ready;
}

void CTextSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                            CSceneRenderContext& renderContext,
                                            const SSceneRenderSortEntry& entry) const {
  CRenderSceneNode::RenderDepthSortedEntry(scene, context, renderContext, entry);
  if (!IsSafeToRender()) {
    return;
  }
  context.TransformCache().BindModelToWorld(GetTransform());
  const CScopedCullMode cull(context, kCM_None);
  if (mText.mOptions.Has(kTO_TypeWrite)) {
    RenderTypeWriteText(context, renderContext, *mText.mTextMesh.mMaterial->GetColor(NMaterialFont::get_color_id()));
    return;
  }
  RenderFullTextMesh(mText.mTextMesh, context, renderContext);
  RenderFullTextMesh(mText.mShadowMesh, context, renderContext);
  TMaterialInstanceData_TypedSingle< CMaterialColorData > frame(
      skUnknownMaterialId, TMaterialFlags(), NMaterialSimpleTexture::get_texcoord_anim_data_id(),
      CColor4f(0.f, 0.f, 0.f, 0.f));
  for (const STaggedImage& image : mText.mImages) {
    frame.Data().Color() = CColor4f::FromVector4f(image.mFrames[image.mFrame]);
    image.mRenderable.RenderUnsorted(context, renderContext, &frame);
  }
}

static inline rstl::single_ptr< CMaterialInstanceData > BuildImageMaterial(const STaggedImage& image,
                                                                          const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder
      .AddColor(NMaterialSimpleTexture::get_texcoord_anim_data_id(),
                CColor4f::FromVector4f(image.mFrames[image.mFrame]))
      .AddColor(NMaterialSimpleTexture::get_color_sample_data_id(), color);
  return builder.Finalize(skUnknownMaterialId, TMaterialFlags());
}

static inline void RenderImage(const STaggedImage& image, CGraphicsDeviceContext& context,
                               const CSceneRenderContext& renderContext, const CColor4f& color) {
  const rstl::single_ptr< CMaterialInstanceData > material = BuildImageMaterial(image, color);
  image.mRenderable.RenderUnsorted(context, renderContext, material.get());
}

inline const STaggedImage* CTextSceneNode::FindImage(uint character) const {
  for (const STaggedImage& image : mText.mImages) {
    if (image.mPage == mPageNo &&
        character == uint(image.mCharacter - mText.mTextMesh.mPages[mPageNo].mFirstCharacter)) {
      return &image;
    }
  }
  return nullptr;
}

void CTextSceneNode::RenderTypeWriteText(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                         const CColor4f& color) const {
  const TMaterialInstanceData_TypedSingle< CMaterialColorData > shownColor(
      skUnknownMaterialId, TMaterialFlags(), NMaterialFont::get_color_id(), color);
  bool imageDrawn = false; // which sets a transform of its own
  if (mNumShownCharacters != 0) {
    if (mNumShownQuads != 0) {
      RenderPartialTextMesh(mText.mTextMesh, mPageNo, 0, mNumShownQuads, context, renderContext, &shownColor);
      RenderPartialTextMesh(mText.mShadowMesh, mPageNo, 0, mNumShownQuads, context, renderContext, &shownColor);
    }
    const CColor4f imageColor(1.f, 1.f, 1.f, color.GetAlpha());
    for (const STaggedImage& image : mText.mImages) {
      if (image.mPage == mPageNo &&
          uint(image.mCharacter - mText.mTextMesh.mPages[image.mPage].mFirstCharacter) < mNumShownCharacters) {
        RenderImage(image, context, renderContext, imageColor);
        imageDrawn = true;
      }
    }
  }

  uint quad = mNumShownQuads;
  for (int i = 0; i < mFadingAlphas.size(); ++i) {
    if (const STaggedImage* const image = FindImage(mNumShownCharacters + i)) {
      RenderImage(*image, context, renderContext, CColor4f(1.f, 1.f, 1.f, color.GetAlpha() * mFadingAlphas[i]));
      imageDrawn = true;
      continue;
    }
    if (imageDrawn) {
      context.TransformCache().BindModelToWorld(GetTransform());
    }
    const TMaterialInstanceData_TypedSingle< CMaterialColorData > fadingColor(
        skUnknownMaterialId, TMaterialFlags(), NMaterialFont::get_color_id(),
        CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), mFadingAlphas[i] * color.GetAlpha()));
    RenderPartialTextMesh(mText.mTextMesh, mPageNo, quad, 1, context, renderContext, &fadingColor);
    RenderPartialTextMesh(mText.mShadowMesh, mPageNo, quad, 1, context, renderContext, &fadingColor);
    imageDrawn = false;
    ++quad;
  }
}

void CTextSceneNode::RenderFullTextMesh(const STextMesh& mesh, CGraphicsDeviceContext& context,
                                        const CSceneRenderContext& renderContext) const {
  if (!mesh.mVertexBuffer) {
    return;
  }
  context.BindState(mesh.mState);
  CMaterialInstance material;
  material.Append(renderContext.mMaterialInstance);
  material.Append(mesh.mMaterial.get());
  CMaterialExec::DrawIndexedMesh(context, *mesh.mVertexBuffer, *mesh.mIndexBuffer, material, EPrimitive(3), 0,
                                 mesh.mIndexBuffer->GetIndexCount(), renderContext.mTechnique);
}

void CTextSceneNode::RenderPartialTextMesh(const STextMesh& mesh, uint page, uint firstQuad, uint numQuads,
                                           CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                           const CMaterialInstanceData* data) const {
  if (!mesh.mVertexBuffer || !mesh.mMaterial->IsReady()) {
    return;
  }
  context.BindState(mesh.mState);
  CMaterialInstance material;
  material.Append(data);
  material.Append(renderContext.mMaterialInstance);
  material.Append(mesh.mMaterial.get());
  CMaterialExec::DrawIndexedMesh(context, *mesh.mVertexBuffer, *mesh.mIndexBuffer, material, EPrimitive(3),
                                 mesh.mPages[page].mFirstIndex + firstQuad * skIndicesPerQuad,
                                 numQuads * skIndicesPerQuad, renderContext.mTechnique);
}

const CTransform4f& CTextSceneNode::GetTransform() const {
  return IsSafeToRender() ? mDrawnTransform : CTransform4f::skIdentity;
}

const CAABox& CTextSceneNode::GetBounds() const { return mWorldBounds; }

void CTextSceneNode::BuildTextMeshes() {
  if (create_text_meshes(mText, *mFont)) {
    OnTextMeshesBuilt();
  }
}

void CTextSceneNode::OnTextMeshesBuilt() {
  if (mText.mExtents.GetX() > 0.f && mText.mExtents.GetY() > 0.f) {
    const CAABox bounds = mText.mTextMesh.mBounds;
    const float width = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
    const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
    const float halfDepth = (bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()) * 0.5f;
    const CVector2f half = mText.mExtents * 0.5f;
    const CVector3f center = bounds.GetCenterPoint();
    const float slackX = half.GetX() - width * 0.5f;
    const float slackY = half.GetY() - height * 0.5f;
    float x = center.GetX();
    if (mText.mOptions.Has(kTO_AlignLeft)) {
      x = slackX + center.GetX();
    } else if (mText.mOptions.Has(kTO_AlignRight)) {
      x = center.GetX() - slackX;
    }
    float y = center.GetY();
    if (mText.mOptions.Has(kTO_AlignTop)) {
      y = center.GetY() - slackY;
    } else if (mText.mOptions.Has(kTO_AlignBottom)) {
      y = slackY + center.GetY();
    }
    mText.mBounds = CAABox(CVector3f(x - half.GetX(), y - half.GetY(), center.GetZ() - halfDepth),
                           CVector3f(half.GetX() + x, half.GetY() + y, halfDepth + center.GetZ()));
  } else {
    mText.mBounds = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  }
  mState = kS_Ready;
  mBoundsChanged = true;
}
