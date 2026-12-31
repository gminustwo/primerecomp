#include "Kyoto/Particles/CParticleSceneNode.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CModelParticleDataManager.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Streams/CDataStreamer.hpp"

// Flat particles that are turned in space.

typedef CParticleStaticRenderState TStatic;

static const float kDegreesToRadians = 0.017453292f;

namespace {
// Where the instances go, and what is the same for all of them.
struct SPlanarSquareWriter {
  inline SPlanarSquareWriter()
  : mHasDiffuse(false), mDiffuseIsArray(false), mHasIndirect(false), mSlots(nullptr), mCustomValues(nullptr) {}

  bool mHasDiffuse;
  bool mDiffuseIsArray;
  bool mHasIndirect;
  const SParticleStaticCustomMaterialData* mSlots;
  const SParticleDynamicCustomMaterialData* mCustomValues;
  CDataStreamer mOut;
};
CHECK_SIZEOF(SPlanarSquareWriter, 0x38);
} // namespace

static inline void put_position_and_scale(CDataStreamer& out, const SUVTransform& transform) {
  out.Put(transform.mOffsetX);
  out.Put(transform.mOffsetY);
  out.Put(transform.mScaleX);
  out.Put(transform.mScaleY);
}

static inline const SUVTransform& used(const SUVTransform& transform) {
  return transform.mValid ? transform : SUVTransform::skDefaultInstance;
}

static inline void put_memory(CDataStreamer& out, const void* data, uint size) {
  CBasics::FastMemCopy(out.GetCursor(), data, size);
  out.Skip(size);
}

template < typename TWriter >
void CParticleSceneNode::WritePlanarSquareCustom(TWriter& writer, const SUpdateRenderDataContext& context,
                                                 const SModelParticleRenderData& particle, int index) const {
  const SParticleStaticCustomMaterialData& slots = *writer.mSlots;
  const SParticleDynamicCustomMaterialData& values = *writer.mCustomValues;
  CDataStreamer& out = writer.mOut;
  const float intensity = particle.mIntensity * context.mInverseExposure;
  out.Put(particle.mPosition);
  if (slots.mTextureTransformSlotCount != 0) {
    const uint size = uint(slots.mTextureTransformSlotCount) * uint(sizeof(CVector4f));
    put_memory(out, reinterpret_cast< const uchar* >(values.mTransforms.data()) + size * uint(index), size);
  }
  out.Put(1.f);
  out.Put(1.f);
  out.Put(intensity);
  out.Put(1.f);
  out.Put(particle.mColor);
  out.Put(particle.mTransform);
  if (slots.mInstancingSlotCount != 0) {
    const uint size = uint(slots.mInstancingSlotCount) * uint(sizeof(CVector4f));
    put_memory(out, reinterpret_cast< const uchar* >(values.mParticleVars.data()) + size * uint(index), size);
  }
}

template < typename TWriter >
void CParticleSceneNode::WritePlanarSquare(TWriter& writer, const SUpdateRenderDataContext& context,
                                           const SModelParticleRenderData& particle, int index) const {
  const bool hasDiffuse = mDescription->HasDiffuseTexture();
  const bool hasAlpha = mDescription->HasAlphaTexture();
  const bool erodes = mDescription->GetOpacityErosionAdditionalVariableAddress().mHasId;
  const bool thresholds = mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool indexesColors = mDescription->GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = mDescription->GetOpacityIndexingDescriptionPtr() != nullptr;

  CDataStreamer& out = writer.mOut;
  out.Put(particle.mPosition);
  if (writer.mHasIndirect) {
    out.Put(particle.mIndUV.mMinX);
    out.Put(particle.mIndUV.mMinY);
    out.Put(particle.mIndUV.mMaxX);
    out.Put(particle.mIndUV.mMaxY);
  }
  out.Put(particle.mTransform);
  if (writer.mDiffuseIsArray) {
    out.Put(0.f);
    out.Put(0.f);
    out.Put(0.f);
    out.Put(particle.mUV.mSlice);
  } else if (writer.mHasDiffuse) {
    out.Put(particle.mUV.mMinX);
    out.Put(particle.mUV.mMinY);
    out.Put(particle.mUV.mMaxX);
    out.Put(particle.mUV.mMaxY);
  }
  out.Put(particle.mColor);
  if (hasDiffuse) {
    const SUVTransform& diffuse = used(particle.mDiffuseTransform);
    const SUVTransform& alpha = used(particle.mAlphaTransform);
    const SUVTransform& threshold = used(particle.mThresholdTransform);
    out.Put(diffuse.mRotation * kDegreesToRadians);
    if (hasAlpha) {
      out.Put(alpha.mRotation * kDegreesToRadians);
      if (mDescription->HasAlphaArrayTexture()) {
        out.Put(particle.mAlphaSlice);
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
  out.Put(particle.mIntensity * context.mInverseExposure);
  out.Put(1.f);
  if (erodes) {
    out.Put(particle.mFadeIn);
  } else if (thresholds) {
    out.Put(particle.mFadeIn);
    out.Put(particle.mFadeOut);
  }
  if (indexesColors) {
    const SUVTransform& color = used(particle.mColorTransform);
    out.Put(color.mOffsetX);
    out.Put(color.mScaleX);
    out.Put(particle.mColorRow);
  }
  if (indexesOpacity) {
    const SUVTransform& opacity = used(particle.mOpacityTransform);
    out.Put(opacity.mOffsetX);
    out.Put(opacity.mScaleX);
    out.Put(particle.mOpacityRow);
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

static inline void setup_instancing_components(const CParticleDescription& description,
                                               const SPlanarSquareWriter& writer,
                                               CGraphicsVertexComponentCollector& components) {
  const bool hasDiffuse = description.HasDiffuseTexture();
  const bool hasAlpha = description.HasAlphaTexture();
  const bool erodes = description.GetOpacityErosionAdditionalVariableAddress().mHasId;
  const bool thresholds = description.GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool indexesColors = description.GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = description.GetOpacityIndexingDescriptionPtr() != nullptr;
  components.ReserveComponents(14);
  components.Add(kVC_Position, kVDF_Float3);
  if (writer.mHasIndirect) {
    components.Add(kVC_Tangent, kVDF_Float4);
  }
  components.Add(kVC_TexCoord0, kVDF_Float4); // the transform
  components.Add(kVC_TexCoord1, kVDF_Float4);
  components.Add(kVC_TexCoord2, kVDF_Float4);
  if (writer.mHasDiffuse || writer.mDiffuseIsArray) {
    components.Add(kVC_TexCoord3, kVDF_Float4);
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
  components.Add(kVC_14, description.GetAnimatedThresholdingDescriptionPtr() != nullptr ? kVDF_Float4
                         : erodes                                                      ? kVDF_Float3
                                                                                       : kVDF_Float2);
  if (indexesColors) {
    components.Add(kVC_Color1, kVDF_Float3);
  }
  if (indexesOpacity) {
    components.Add(kVC_22, kVDF_Float3);
  }
}

void CParticleSceneNode::UpdateRenderData_PlanarSquareModel(const SUpdateRenderDataContext& context) {
  typedef NParticleSceneNode::SSortedParticleListItem SItem;
  typedef void (CParticleSceneNode::*TWrite)(SPlanarSquareWriter&, const SUpdateRenderDataContext&,
                                             const SModelParticleRenderData&, int) const;

  const CParticleStaticRenderState& state = GetStaticState();
  SPlanarSquareWriter writer;
  writer.mHasDiffuse = state.GetDiffuseTexture().valid();
  writer.mDiffuseIsArray = writer.mHasDiffuse && state.GetFlags().Has(TStatic::kF_DiffuseTextureIsArray);
  writer.mHasIndirect = state.GetFlags().Has(TStatic::kF_HasAlphaTexture);
  if (state.HasCustomMaterial()) {
    writer.mSlots = state.GetCustomMaterialData();
    writer.mCustomValues = mState->mCustomMaterial.get();
  }

  const auto& models = mState->GetModels();
  int count = models.size();
  if (count == 0) {
    return;
  }
  if (mVertexInputMapping == -1) {
    CGraphicsVertexComponentCollector components(0);
    if (GetStaticState().HasCustomMaterial()) {
      SetupInstancingComponents_PlanarSquareModelCustom(components);
    } else {
      setup_instancing_components(*mDescription, writer, components);
    }
    if (!GenerateInstanceBuffer(rstl::move(components), uint(int(short(mState->mMaxParticles))))) {
      return;
    }
  }

  // What has to be sorted; the memory of many doesn't come from the stack.
  const int mode = mDescription->GetSortMode();
  SItem* items = nullptr;
  rstl::single_ptr< SItem > ownItems;
  if (mode != NParticle::kSM_None && mode != NParticle::kSM_ParticleOrder) {
    if (count <= 128) {
      items = static_cast< SItem* >(__builtin_alloca(long(count) * sizeof(SItem)));
    } else {
      ownItems.reset(static_cast< SItem* >(CMemory::Alloc(uint(count) * sizeof(SItem), IAllocator::kHI_None,
                                                          IAllocator::kSC_Default, 8, "NA",
                                                          "NParticleSceneNode::SSortedParticleListItem")));
      items = ownItems.get();
    }
    CVector3f direction; // only for sorting by depth
    if (mode == NParticle::kSM_Depth) {
      if (!state.GetFlags().Has(TStatic::kF_Unknown5)) {
        const CTransform4f& camera = context.mScene.GetDrawCamera()->GetCameraToWorld();
        const CTransform4f xf = mState->GetCoords().BuildTransform();
        CTransform4f worldToView;
        CTransform4f::GetInverse(&worldToView, camera);
        const CTransform4f toView = worldToView * xf;
        direction = CVector3f(toView.Get(2, 0), toView.Get(2, 1), toView.Get(2, 2));
      } else {
        direction = mState->mGlobalOffset;
      }
    }
    count = NParticleSceneNode::sort_model_particles(items, models, direction, NParticle::ESortMode(mode));
  }

  const uint size = mInstanceStride * uint(count);
  const NParticleGfxMem::CScopedAlloc memory(context.mContext, &mVertices, size, 8);
  int written = 0;
  if (memory.GetData() != nullptr) {
    writer.mOut.Reset(memory.GetData(), size);
    const TWrite write = GetStaticState().HasCustomMaterial()
                             ? &CParticleSceneNode::WritePlanarSquareCustom< SPlanarSquareWriter >
                             : &CParticleSceneNode::WritePlanarSquare< SPlanarSquareWriter >;
    const auto writeParticle = [&](int index) __attribute__((always_inline)) {
      const SModelParticleRenderData& particle = models[index];
      if (particle.mColor.GetAlpha() > 0.f) {
        (this->*write)(writer, context, particle, index);
        ++written;
      }
    };
    if (items != nullptr) {
      for (int i = 0; i < count; ++i) {
        writeParticle(items[i].mIndex);
      }
    } else if (mDescription->GetSortMode() == NParticle::kSM_ParticleOrder) {
      const CParticleDynamicRenderState& current = *mState;
      for (int i = 0; i < count; ++i) {
        writeParticle(current.mOrder[i]);
      }
    } else {
      for (int i = 0; i < count; ++i) {
        writeParticle(i);
      }
    }
  }
  mDrawCount = written;
}

void CParticleSceneNode::SetupInstancingComponents_PlanarSquareModelCustom(
    CGraphicsVertexComponentCollector& components) {
  const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
  components.ReserveComponents(slots.mTextureTransformSlotCount + slots.mInstancingSlotCount + 6);
  components.Add(kVC_Position, kVDF_Float3);
  for (uint i = 0; i < uint(slots.mTextureTransformSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_TexCoord0 + i), kVDF_Float4);
  }
  components.Add(kVC_14, kVDF_Float4);
  components.Add(kVC_Color1, kVDF_34);
  components.Add(kVC_16, kVDF_Float4); // the transform
  components.Add(kVC_17, kVDF_Float4);
  components.Add(kVC_18, kVDF_Float4);
  for (uint i = 0; i < uint(slots.mInstancingSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_25 + i), kVDF_Float4);
  }
}
