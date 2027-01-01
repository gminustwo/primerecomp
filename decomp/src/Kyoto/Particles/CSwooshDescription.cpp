#include "Kyoto/Particles/CSwooshDescription.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"

using NEvaluator::SAddVarAddress;

namespace {

template < typename T > inline void Destroy(T& element) {
  delete element.get();
  element = T(nullptr);
}

inline void FinalizeElement(CBuildContext& ctx, IElement* element) {
  if (element != nullptr) {
    element->FinalizeRef(ctx);
  }
}

// One that has no variables of its own.
inline void InitAndFinalizeElement(CBuildContext& ctx, IElement* element) {
  if (element != nullptr) {
    element->InitInputs(nullptr);
    element->FinalizeRef(ctx);
  }
}

inline void FinalizeAddress(CBuildContext& ctx, SAddVarAddress& address) {
  if (address.mHasId) {
    address = ctx.FinalizeRef(address, 0xffff);
  }
}

inline void ClearCompileElement(IElement* element) {
  if (element != nullptr) {
    element->ClearCompile();
  }
}

template < typename T >
inline void ModifyElement(T& element, CBuildContext& ctx, NEvaluator::EVarContext context) {
  if (element.get() != nullptr) {
    element->InitInputs(nullptr);
    bool modified = false;
    CParticleDataFactory::ModifyElementForStorage(reinterpret_cast< IElement** >(&element),
                                                  modified, ctx, context, 0xffff);
  }
}

// Only what the element depends on gets variables.
inline void ModifyInputs(IElement* element, CBuildContext& ctx, NEvaluator::EVarContext context) {
  if (element != nullptr) {
    element->InitInputs(nullptr);
    if (!element->GetIsConstant()) {
      element->ModifyInputsForStorage(ctx, context, 0xffff);
    }
  }
}

inline void ModifyChangingInputs(IElement* element, CBuildContext& ctx,
                                 NEvaluator::EVarContext context) {
  if (element != nullptr) {
    element->InitInputs(nullptr);
    if (!element->GetIsConstant() && !element->GetIsInitialOnly()) {
      element->ModifyInputsForStorage(ctx, context, 0xffff);
    }
  }
}

} // namespace

CSwooshDescription::CSwooshDescription()
: CParticleDescription(NParticle::kPT_Swoosh)
, mLifetime(nullptr)
, mLeftRadius(nullptr)
, mRightRadius(nullptr)
, mNodeCount(nullptr)
, mColor(nullptr)
, mOrientation(nullptr)
, mScale(nullptr)
, mOffset(nullptr)
, mVelocity(nullptr)
, mNodeOffset(nullptr)
, mVelocityMod1(nullptr)
, mVelocityMod2(nullptr)
, mEndsSystem(nullptr)
, mDiffuse(nullptr)
, mTextureSpan(nullptr)
, mDiffuseTransform(nullptr)
, mDiffuseWrapMode(-1)
, mAlpha(nullptr)
, mAlphaTransform(nullptr)
, mAlphaWrapMode(-1)
, mSleepDistanceSq(0.0f)
, mBoneIndex(nullptr)
, mBlendMode(NParticle::kBM_Unknown0)
, mShadingRate(0)
, mSeed(0)
, mSides(2)
, mWarmupTicks(0)
, mTimeScale(nullptr)
, mSplineNodeGenerationMode(kNGM_None)
, mSplineNodeDistance(0.0f)
, mSplineNodeAngle(0.0f)
, mSplineNodeCount(0)
, mSegments(1)
, mVelocityMod1IsLocal(false)
, mVelocityMod2IsLocal(false)
, mLinksRadii(false)
, mSROT(false)
, mCrossed(false)
, mIsWireframe(false)
, mTEXW(false)
, mTXUP(false)
, mZBUF(false)
, x22c_9_(true)
, mOrientsToView(false)
, mOwnsAlpha(true)
, mBLIT(false)
, mIsInverseExposed(false)
, mUsesSwooshTime(false)
, mDrawFlags(0) {}

CSwooshDescription::~CSwooshDescription() {
  delete mLifetime.get();
  delete mLeftRadius.get();
  delete mRightRadius.get();
  mNodeCount.reset(nullptr);
  delete mColor.get();
  delete mOrientation.get();
  delete mScale.get();
  mOffset.reset(nullptr);
  delete mVelocity.get();
  mNodeOffset.reset(nullptr);
  delete mVelocityMod1.get();
  delete mVelocityMod2.get();
  mEndsSystem.reset(nullptr);
  delete mDiffuse.get();
  delete mTextureSpan.get();
  delete mDiffuseTransform.get();
  if (mOwnsAlpha) {
    mAlpha.reset(nullptr);
  }
  mAlphaTransform.reset(nullptr);
  mTimeScale.reset(nullptr);
}

bool CSwooshDescription::Compile(CBuildContext& ctx) {
  rstl::single_ptr< IElement > viewer;
  if (mOrientsToView && mSides == 2) {
    viewer = CParticleDataFactory::SetupCameraInSystemSpaceEvaluator(ctx);
  }
  const bool result = CParticleDescription::Compile(ctx);
  x6b_5_ = mSleepBounds.get() != nullptr;
  mUsesSwooshTime = ctx.x56_;
  if (mCrossed && (mSides < 4 || (mSides & 1) != 0)) {
    mCrossed = false;
  }
  if (mLinksRadii && mRightRadius.get() != nullptr) {
    Destroy(mRightRadius);
  }
  SetupOrientToView(ctx, viewer);
  SetupFogFromBlendMode(mBlendMode);
  SetupSplineNodeGenerationMode();

  IElement* const system[] = {mDiffuse.get(),
                              mDiffuseTransform.get(),
                              mAlpha.get(),
                              mAlphaTransform.get(),
                              mAnimatedThresholding.get(),
                              mColorIndexing.get(),
                              mOpacityIndexing.get()};
  IElement* const nodes[] = {mLeftRadius.get(), mRightRadius.get(), mColor.get(),
                             mOrientation.get(), mScale.get()};
  ModifyElement(mNodeOffset, ctx, NEvaluator::kVC_Particle);
  ModifyElement(mTextureSpan, ctx, NEvaluator::kVC_System);
  if (mTimeScale.get() != nullptr) {
    mTimeScale->InitInputs(nullptr);
    if (mTimeScale->GetIsConstant()) {
      float scale = 1.0f;
      if (mTimeScale->GetConstValue(scale) && scale == 1.0f) {
        mTimeScale.reset(nullptr);
      }
    }
    if (mTimeScale.get() != nullptr) {
      bool modified = false;
      CParticleDataFactory::ModifyElementForStorage(reinterpret_cast< IElement** >(&mTimeScale),
                                                    modified, ctx, NEvaluator::kVC_System, 0xffff);
    }
  }
  ModifyInputs(mVelocityMod1.get(), ctx, NEvaluator::kVC_Particle);
  ModifyInputs(mVelocityMod2.get(), ctx, NEvaluator::kVC_Particle);
  for (IElement* element : system) {
    ModifyInputs(element, ctx, NEvaluator::kVC_System);
  }
  for (IElement* element : nodes) {
    ModifyChangingInputs(element, ctx, NEvaluator::kVC_Particle);
  }

  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));
  mParticleVars.reset(ctx.CompileAddVars(NEvaluator::kVC_Particle));
  CParticleDescription::FinalizeRef(ctx);

  InitAndFinalizeElement(ctx, mLifetime.get());
  InitAndFinalizeElement(ctx, mNodeCount.get());
  InitAndFinalizeElement(ctx, mOffset.get());
  InitAndFinalizeElement(ctx, mVelocity.get());
  InitAndFinalizeElement(ctx, mEndsSystem.get());
  FinalizeElement(ctx, mNodeOffset.get());
  FinalizeElement(ctx, mTextureSpan.get());
  FinalizeElement(ctx, mTimeScale.get());
  FinalizeElement(ctx, mVelocityMod1.get());
  FinalizeElement(ctx, mVelocityMod2.get());
  for (IElement* element : system) {
    FinalizeElement(ctx, element);
  }
  for (IElement* element : nodes) {
    FinalizeElement(ctx, element);
  }
  if (mNodeOffsets.get() != nullptr) {
    for (SAddVarAddress& address : *mNodeOffsets) {
      address = ctx.FinalizeRef(address, 0xffff);
    }
  }
  FinalizeAddress(ctx, mIntensityVar);
  FinalizeAddress(ctx, mAlphaSliceVar);
  FinalizeAddress(ctx, mOpacityErosionVar);
  FinalizeAddress(ctx, mSoftFadeVar);
  FinalizeAddress(ctx, mBoneTranslationVar);
  FinalizeAddress(ctx, mBoneRotationVar);
  FinalizeElement(ctx, mSystemCustomMaterialData.get());
  FinalizeElement(ctx, mParticleCustomMaterialData.get());
  FinalizeElement(ctx, mTextureTransforms.get());

  ClearCompileElement(mLifetime.get());
  ClearCompileElement(mLeftRadius.get());
  ClearCompileElement(mRightRadius.get());
  ClearCompileElement(mNodeCount.get());
  ClearCompileElement(mColor.get());
  ClearCompileElement(mOrientation.get());
  ClearCompileElement(mScale.get());
  ClearCompileElement(mOffset.get());
  ClearCompileElement(mVelocity.get());
  ClearCompileElement(mNodeOffset.get());
  ClearCompileElement(mVelocityMod1.get());
  ClearCompileElement(mVelocityMod2.get());
  ClearCompileElement(mEndsSystem.get());
  ClearCompileElement(mDiffuse.get());
  ClearCompileElement(mTextureSpan.get());
  ClearCompileElement(mDiffuseTransform.get());
  ClearCompileElement(mAlpha.get());
  ClearCompileElement(mAlphaTransform.get());
  ClearCompileElement(mAnimatedThresholding.get());
  ClearCompileElement(mColorIndexing.get());
  ClearCompileElement(mOpacityIndexing.get());
  ClearCompileElement(mTimeScale.get());
  CParticleDescription::ClearCompile();
  IElement::StatView();
  return result;
}

void CSwooshDescription::SetupOrientToView(CBuildContext&, rstl::single_ptr< IElement >& viewer) {
  if (!mOrientsToView || mSides != 2) {
    return;
  }
  mOrientation.reset(nullptr);
  CElementTypeVector direction(NEW CVESwooshDirection);
  CElementTypeVector toViewer(nullptr);
  CElementTypeVector viewerPlace(viewer.release());
  CElementTypeVector place(NEW CVEParticleSystemSpaceLocation_SWSH);
  toViewer.reset(NEW CVESubtract(viewerPlace, place));
  CElementTypeRotation fallback(NEW CERotationConst(CQuaternion::sNoRotation));
  mOrientation = CElementTypeRotation(NEW CERotationFromAxis(
      toViewer, direction, fallback, CERotationFromAxis::kAP_YZ, CERotationFromAxis::kRA_Z,
      CERotationFromAxis::kRA_Y));
}

void CSwooshDescription::SetupSplineNodeGenerationMode() {
  if (mSplineNodeDistance > 0.0f) {
    mSplineNodeGenerationMode = kNGM_Movement;
  } else {
    mSplineNodeGenerationMode = ESplineNodeGenerationMode(mSplineNodeAngle > 0.0f);
  }
}

bool CSwooshDescription::HasDiffuseTexture() const { return mDiffuse.get() != nullptr; }

bool CSwooshDescription::HasAlphaTexture() const { return mAlpha.get() != nullptr; }

bool CSwooshDescription::HasDiffuseTextureTransform() const {
  return mDiffuseTransform.get() != nullptr;
}

bool CSwooshDescription::HasAlphaTextureTransform() const {
  return mAlphaTransform.get() != nullptr;
}

int CSwooshDescription::GetDiffuseTextureWrapMode() const { return mDiffuseWrapMode; }

int CSwooshDescription::GetAlphaTextureWrapMode() const { return mAlphaWrapMode; }

const CToken* CSwooshDescription::GetDiffuseTextureToken() const {
  return mDiffuse->GetValueTexture();
}

const CToken* CSwooshDescription::GetAlphaTextureToken() const {
  return mAlpha->GetValueTexture();
}

const CToken* CSwooshDescription::GetThresholdTextureToken() const {
  return mAnimatedThresholding->GetTexture()->GetValueTexture();
}

const CToken* CSwooshDescription::GetColorGradientTextureToken() const {
  return mColorIndexing->GetTexture()->GetValueTexture();
}

const CToken* CSwooshDescription::GetOpacityGradientTextureToken() const {
  return mOpacityIndexing->GetTexture()->GetValueTexture();
}

float CSwooshDescription::GetAlphaArrayTextureSlice(const NEvaluator::CVarContext& context) const {
  return context.Var< SUVElementSet >(mAlphaSliceVar).mSlice;
}

bool CSwooshDescription::IsInverseExposed() const { return mIsInverseExposed; }

uint CSwooshDescription::ResType() { return 'SWSH'; }

const SAddVarAddress& CSwooshDescription::GetOpacityErosionAdditionalVariableAddress() const {
  return mOpacityErosionVar;
}

const CAnimatedThresholdingDescription*
CSwooshDescription::GetAnimatedThresholdingDescriptionPtr() const {
  return mAnimatedThresholding.get();
}

const SAddVarAddress&
CSwooshDescription::GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress()
    const {
  return mAnimatedThresholding->GetValue1();
}

const SAddVarAddress&
CSwooshDescription::GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress()
    const {
  return mAnimatedThresholding->GetValue2();
}

const SAddVarAddress&
CSwooshDescription::GetAnimatedThresholdingSoftnessAdditionalVariableAddress() const {
  return mAnimatedThresholding->GetValue3();
}

const CGradientIndexingDescription* CSwooshDescription::GetColorIndexingDescriptionPtr() const {
  return mColorIndexing.get();
}

const SAddVarAddress&
CSwooshDescription::GetColorGradientRowValueAdditionalVariableAddress() const {
  return mColorIndexing->GetAddress();
}

const CGradientIndexingDescription* CSwooshDescription::GetOpacityIndexingDescriptionPtr() const {
  return mOpacityIndexing.get();
}

const SAddVarAddress&
CSwooshDescription::GetOpacityGradientRowValueAdditionalVariableAddress() const {
  return mOpacityIndexing->GetAddress();
}

bool CSwooshDescription::GetDefaultInverseExposure() const { return x6a_ == 1; }

bool CSwooshDescription::HasAlphaArrayTexture() const {
  return HasAlphaTexture() && mAlphaSliceVar.mHasId;
}

bool CSwooshDescription::HasPerSystemAlphaArrayTextureSlice() const {
  return HasAlphaArrayTexture() && mAlphaSliceVar.mContext == NEvaluator::kVC_System;
}

bool CSwooshDescription::HasPerParticleAlphaArrayTextureSlice() const {
  return HasAlphaArrayTexture() && mAlphaSliceVar.mContext == NEvaluator::kVC_Particle;
}
