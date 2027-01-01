#include "Kyoto/Particles/CParticleSceneNode.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CCoordsExt.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CModelParticleDataManager.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Streams/CDataStreamer.hpp"
#include "rstl/algorithm.hpp"

typedef CParticleStaticRenderState TStatic;
typedef SSpriteParticleRenderData::SFade SFade;

static const float kDegreesToRadians = 0.017453292f;

namespace {
// Where the instances go, and what is the same for all of them.
struct SSpriteWriter {
  inline SSpriteWriter()
  : mHasDiffuse(false)
  , mDiffuseIsArray(false)
  , mIsTurned(false)
  , mHasOffset(false)
  , mHasIndirect(false)
  , mData(nullptr)
  , mSlots(nullptr)
  , mCustomValues(nullptr)
  , mUV(nullptr)
  , mIndUV(nullptr) {}

  bool mHasDiffuse;
  bool mDiffuseIsArray;
  bool mIsTurned;
  bool mHasOffset;
  bool mHasIndirect;
  const SSpriteParticleRenderData* mData;
  const SParticleStaticCustomMaterialData* mSlots;
  const SParticleDynamicCustomMaterialData* mCustomValues;
  const float* mUV; // of the particle that is written next
  const float* mIndUV;
  CDataStreamer mOut;
};
} // namespace

// Each particle's value, or the one for all.
template < typename TValues, typename T >
static inline const T& value_of(const TValues& values, int index, const T& common) {
  return int(values.size()) > 0 ? values[index] : common;
}

static inline void put_position_and_scale(CDataStreamer& out, const SUVTransform& transform) {
  out.Put(transform.mOffsetX);
  out.Put(transform.mOffsetY);
  out.Put(transform.mScaleX);
  out.Put(transform.mScaleY);
}

template < typename TWriter >
void CParticleSceneNode::WriteSpriteCustom(const NParticle::CParticle& particle, TWriter& writer, int index,
                                           const SUpdateRenderDataContext& context) const {
  const CGenDescription& description = *GetParticleGenDesc();
  const SSpriteParticleRenderData& data = *writer.mData;
  const SParticleStaticCustomMaterialData& slots = *writer.mSlots;
  const SParticleDynamicCustomMaterialData& values = *writer.mCustomValues;
  const float intensity =
      (data.mIntensities.size() == 0 ? data.mIntensity : data.mIntensities[index]) * context.mInverseExposure;
  const float rotation = writer.mIsTurned ? particle.mLineWidthOrRota * kDegreesToRadians : 0.f;

  writer.mOut.Put(particle.mPos);
  if (slots.mTextureTransformSlotCount != 0) {
    const uint size = uint(slots.mTextureTransformSlotCount) * 16;
    CBasics::FastMemCopy(writer.mOut.GetCursor(),
                         reinterpret_cast< const uchar* >(values.mTransforms.data()) + size * uint(index), size);
    writer.mOut.Skip(size);
  }
  writer.mOut.Put(particle.mLineLengthOrSize);
  writer.mOut.Put(particle.mSecondarySize);
  writer.mOut.Put(intensity);
  writer.mOut.Put(1.f);
  const CVector3f& offset = data.mOffsets.size() == 0 ? data.mOffset : data.mOffsets[index];
  writer.mOut.Put(description.mParticle.mSprite.x30_.mHasId ? offset : particle.mVel);
  writer.mOut.Put(rotation);
  writer.mOut.Put(particle.mColor);
  if (slots.mInstancingSlotCount != 0) {
    const uint size = uint(slots.mInstancingSlotCount) * 16;
    CBasics::FastMemCopy(writer.mOut.GetCursor(),
                         reinterpret_cast< const uchar* >(values.mParticleVars.data()) + size * uint(index), size);
    writer.mOut.Skip(size);
  }
}

template < typename TWriter >
void CParticleSceneNode::WriteSprite(const NParticle::CParticle& particle, TWriter& writer, int index,
                                     const SUpdateRenderDataContext& context) const {
  const CGenDescription& description = *GetParticleGenDesc();
  const SSpriteParticleRenderData& data = *writer.mData;
  const SUVTransform& diffuse = value_of(data.mDiffuseTransforms, index, SUVTransform::skDefaultInstance);
  const SUVTransform& alpha = value_of(data.mAlphaTransforms, index, SUVTransform::skDefaultInstance);
  const SUVTransform& threshold = value_of(data.mThresholdTransforms, index, SUVTransform::skDefaultInstance);
  const SUVTransform& color = value_of(data.mColorTransforms, index, SUVTransform::skDefaultInstance);
  const SUVTransform& opacity = value_of(data.mOpacityTransforms, index, SUVTransform::skDefaultInstance);
  const CVector3f& offset = value_of(data.mOffsets, index, data.mOffset);
  const float intensity = value_of(data.mIntensities, index, data.mIntensity) * context.mInverseExposure;
  const float alphaSlice = value_of(data.mAlphaSlices, index, data.mAlphaSlice);
  const SFade& fade = value_of(data.mFades, index, reinterpret_cast< const SFade& >(mState->mFadeIn));
  const float colorRow = value_of(data.mColorRows, index, mState->mColorRow);
  const float opacityRow = value_of(data.mOpacityRows, index, mState->mOpacityRow);

  const bool hasDiffuse = description.HasDiffuseTexture();
  const bool hasAlpha = mDescription->HasAlphaTexture();
  const bool erodes = mDescription->GetOpacityErosionAdditionalVariableAddress().mHasId;
  const bool thresholds = mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool indexesColors = mDescription->GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = mDescription->GetOpacityIndexingDescriptionPtr() != nullptr;

  CDataStreamer& out = writer.mOut;
  const float rotation = writer.mIsTurned ? particle.mLineWidthOrRota * kDegreesToRadians : 0.f;
  out.Put(particle.mPos);
  if (writer.mHasIndirect) {
    out.Put(writer.mIndUV[0]);
    out.Put(writer.mIndUV[1]);
    out.Put(writer.mIndUV[2]);
    out.Put(writer.mIndUV[3]);
  }
  const float slice = writer.mDiffuseIsArray ? writer.mUV[4] : 0.f;
  out.Put(particle.mLineLengthOrSize);
  out.Put(particle.mSecondarySize);
  out.Put(rotation);
  out.Put(slice);
  if (writer.mHasOffset) {
    out.Put(description.mParticle.mSprite.x30_.mHasId ? offset : particle.mVel);
    out.Put(0.f);
  }
  if (writer.mHasDiffuse && !writer.mDiffuseIsArray) {
    out.Put(writer.mUV[0]);
    out.Put(writer.mUV[1]);
    out.Put(writer.mUV[2]);
    out.Put(writer.mUV[3]);
  }
  out.Put(particle.mColor);
  if (hasDiffuse) {
    out.Put(diffuse.mRotation * kDegreesToRadians);
    if (hasAlpha) {
      out.Put(alpha.mRotation * kDegreesToRadians);
      if (mDescription->HasAlphaArrayTexture()) {
        out.Put(alphaSlice);
      }
    }
    if (thresholds) {
      out.Put(threshold.mRotation * kDegreesToRadians);
    }
    put_position_and_scale(out, diffuse);
    if (hasAlpha) {
      put_position_and_scale(out, alpha);
    }
    if (thresholds) {
      put_position_and_scale(out, threshold);
    }
  }
  out.Put(intensity);
  out.Put(1.f);
  if (erodes) {
    out.Put(fade.mFadeIn);
  } else if (thresholds) {
    out.Put(fade.mFadeIn);
    out.Put(fade.mFadeOut);
  }
  if (indexesColors) {
    out.Put(color.mOffsetX);
    out.Put(color.mScaleX);
    out.Put(colorRow);
  }
  if (indexesOpacity) {
    out.Put(opacity.mOffsetX);
    out.Put(opacity.mScaleX);
    out.Put(opacityRow);
  }
}

// So many numbers in one component.
static inline EVertexDataFormat float_format(int count) {
  switch (count) {
  default:
    return kVDF_15;
  case 1:
    return kVDF_Float2;
  case 2:
    return kVDF_Float3;
  case 3:
    return kVDF_Float4;
  }
}

static inline void setup_instancing_components(const CParticleDescription& description, const SSpriteWriter& writer,
                                               CGraphicsVertexComponentCollector& components) {
  const bool hasDiffuse = description.HasDiffuseTexture();
  const bool hasAlpha = description.HasAlphaTexture();
  const bool erodes = description.GetOpacityErosionAdditionalVariableAddress().mHasId;
  const bool thresholds = description.GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool indexesColors = description.GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = description.GetOpacityIndexingDescriptionPtr() != nullptr;
  components.ReserveComponents(13);
  components.Add(kVC_Position, kVDF_Float3);
  if (writer.mHasIndirect) {
    components.Add(kVC_Tangent, kVDF_Float4);
  }
  components.Add(kVC_TexCoord0, kVDF_Float4);
  int next = kVC_TexCoord1;
  if (writer.mHasOffset) {
    components.Add(kVC_TexCoord1, kVDF_Float4);
    next = kVC_TexCoord2;
  }
  if (writer.mHasDiffuse && !writer.mDiffuseIsArray) {
    components.Add(EVertexComponent(next), kVDF_Float4);
  }
  components.Add(kVC_Color0, kVDF_34);
  if (hasDiffuse) {
    int rotations = description.HasAlphaArrayTexture() ? 2 : hasAlpha ? 1 : 0;
    if (thresholds) {
      ++rotations;
    }
    components.Add(kVC_10, float_format(rotations));
    components.Add(kVC_11, kVDF_Float4);
    if (hasAlpha) {
      components.Add(kVC_12, kVDF_Float4);
    }
    if (thresholds) {
      components.Add(kVC_13, kVDF_Float4);
    }
  }
  components.Add(kVC_14, thresholds ? kVDF_Float4 : erodes ? kVDF_Float3 : kVDF_Float2);
  if (indexesColors) {
    components.Add(kVC_Color1, kVDF_Float3);
  }
  if (indexesOpacity) {
    components.Add(kVC_22, kVDF_Float3);
  }
}

static inline const float* next_uv(const float* uv, int stride) { return uv != nullptr ? uv + stride : nullptr; }

void CParticleSceneNode::UpdateRenderData_Sprite(const SUpdateRenderDataContext& context) {
  typedef NParticleSceneNode::SSortedParticleListItem SItem;
  typedef void (CParticleSceneNode::*TWrite)(const NParticle::CParticle&, SSpriteWriter&, int,
                                             const SUpdateRenderDataContext&) const;

  const SSpriteParticleRenderData* const data = mState->mSprites.get();
  if (data == nullptr) {
    return;
  }
  const CParticleStaticRenderState& state = GetStaticState();
  SSpriteWriter writer;
  writer.mHasDiffuse = state.GetDiffuseTexture().valid();
  writer.mDiffuseIsArray = writer.mHasDiffuse && state.GetFlags().Has(TStatic::kF_DiffuseTextureIsArray);
  writer.mIsTurned = state.GetFlags().Has(TStatic::kF_Unknown1);
  writer.mHasOffset = state.GetFlags().Has(TStatic::kF_RotatesOrStretches);
  writer.mHasIndirect = state.GetFlags().Has(TStatic::kF_HasAlphaTexture);
  writer.mData = data;
  if (state.HasCustomMaterial()) {
    writer.mSlots = state.GetCustomMaterialData();
    writer.mCustomValues = mState->mCustomMaterial.get();
  }

  const int count = data->mCount;
  if (mVertexInputMapping == -1) {
    CGraphicsVertexComponentCollector components(0);
    if (GetStaticState().HasCustomMaterial()) {
      SetupInstancingComponents_SpriteCustom(components);
    } else {
      setup_instancing_components(*mDescription, writer, components);
    }
    int instances = short(mState->mMaxParticles);
    const CGenDescription::SSpritePrim& sprite = GetParticleGenDesc()->mParticle.mSprite;
    if (sprite.x34_2_) {
      instances *= static_cast< signed char >(sprite.x35_);
    }
    if (!GenerateInstanceBuffer(rstl::move(components), uint(instances))) {
      return;
    }
  }

  // What has to be sorted; the memory of many doesn't come from the stack.
  const int mode = mDescription->GetSortMode();
  bool sortsByDepth = false;
  SItem* items = nullptr;
  rstl::single_ptr< SItem > ownItems;
  if (mode != NParticle::kSM_None && mode != NParticle::kSM_ParticleOrder) {
    if (mode == NParticle::kSM_Depth) {
      sortsByDepth = !state.GetFlags().Has(TStatic::kF_Unknown5);
    }
    if (count <= 128) {
      items = static_cast< SItem* >(__builtin_alloca(long(count) * sizeof(SItem)));
    } else {
      ownItems.reset(static_cast< SItem* >(CMemory::Alloc(uint(count) * sizeof(SItem), IAllocator::kHI_None,
                                                          IAllocator::kSC_Default, 8, "NA",
                                                          "NParticleSceneNode::SSortedParticleListItem")));
      items = ownItems.get();
    }
  }

  const CTransform4f& viewToWorld = context.mContext.TransformCache().GetRetroViewToWorld();
  const CParticleDynamicRenderState& dynamicState = *mState;
  const CCoords& coords = dynamicState.GetCoords();
  const TStatic::TFlags flags = state.GetFlags();
  CTransform4f xf;
  CTransform4f inverseXf;
  CVector3f localEye;
  rstl::optional_object< CTransform4f > toView;
  if (flags.Has(TStatic::kF_RotatesOrStretches)) {
    localEye = static_cast< const CCoordsExt& >(coords).TransformInv(viewToWorld.GetTranslation());
    xf = coords.BuildTransform();
    if (sortsByDepth) {
      CTransform4f worldToView;
      CTransform4f::GetInverse(&worldToView, viewToWorld);
      toView = worldToView * xf;
    }
  } else {
    const float scaleX = dynamicState.mScale.GetX() * dynamicState.mEmitterScale.GetX();
    const float scaleY = dynamicState.mScale.GetY() * dynamicState.mEmitterScale.GetY();
    const float scaleZ = dynamicState.mScale.GetZ() * dynamicState.mEmitterScale.GetZ();
    const double sum = scaleX + scaleY + scaleZ;
    const float scale = __builtin_fabs(sum - 3.0) < CParticleValues::skAvgScaleTotalIdentityThreshold
                            ? 1.f
                            : float(sum * 0.3333333333333333);
    xf = viewToWorld.GetRotation() * CGraphicsMath::GetRetroToGfxSpaceTransform();
    const CQuaternion& rotation = coords.GetRotation();
    xf = CQuaternion(rotation.GetScalar(), -rotation.AxisX(), -rotation.AxisY(), -rotation.AxisZ()).BuildTransform4f() *
         xf;
    if (__builtin_fabsf(scaleX - scaleY) < 1e-5f && __builtin_fabsf(scaleX - scaleZ) < 1e-5f) {
      CTransform4f::GetInverse(&inverseXf, xf);
    } else {
      CTransform4f::GetInverse(&inverseXf, CTransform4f::Scale(scale) *
                                               CTransform4f::Scale(scaleX, scaleY, scaleZ).GetInverse() * xf);
    }
    xf.ScaleBy(scale);
    xf = rotation.BuildTransform4f(coords.GetTranslation()) * xf;
    if (sortsByDepth) {
      CTransform4f worldToView;
      CTransform4f::GetInverse(&worldToView, viewToWorld);
      toView = worldToView * coords.BuildTransform();
    }
  }

  const CGenDescription::SSpritePrim& sprite = GetParticleGenDesc()->mParticle.mSprite;
  CGraphicsDeviceContext& graphics = context.mContext;
  const int order = mDescription->GetSortMode();
  const TWrite write = GetStaticState().HasCustomMaterial() ? &CParticleSceneNode::WriteSpriteCustom< SSpriteWriter >
                                                            : &CParticleSceneNode::WriteSprite< SSpriteWriter >;
  // Answers how many instances it was. A particle that leaves a trail is drawn several times on its way.
  const auto writeParticle = [&](const NParticle::CParticle& particle, int index) __attribute__((always_inline)) {
    if (!sprite.x34_2_) {
      (this->*write)(particle, writer, index, context);
      return 1;
    }
    const float part = 1.f / float(int(static_cast< signed char >(sprite.x35_)));
    const CVector3f position = particle.mPos;
    const CVector3f previous = particle.mPrevPos;
    NParticle::CParticle moved = particle;
    moved.mColor.SetAlpha(part * particle.mColor.GetAlpha());
    const float stepX = part * (position.GetX() - previous.GetX());
    const float stepY = part * (position.GetY() - previous.GetY());
    const float stepZ = part * (position.GetZ() - previous.GetZ());
    int i = 0;
    for (; i < static_cast< signed char >(sprite.x35_); ++i) {
      moved.mPos = CVector3f(stepX + moved.mPos.GetX(), stepY + moved.mPos.GetY(), stepZ + moved.mPos.GetZ());
      (this->*write)(particle, writer, index, context); // the game doesn't hand the moved one over
    }
    return i;
  };
  const auto instancesSize = [&](int particles) {
    uint size = mInstanceStride * uint(particles);
    if (sprite.x34_2_) {
      size *= uint(int(static_cast< signed char >(sprite.x35_)));
    }
    return size;
  };

  if (items == nullptr) {
    const int uvStride = data->mUVStrides[0];
    const int indUVStride = data->mUVStrides[1];
    const float* uv = data->mUVs[0];
    const float* indUV = data->mUVs[1];
    const uint size = instancesSize(count);
    const NParticleGfxMem::CScopedAlloc memory(graphics, &mVertices, size, 8);
    if (memory.GetData() == nullptr) {
      mDrawCount = 0;
    } else {
      writer.mOut.Reset(memory.GetData(), size);
      int written = 0;
      const NParticle::CParticle* const particles = data->mParticles;
      const CParticleDynamicRenderState& current = *mState;
      for (int i = 0; i < count; ++i) {
        int index = i;
        if (order == NParticle::kSM_ParticleOrder) {
          index = current.mOrder[i];
          uv = uv != nullptr ? data->mUVs[0] + index * uvStride : nullptr;
          indUV = indUV != nullptr ? data->mUVs[1] + index * indUVStride : nullptr;
        }
        if (particles[index].mColor.GetAlpha() > 0.f) {
          writer.mUV = uv;
          writer.mIndUV = indUV;
          written += writeParticle(particles[index], index);
        }
        uv = next_uv(uv, uvStride);
        indUV = next_uv(indUV, indUVStride);
      }
      mDrawCount = written;
    }
  } else {
    const CVector3f direction =
        toView.valid() ? CVector3f(toView->Get(2, 0), toView->Get(2, 1), toView->Get(2, 2)) : mState->mGlobalOffset;
    const int sorted = data->mCount;
    const float* uv = data->mUVs[0];
    const float* indUV = data->mUVs[1];
    for (int i = 0; i < sorted; ++i) {
      const NParticle::CParticle& particle = data->mParticles[i];
      SItem& item = items[i];
      item.mDepth = direction.GetX() * particle.mPos.GetX() + direction.GetY() * particle.mPos.GetY() +
                    direction.GetZ() * particle.mPos.GetZ();
      item.mStartTime = particle.mStartTime;
      item.mIndex = i;
      item.mUV = uv;
      item.mIndUV = indUV;
      uv = next_uv(uv, data->mUVStrides[0]);
      indUV = next_uv(indUV, data->mUVStrides[1]);
    }
    switch (order) {
    case NParticle::kSM_Depth:
      rstl::sort(items, items + sorted, SItem::CDepthPredicate());
      break;
    case NParticle::kSM_Older:
      rstl::sort(items, items + sorted, SItem::COlderLifetimePredicate());
      break;
    case NParticle::kSM_Younger:
      rstl::sort(items, items + sorted, SItem::CYoungerLifetimePredicate());
      break;
    default:
      break;
    }
    const uint size = instancesSize(sorted);
    const NParticleGfxMem::CScopedAlloc memory(graphics, &mVertices, size, 8);
    if (memory.GetData() == nullptr) {
      mDrawCount = 0;
    } else {
      writer.mOut.Reset(memory.GetData(), size);
      int written = 0;
      const NParticle::CParticle* const particles = data->mParticles;
      for (int i = 0; i < sorted; ++i) {
        const int index = items[i].mIndex;
        const NParticle::CParticle& particle = particles[index];
        if (particle.mColor.GetAlpha() > 0.f) {
          writer.mUV = items[i].mUV;
          writer.mIndUV = items[i].mIndUV;
          written += writeParticle(particle, index);
        }
      }
      mDrawCount = written;
    }
  }

  mTransform = xf;
  if (flags.Has(TStatic::kF_RotatesOrStretches)) {
    if (mColorValue != nullptr) {
      *mColorValue = CColor4f::FromVector3f(localEye, 0.f);
    }
  } else if (mTransformValue != nullptr) {
    *mTransformValue = CMatrix4f(inverseXf);
  }
}

void CParticleSceneNode::SetupInstancingComponents_SpriteCustom(CGraphicsVertexComponentCollector& components) const {
  const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
  components.ReserveComponents(slots.mTextureTransformSlotCount + slots.mInstancingSlotCount + 4);
  components.Add(kVC_Position, kVDF_Float3);
  for (uint i = 0; i < uint(slots.mTextureTransformSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_TexCoord0 + i), kVDF_Float4);
  }
  components.Add(kVC_14, kVDF_Float4);
  components.Add(kVC_20, kVDF_Float4);
  components.Add(kVC_Color1, kVDF_34);
  for (uint i = 0; i < uint(slots.mInstancingSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_25 + i), kVDF_Float4);
  }
}
