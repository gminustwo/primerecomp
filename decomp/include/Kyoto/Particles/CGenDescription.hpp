#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CAnimatedThresholdingDescription.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/CGradientIndexingDescription.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleLightDescription.hpp"
#include "Kyoto/Particles/CVelocityModDescription.hpp"
#include "Kyoto/Particles/SVisorEffectDataDescription_MP1.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CElementGen;
class CParticleVelocity;
class CSpawnSystemComponentDescription;
class CSpawnSystemKeyframeData;

// An effect made of particles, as the files describe it. The names of the members are guesses.
class CGenDescription : public CParticleDescription {
public:
  typedef bool (CElementGen::*FTick)(NEvaluator::CVarContext& ctx);
  typedef void (CElementGen::*FUpdateRenderState)(NEvaluator::CVarContext& ctx);
  typedef const TLockedToken< CParticleDescription >* TChildToken;

  struct SParticle;

  // What all of its particles have in common.
  struct SSystem : public IElement {
    SSystem();
    ~SSystem() override;

    void Clear() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    bool CompileSystem(CBuildContext& ctx, CGenDescription& description);

    CElementTypeInt mSeed; // only a constant one counts
    CElementTypeInt mLifetime; // in ticks
    CElementTypeReal mTimeScale;
    FTick mTickSystem;
    FUpdateRenderState mUpdateRenderState;
    CElementTypeReal x50_;
    CElementTypeVector x58_;
    CElementTypeVector x60_;
    CElementTypeBool mEndsSystem;
    NEvaluator::SAddVarAddress x70_;
    int mSortMode;
    uchar mFaceReflectMode;
    SVisorEffectDataDescription_MP1 mVisorEffect;
    bool xc0_0_ : 1;
    bool xc0_1_ : 1;
    bool mIsLitByDynamicLighting : 1;
    bool xc0_3_ : 1;
    bool xc0_4_ : 1;
    bool xc0_5_ : 1;
    bool xc0_6_ : 1;
    bool xc0_7_ : 1;
    bool xc0_8_ : 1; // there are x58_ and x60_, or x50_
    bool xc0_9_ : 1; // there are x58_ and x60_
    bool xc0_10_ : 1; // there is only x50_
    bool xc0_11_ : 1;
    bool xc0_12_ : 1;
    bool xc0_13_ : 1;
    bool xc0_14_ : 1;
    int mWarmupTicks;
    int xc8_;
  };

  // The effects it starts.
  struct SChildSystems : public IElement {
    SChildSystems();
    ~SChildSystems() override;

    void Clear() override;
    bool ClearCompile() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    bool SwapInput(IElement* from, IElement* to) override;
    void FinalizeRef(CBuildContext& ctx) override;

    bool SetupSpawn(CGenDescription& description, CBuildContext& ctx);
    bool CompileSystem(CBuildContext& ctx, CGenDescription& description);

    rstl::vector< CSpawnSystemComponentDescription* > mComponents; // owned, like the next
    rstl::vector< CSpawnSystemKeyframeData* > mKeyframes;
    TChildToken x38_;
    CElementTypeInt x40_;
    TChildToken x48_;
    CElementTypeInt x50_;
    NEvaluator::SAddVarAddress x58_;
    TChildToken x60_;
    CElementTypeInt x68_;
    TChildToken x70_;
    NEvaluator::SAddVarAddress x78_;
    NEvaluator::SAddVarAddress x7c_;
    TChildToken mSwoosh;
    NEvaluator::SAddVarAddress x88_;
    TChildToken mElectric;
    NEvaluator::SAddVarAddress x98_;
    rstl::vector< TLockedToken< CParticleDescription > > mTokens;
    CElementTypeVector mTranslation; // turned into variables by SetupSpawn
    CElementTypeRotation mRotation;
    CElementTypeVector mScale;
    CElementTypeColor mColor;
    NEvaluator::SAddVarAddress mTranslationVar;
    NEvaluator::SAddVarAddress mRotationVar;
    NEvaluator::SAddVarAddress mScaleVar;
    NEvaluator::SAddVarAddress mColorVar;
    bool mHasAny : 1;
    bool mSpawns : 1; // any but x38_
    bool xe0_2_ : 1;  // there is x38_
  };

  // Where and how fast the particles come out.
  struct SEmitter : public IElement {
    SEmitter();
    ~SEmitter() override;

    void Clear() override;
    bool ClearCompile() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    bool ParticlesInheritEmitterVelocity();
    bool CompileSystem(CBuildContext& ctx, CGenDescription& description);
    void ClearCodeControlledElements();

    CElementTypeReal mRate;
    CElementTypeBool x20_;
    CElementTypeEmitter mEmitter;
    CElementTypeReal mInheritedVelocity; // how much of the emitter's
    NEvaluator::SAddVarAddress x38_;
    CElementTypeInt mMaxParticles;
    ushort x48_;
    bool x4a_0_ : 1;
    bool mIsDisabled : 1; // no rate, no particles
    bool x4a_2_ : 1;
    bool x4a_3_ : 1;
    bool mIsCodeControlled : 1;
  };

  // Particles that are flat pictures.
  struct SSpritePrim : public IElement {
    SSpritePrim();
    ~SSpritePrim() override;

    void Clear() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    void SetCenterFromInt(int center);
    const float* GetSpriteExtents() const; // left, bottom, right and top
    void Fixup(SParticle& particle, const CGenDescription& description);
    void SetupAddVars(SParticle& particle);

    CElementTypeReal mSize;
    CElementTypeReal mRotation;
    CElementTypeReal x28_;
    NEvaluator::SAddVarAddress x30_;
    bool mIsEnabled : 1;
    bool mIsNotTurned : 1;
    bool x34_2_ : 1;
    uchar x35_;
    int mCenter; // 0: the middle, 1 to 8: a corner or an edge
    uchar x3c_;
    uchar x3d_; // 1: turned to where the particle flies
  };

  // Particles that are turned and scaled in space: flat ones and models.
  struct STransformedPrim : public IElement {
    STransformedPrim();
    ~STransformedPrim() override;

    void Clear() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    void Fixup(CBuildContext& ctx, SParticle& particle);
    void SetupAddVars(SParticle& particle);

    CElementTypeVector x18_;
    CElementTypeRotation mRotation;
    CElementTypeVector mEulerRotation; // in degrees; instead of the one before
    CElementTypeVector x30_;
    CElementTypeVector x38_;
    CElementTypeVector x40_;
    CQuaternion mConstantRotation;
    bool x58_0_ : 1;
    bool mIsTurned : 1;
    bool mIsConstantlyTurned : 1;
    bool x58_3_ : 1;
    bool x58_4_ : 1;
    bool x58_5_ : 1;
    bool mIsEnabled : 1;
    CElementTypeReal mSpriteRotation; // these three come from the particle's sprite
    CElementTypeReal mSpriteSize;
    CElementTypeReal x70_;
  };

  // Particles that are models.
  struct SModelPrim : public IElement {
    SModelPrim();
    ~SModelPrim() override;

    void Clear() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    bool SetupModels(CBuildContext& ctx);
    void Fixup(CBuildContext& ctx, SParticle& particle);
    void SetupAddVars(CBuildContext& ctx, SParticle& particle);

    CElementTypeModel mModel;
    int mModelCount;
    NEvaluator::SAddVarAddress mLifetimeVar; // from 0 to 1
    bool mIsEnabled;
  };

  // How the particles are drawn.
  struct SRender : public IElement {
    SRender();
    ~SRender() override;

    void Clear() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    void RemoveModelTextures();
    void Fixup(CBuildContext& ctx, CGenDescription& description);
    void SetupAddVars(CBuildContext& ctx);

    CElementTypeTexture mDiffuse;
    CElementTypeTexture mIndirect; // bends what is behind the particle
    CElementTypeTextureTransform mDiffuseTransform;
    int mDiffuseWrapMode;
    CElementTypeTexture mAlpha;
    CElementTypeTextureTransform mAlphaTransform;
    int mAlphaWrapMode;
    NEvaluator::SAddVarAddress mAlphaSliceVar;
    NEvaluator::SAddVarAddress mOpacityErosionVar;
    rstl::single_ptr< CAnimatedThresholdingDescription > mAnimatedThresholding;
    rstl::single_ptr< CColorIndexingDescription > mColorIndexing;
    rstl::single_ptr< COpacityIndexingDescription > mOpacityIndexing;
    rstl::single_ptr< CCustomMaterialDataDescription > mSystemCustomMaterialData;
    rstl::single_ptr< CCustomMaterialDataDescription > mParticleCustomMaterialData;
    rstl::single_ptr< CTextureTransformCustomMaterialDataDescription > mTextureTransforms;
    rstl::single_ptr< CAABox > mSleepBounds;
    float mSleepDistanceSq; // 0: it never sleeps
    NEvaluator::SAddVarAddress x94_;
    CElementTypeReal x98_;
    bool xa0_0_ : 1;
    bool xa0_1_ : 1;
    bool xa0_2_ : 1;
    bool mIsEnabled : 1;
    bool mIsIndirectTextured : 1;
    bool mIsDiffuseConstant : 1;
    bool xa0_6_ : 1;
    bool mIsIndirectConstant : 1;
    bool mOwnsDiffuseAndIndirect : 1; // until they are variables
    bool mOwnsAlpha : 1;
    bool mIsInverseExposed : 1;
    uchar mParticleTextures; // which textures the particles have of their own. 1: diffuse, 2: indirect
    NParticle::EBlendMode mBlendMode;
    uchar xa4_;
    NEvaluator::SAddVarAddress mDiffuseVar;
    NEvaluator::SAddVarAddress mIndirectVar;
  };

  struct SParticle : public IElement {
    explicit SParticle(NParticle::EPrimitiveType type);
    ~SParticle() override;

    void Clear() override;
    bool ClearCompile() override;
    void GatherInputs() override;
    bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                ushort component) override;
    void FinalizeRef(CBuildContext& ctx) override;

    bool SetupPrimitiveTypes(CBuildContext& ctx);
    void FixAndClean(CBuildContext& ctx, CGenDescription& description);
    bool CompileSystem(CBuildContext& ctx, CGenDescription& description);

    inline SSpritePrim* GetSprite() { return mSprite.mIsEnabled ? &mSprite : nullptr; }
    inline STransformedPrim* GetTransformed() {
      return mTransformed.mIsEnabled ? &mTransformed : nullptr;
    }
    inline SModelPrim* GetModel() { return mModel.mIsEnabled ? &mModel : nullptr; }
    inline CVelocityModDescription* GetVelocityMods() {
      return mVelocityMods.mIsEnabled ? &mVelocityMods : nullptr;
    }
    inline SRender* GetRender() { return mRender.mIsEnabled ? &mRender : nullptr; }

    NParticle::EPrimitiveType mPrimitiveType;
    bool x1c_0_ : 1;
    bool x1c_1_ : 1;
    bool mHasNoParticles : 1;
    bool x1c_3_ : 1; // transformed ones
    bool x1c_4_ : 1; // sprites
    bool x1c_5_ : 1; // flat transformed ones
    bool x1c_6_ : 1; // models
    bool x1c_7_ : 1;
    bool x1c_8_ : 1;
    CParticleVelocity* mVelocity; // owned
    CElementTypeInt mLifetime;
    CElementTypeColor mColor;
    NEvaluator::SAddVarAddress x38_;
    CElementTypeReal mSize; // these three belong to the sprite or the transformed one
    CElementTypeReal mRotation;
    CElementTypeReal x50_;
    SSpritePrim mSprite;
    STransformedPrim mTransformed;
    SModelPrim mModel;
    CVelocityModDescription mVelocityMods;
    SRender mRender;
  };

  explicit CGenDescription(NParticle::EPrimitiveType type);
  ~CGenDescription() override;

  bool Compile(CBuildContext& ctx) override;
  bool HasDiffuseTexture() const override;
  bool HasAlphaTexture() const override;
  bool HasDiffuseTextureTransform() const override;
  bool HasAlphaTextureTransform() const override;
  int GetDiffuseTextureWrapMode() const override;
  int GetAlphaTextureWrapMode() const override;
  const CToken* GetDiffuseTextureToken() const override;
  const CToken* GetAlphaTextureToken() const override;
  const CToken* GetThresholdTextureToken() const override;
  const CToken* GetColorGradientTextureToken() const override;
  const CToken* GetOpacityGradientTextureToken() const override;
  bool HasAlphaArrayTexture() const override;
  bool HasPerSystemAlphaArrayTextureSlice() const override;
  bool HasPerParticleAlphaArrayTextureSlice() const override;
  float GetAlphaArrayTextureSlice(const NEvaluator::CVarContext& context) const override;
  bool IsLitByDynamicLighting() const override;
  bool IsInverseExposed() const override;
  NParticle::ESortMode GetSortMode() const override;
  uchar GetFaceReflectMode() const override;
  const NEvaluator::SAddVarAddress& GetOpacityErosionAdditionalVariableAddress() const override;
  const CAnimatedThresholdingDescription* GetAnimatedThresholdingDescriptionPtr() const override;
  const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress() const override;
  const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress() const override;
  const NEvaluator::SAddVarAddress&
  GetAnimatedThresholdingSoftnessAdditionalVariableAddress() const override;
  const CGradientIndexingDescription* GetColorIndexingDescriptionPtr() const override;
  const NEvaluator::SAddVarAddress&
  GetColorGradientRowValueAdditionalVariableAddress() const override;
  const CGradientIndexingDescription* GetOpacityIndexingDescriptionPtr() const override;
  const NEvaluator::SAddVarAddress&
  GetOpacityGradientRowValueAdditionalVariableAddress() const override;

  void InitAllChildSystemTokens(CBuildContext& ctx,
                                const rstl::vector< TLockedToken< CParticleDescription > >& tokens);

  static uint ResType();
  bool HasSpawnedComponents() const;
  bool ReferencesLight() const;
  float GetDefaultParticleSize() const;
  CVector3f GetDefaultParticleVelocity() const;
  bool GetDefaultInverseExposure() const;

  // It bends what is behind it (a guess).
  inline bool IsIndirectTextured() const { return mParticle.mRender.mIsIndirectTextured; }

  SSystem mSystem;
  SChildSystems mChildSystems;
  SEmitter mEmitter;
  SParticle mParticle;
  rstl::single_ptr< CParticleLightDescription > mLight;
  int x548_;
};
CHECK_SIZEOF(CGenDescription::SSystem, 0xd0);
CHECK_SIZEOF(CGenDescription::SChildSystems, 0xe8);
CHECK_SIZEOF(CGenDescription::SEmitter, 0x50);
CHECK_SIZEOF(CGenDescription::SSpritePrim, 0x40);
CHECK_SIZEOF(CGenDescription::STransformedPrim, 0x78);
CHECK_SIZEOF(CGenDescription::SModelPrim, 0x30);
CHECK_SIZEOF(CGenDescription::SRender, 0xb0);
CHECK_SIZEOF(CGenDescription::SParticle, 0x240);
CHECK_SIZEOF(CGenDescription, 0x550);
CHECK_OFFSETOF(CGenDescription, mSystem, 0xf8);
CHECK_OFFSETOF(CGenDescription, mParticle, 0x300);
CHECK_OFFSETOF(CGenDescription, mLight, 0x540);
