#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/vector_pooled_pod.hpp"
#include "Kyoto/Alloc/vector_reserved_pooled_pod.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/SElectric2RenderData.hpp"
#include "Kyoto/Particles/SSpriteParticleRenderData.hpp"
#include "Kyoto/Particles/SSwooshParticleRenderData.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCustomMaterialDataDescription;
class CGenDescription;
class CTextureTransformCustomMaterialDataDescription;
class ISceneNode;
namespace NEvaluator {
class CVarContext;
}

// The names of the members of these are guesses.

// How one particle that is a model or a turned picture is drawn. The struct's name is a guess, too.
struct SModelParticleRenderData {
  SModelParticleRenderData();

  CVector3f mPosition;
  float mModelLifetime; // from 0 to 1; only of models
  CColor4f16 mColor;
  float mIntensity;
  float mAlphaSlice;
  float mFadeIn; // of the thresholding; the next two, too
  float mFadeOut;
  float mColorRow;
  float mOpacityRow;
  int mStartTime;
  CTransform4f mTransform;
  int mModel;
  SUVElementSet mUV;
  SUVElementSet mIndUV;
  SUVTransform mDiffuseTransform;
  SUVTransform mAlphaTransform;
  SUVTransform mThresholdTransform;
  SUVTransform mColorTransform;
  SUVTransform mOpacityTransform;
};
CHECK_SIZEOF(SModelParticleRenderData, 0x108);

// What custom materials get, which may change while the effect runs.
struct SParticleDynamicCustomMaterialData {
  SParticleDynamicCustomMaterialData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  void Update(NEvaluator::CVarContext& ctx, int count, float* vars, const CCustomMaterialDataDescription* system,
              const CCustomMaterialDataDescription* particle,
              const CTextureTransformCustomMaterialDataDescription* transforms);
  void Update_Electric2(NEvaluator::CVarContext& ctx, const uint* bolts, int boltCount, int nodeCount, float* boltVars,
                        float* nodeVars, uint nodeVarCount, const CCustomMaterialDataDescription* system,
                        const CCustomMaterialDataDescription* particle,
                        const CTextureTransformCustomMaterialDataDescription* transforms);

  inline void Clear() {
    mTransforms.clear();
    mParticleVars.clear();
    mSystemVars.reset();
  }

  void UpdateCustomMaterialVariables_System(const NEvaluator::CVarContext& ctx,
                                            const CCustomMaterialDataDescription* description);
  void UpdateCustomMaterialVariables_TextureTransform(NEvaluator::CVarContext& ctx, const uint* indices, int count,
                                                      float* vars,
                                                      const CTextureTransformCustomMaterialDataDescription* description);

  vector_pooled_pod< float, IAllocator::ECategory(15) > mTransforms; // four floats a piece
  vector_pooled_pod< float, IAllocator::ECategory(15) > mParticleVars;
  rstl::single_ptr< CMaterialInstanceData > mSystemVars;
};
CHECK_SIZEOF(SParticleDynamicCustomMaterialData, 0x28);

// What a scene node needs to draw an effect: made by the effect, kept until nobody draws it anymore.
class CParticleDynamicRenderState {
public:
  CParticleDynamicRenderState();
  ~CParticleDynamicRenderState();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  static inline void intrusive_add_ref(CParticleDynamicRenderState* state) {
    __atomic_add_fetch(&state->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(CParticleDynamicRenderState* state);

  // The game inlines these; the names are guesses.
  inline void SetTransforms(const CParticleGen& system) {
    const CParticleDescription& description = **system.mDescription;
    mScale = system.GetVar< CVector3f >(description.mSystemScaleVar);
    mTranslation = system.GetVar< CVector3f >(description.mSystemTranslationVar);
    mRotation = system.GetVar< CQuaternion >(description.mSystemRotationVar);
    mInverseScale = CVector3f(FastReciprocalF(mScale.GetX()), FastReciprocalF(mScale.GetY()),
                              FastReciprocalF(mScale.GetZ()));
    mEmitterRotation = system.GetVar< CQuaternion >(description.mEmitterRotationVar);
    mEmitterScale = CVector3f::skOneVector;
    mEmitterTranslation = system.GetVar< CVector3f >(description.mEmitterTranslationVar);
  }
  // What all particles have in common of the erosion, the thresholding and the gradients.
  inline void SetSystemValues(const CParticleDescription& description, const NEvaluator::CVarContext& ctx) {
    if (description.GetOpacityErosionAdditionalVariableAddress().mHasId &&
        description.GetOpacityErosionAdditionalVariableAddress().mContext == NEvaluator::kVC_System) {
      mFadeIn = ctx.Var< float >(description.GetOpacityErosionAdditionalVariableAddress());
    }
    if (description.GetAnimatedThresholdingDescriptionPtr() != nullptr) {
      if (description.GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress().mContext ==
          NEvaluator::kVC_System) {
        mFadeIn = ctx.Var< float >(
            description.GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress());
      }
      if (description.GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress().mContext ==
          NEvaluator::kVC_System) {
        mFadeOut = ctx.Var< float >(
            description.GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress());
      }
      mSoftness = ctx.Var< float >(description.GetAnimatedThresholdingSoftnessAdditionalVariableAddress());
    }
    if (description.GetColorIndexingDescriptionPtr() != nullptr &&
        description.GetColorGradientRowValueAdditionalVariableAddress().mContext == NEvaluator::kVC_System) {
      mColorRow = ctx.Var< float >(description.GetColorGradientRowValueAdditionalVariableAddress());
    }
    if (description.GetOpacityIndexingDescriptionPtr() != nullptr &&
        description.GetOpacityGradientRowValueAdditionalVariableAddress().mContext == NEvaluator::kVC_System) {
      mOpacityRow = ctx.Var< float >(description.GetOpacityGradientRowValueAdditionalVariableAddress());
    }
  }

  // The game may well have these as members.
  inline const CCoords& GetCoords() const { return reinterpret_cast< const CCoords& >(mRotation); }
  inline const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >&
  GetModels() const {
    return reinterpret_cast<
        const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >& >(mModels);
  }

  int mRefCount;
  void* x8_; // not set by the constructor
  rstl::vector< short > mOrder; // the particles, as they are sorted
  rstl::single_ptr< SSpriteParticleRenderData > mSprites;
  TParticlePooledPtr< SModelParticleRenderData > mModels;
  int mModelCount;
  int mModelCapacity;
  rstl::single_ptr< SSwooshParticleRenderData > mSwoosh;
  rstl::single_ptr< SElectric2RenderData > mElectric2;
  rstl::single_ptr< SParticleDynamicCustomMaterialData > mCustomMaterial;
  CQuaternion mRotation;
  CVector3f mScale;
  CVector3f mTranslation;
  CVector3f mInverseScale;
  CQuaternion mEmitterRotation;
  CVector3f mEmitterScale;
  CVector3f mEmitterTranslation;
  CVector3f mGlobalOffset;
  CAABox mBounds;
  float mUpdateTimeOffset;
  float mOpacity;
  float xd8_;
  float xdc_;
  float mFadeIn; // of the thresholding, or the erosion of the opacity
  float mFadeOut;
  float mSoftness;
  float mColorRow;
  float mOpacityRow;
  ushort mMaxParticles;
};
CHECK_SIZEOF(CParticleDynamicRenderState, 0xf8);
CHECK_OFFSETOF(CParticleDynamicRenderState, mOrder, 0x10);
CHECK_OFFSETOF(CParticleDynamicRenderState, mRotation, 0x50);
CHECK_OFFSETOF(CParticleDynamicRenderState, mBounds, 0xb8);
CHECK_OFFSETOF(CParticleDynamicRenderState, mMaxParticles, 0xf4);
