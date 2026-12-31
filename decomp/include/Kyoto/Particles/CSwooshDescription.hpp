#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Particles/CAnimatedThresholdingDescription.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/CGradientIndexingDescription.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The trail of a moving object, as the files describe it. The names of the members are guesses.
class CSwooshDescription : public CParticleDescription {
public:
  // When it gets new nodes.
  enum ESplineNodeGenerationMode { kNGM_None = -1, kNGM_Time = 0, kNGM_Movement = 1 };
  typedef rstl::reserved_vector< NEvaluator::SAddVarAddress, 20 > TNodeOffsets;

  CSwooshDescription();
  ~CSwooshDescription() override;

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
  bool IsInverseExposed() const override;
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

  // Flat ones can be turned to the viewer.
  void SetupOrientToView(CBuildContext& ctx, rstl::single_ptr< IElement >& viewer);
  void SetupSplineNodeGenerationMode();
  bool GetDefaultInverseExposure() const;

  static uint ResType();

  CElementTypeInt mLifetime; // in ticks
  CElementTypeReal mLeftRadius;
  CElementTypeReal mRightRadius;
  rstl::single_ptr< TNodeOffsets > mNodeOffsets; // of a cross section that isn't regular
  CElementTypeInt mNodeCount;
  CElementTypeColor mColor;
  NEvaluator::SAddVarAddress mIntensityVar;
  CElementTypeRotation mOrientation;
  CElementTypeVector mScale;
  CElementTypeVector mOffset;     // of all nodes
  CElementTypeVector mVelocity;   // of a new node
  CElementTypeVector mNodeOffset; // of each node
  CElementTypeVelocityMod mVelocityMod1;
  CElementTypeVelocityMod mVelocityMod2;
  CElementTypeBool mEndsSystem;
  CElementTypeTexture mDiffuse;
  CElementTypeInt mTextureSpan;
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
  NEvaluator::SAddVarAddress mSoftFadeVar; // SFTD
  CElementTypeInt mBoneIndex;
  NEvaluator::SAddVarAddress mBoneTranslationVar;
  NEvaluator::SAddVarAddress mBoneRotationVar;
  NParticle::EBlendMode mBlendMode;
  uchar mShadingRate;
  int mSeed;
  int mSides;
  int mWarmupTicks;
  CElementTypeReal mTimeScale;
  ESplineNodeGenerationMode mSplineNodeGenerationMode;
  float mSplineNodeDistance; // SNRD: how far a node moves until there is a new one
  float mSplineNodeAngle;    // SNRA: or how far it turns, up to 60
  int mSplineNodeCount;      // drawn between two nodes
  int mSegments;             // of one side, 1 to 10
  bool mVelocityMod1IsLocal : 1; // to the emitter
  bool mVelocityMod2IsLocal : 1;
  bool mLinksRadii : 1; // the right one is the left one
  bool mSROT : 1;
  bool mCrossed : 1; // CROS
  bool mIsWireframe : 1;
  bool mTEXW : 1;
  bool mTXUP : 1;
  bool mZBUF : 1;
  bool x22c_9_ : 1;
  bool mOrientsToView : 1;
  bool mOwnsAlpha : 1; // until it's a variable
  bool mBLIT : 1;
  bool mIsInverseExposed : 1;
  bool mUsesSwooshTime : 1; // some element asks for a node's place in the trail
  int mDrawFlags;
};
CHECK_SIZEOF(CSwooshDescription, 0x238);
CHECK_OFFSETOF(CSwooshDescription, mLifetime, 0xf8);
CHECK_OFFSETOF(CSwooshDescription, mOrientation, 0x130);
CHECK_OFFSETOF(CSwooshDescription, mAnimatedThresholding, 0x1b0);
CHECK_OFFSETOF(CSwooshDescription, mBoneIndex, 0x1f0);
CHECK_OFFSETOF(CSwooshDescription, mSeed, 0x204);
CHECK_OFFSETOF(CSwooshDescription, mDrawFlags, 0x230);
