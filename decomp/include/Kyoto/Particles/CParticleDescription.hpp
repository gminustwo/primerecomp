#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAddVarSystem;
class CAnimatedThresholdingDescription;
class CBuildContext;
class CCustomMaterialDataDescription;
class CGradientIndexingDescription;
class CObjectId;
class CParticleStaticRenderState;
class CParticleSystemAudioEventsDescription;
class CParticleVariablesDescription;
class CTextureTransformCustomMaterialDataDescription;
class CToken;

namespace NParticle {
enum EParticleTypes { // the names are guesses
  kPT_Element = 0,
  kPT_Swoosh = 1,
  kPT_Electric = 2,
  kPT_Electric2 = 3,
  kPT_Transform = 6
};
enum ESortMode : int;
enum EPrimitiveType { // the names are guesses
  kPrT_None = 0,
  kPrT_Sprite = 1,
  kPrT_Transformed = 2, // flat ones turned in space
  kPrT_Model = 3,
  kPrT_Light = 4,
  kPrT_Unknown5 = 5
};
enum EBlendMode : uchar { kBM_Unknown0 = 0, kBM_Unknown3 = 3 };
enum ETransformMode : uchar { // the names are guesses
  kTM_Identity = 0,
  kTM_SystemAndEmitter = 1,
  kTM_EmitterOnly = 2,
  kTM_SystemOnly = 3,
  kTM_Movers = 4,
  kTM_Separate = 5,
  kTM_Unknown6 = 6
};
enum EShadingRate : uchar {
  kSR_Full = 0,
  kSR_Unknown1 = 1,
  kSR_Unknown2 = 2
}; // the names are guesses
enum EWaterSortMode : signed char { kWSM_Unknown0, kWSM_Unknown1, kWSM_Unknown2 };
enum EFaceReflectMode : signed char { kFRM_None, kFRM_Unknown1, kFRM_Unknown2, kFRM_Unknown3 };
enum EShutdownMode : uchar { kSM_StopEmission = 0, kSM_DestroyParticles = 1, kSM_Default = 0xff };
} // namespace NParticle

// What the node of a group of effects asks the first one's description.
class IParticleDescription {
public:
  virtual ~IParticleDescription() {}
  virtual int GetWaterSortMode() const = 0;
  virtual float GetSortBias() const = 0;
  virtual bool GetRenderInDepthPass() const = 0;
};

// What the descriptions of all kinds of particle effects have in common. The names of the members
// are guesses.
class CParticleDescription : public IParticleDescription {
public:
  CParticleDescription(NParticle::EParticleTypes type);
  ~CParticleDescription() override;
  int GetWaterSortMode() const override;
  float GetSortBias() const override;
  bool GetRenderInDepthPass() const override;
  virtual bool Compile(CBuildContext& ctx) = 0; // those that override it start with this one's
  virtual bool InitRenderState(CBuildContext& context, const CObjectId& id,
                               const CObjectId& requester);
  virtual void
  GetCustomMaterialDataPtrs(const CTextureTransformCustomMaterialDataDescription*& texture,
                            const CCustomMaterialDataDescription*& data) const;
  virtual bool InitStaticRenderStateImpl(uint& flags, CParticleStaticRenderState& state) const;
  virtual bool HasDiffuseTexture() const;
  virtual bool HasAlphaTexture() const;
  virtual bool HasDiffuseTextureTransform() const;
  virtual bool HasAlphaTextureTransform() const;
  virtual int GetDiffuseTextureWrapMode() const;
  virtual int GetAlphaTextureWrapMode() const;
  virtual const CToken* GetDiffuseTextureToken() const;
  virtual const CToken* GetAlphaTextureToken() const;
  virtual const CToken* GetThresholdTextureToken() const;
  virtual const CToken* GetColorGradientTextureToken() const;
  virtual const CToken* GetOpacityGradientTextureToken() const;
  virtual bool HasAlphaArrayTexture() const;
  virtual bool HasPerSystemAlphaArrayTextureSlice() const;
  virtual bool HasPerParticleAlphaArrayTextureSlice() const;
  virtual float GetAlphaArrayTextureSlice(const NEvaluator::CVarContext& context) const;
  virtual bool IsLitByDynamicLighting() const;
  virtual bool IsInverseExposed() const;
  virtual NParticle::ESortMode GetSortMode() const;
  virtual uchar GetFaceReflectMode() const; // whether its light shows the face in the visor
  virtual int GetNumLengthwiseQuads() const;
  virtual const NEvaluator::SAddVarAddress& GetOpacityErosionAdditionalVariableAddress() const;
  virtual const CAnimatedThresholdingDescription* GetAnimatedThresholdingDescriptionPtr() const;
  virtual const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress() const;
  virtual const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress() const;
  virtual const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingSoftnessAdditionalVariableAddress() const;
  virtual const CGradientIndexingDescription* GetColorIndexingDescriptionPtr() const;
  virtual const NEvaluator::SAddVarAddress&
  GetColorGradientRowValueAdditionalVariableAddress() const;
  virtual const CGradientIndexingDescription* GetOpacityIndexingDescriptionPtr() const;
  virtual const NEvaluator::SAddVarAddress&
  GetOpacityGradientRowValueAdditionalVariableAddress() const;

  void Clear();
  void SetupFogFromBlendMode(NParticle::EBlendMode mode);
  void SetupTransformMode(CBuildContext& ctx);
  void CompileTextureData();
  void FixUpAdditionalVariableReferences(CBuildContext& ctx);
  void FinalizeRef(CBuildContext& ctx);
  void ClearCompile();
  void
  SetAudioEventsDescription(rstl::single_ptr< CParticleSystemAudioEventsDescription >&& events);

  bool HasThresholdTexture() const;
  bool HasThresholdTextureTransform() const;
  int GetThresholdTextureWrapMode() const;
  bool HasColorGradientTexture() const;
  bool HasColorGradientTextureTransform() const;
  int GetColorGradientTextureWrapMode() const;
  bool HasOpacityGradientTexture() const;
  bool HasOpacityGradientTextureTransform() const;
  int GetOpacityGradientTextureWrapMode() const;

  NParticle::EParticleTypes mType;
  bool mIsCompiled : 1;
  bool mUsesGroupNode : 1;
  rstl::single_ptr< CAddVarSystem > mSystemVars;   // of its own
  rstl::single_ptr< CAddVarSystem > mParticleVars; // of each particle
  rstl::single_ptr< CParticleSystemAudioEventsDescription > mAudioEvents;

  // What whoever made the effect sets.
  NEvaluator::SAddVarAddress mExternalRotation;
  NEvaluator::SAddVarAddress mExternalTranslation;
  NEvaluator::SAddVarAddress mExternalScale;
  NEvaluator::SAddVarAddress mExternalColor;
  // What the effects it starts get.
  NEvaluator::SAddVarAddress mChildRotation;
  NEvaluator::SAddVarAddress mChildTranslation;
  NEvaluator::SAddVarAddress mChildScale;
  NEvaluator::SAddVarAddress mGlobalOffsetVar;
  CElementTypeRotation mGlobalRotation; // turned into variables by Compile
  CElementTypeVector mGlobalScale;
  CElementTypeVector mGlobalTranslation;
  CElementTypeVector mGlobalOffset; // turned by the rotation
  NParticle::ETransformMode mTransformMode;
  uchar mWaterSortMode;
  uchar x6a_;
  uchar mFogMode : 1; // the names of the bits are guesses, too
  bool x6b_1_ : 1;
  bool x6b_2_ : 1;
  bool mFogSet : 1;
  bool x6b_4_ : 1;
  bool x6b_5_ : 1;
  bool x6b_6_ : 1;
  bool mIsLegacy : 1;
  bool mPassOnShutdownMode : 1;
  bool mShutDownInstantly : 1;
  bool mHasVisibilityQuery : 1;
  bool mRenderInDepthPass : 1;
  uchar x6c_4_ : 4;
  CElementTypeVector mSystemTranslation;
  CElementTypeRotation mSystemRotation;
  CElementTypeVector mSystemScale;
  CElementTypeMover mSystemMover;
  CElementTypeVector mEmitterTranslation;
  CElementTypeRotation mEmitterRotation;
  CElementTypeMover mEmitterMover;
  NEvaluator::SAddVarAddress mSystemTranslationVar;
  NEvaluator::SAddVarAddress mSystemRotationVar;
  NEvaluator::SAddVarAddress mSystemScaleVar;
  NEvaluator::SAddVarAddress mSystemMoverVar;
  NEvaluator::SAddVarAddress mEmitterTranslationVar;
  NEvaluator::SAddVarAddress mEmitterRotationVar;
  NEvaluator::SAddVarAddress mEmitterMoverVar;
  NEvaluator::SAddVarAddress mLastEmitterTranslationVar;
  NEvaluator::SAddVarAddress mEmitterVelocityVar;
  NParticle::EShutdownMode mShutdownMode;
  NEvaluator::SAddVarAddress mShutdownTime; // in ticks
  float mUpdateTimeOffset;
  float mSortBias;
  float mVisibilityQueryDesc[2];
  rstl::single_ptr< CParticleStaticRenderState > mStaticRenderState;
  rstl::single_ptr< CParticleVariablesDescription > mVariables;
};
CHECK_SIZEOF(CParticleDescription, 0xf8);
CHECK_OFFSETOF(CParticleDescription, mSystemTranslation, 0x70);
CHECK_OFFSETOF(CParticleDescription, mShutdownMode, 0xcc);
