#include "Kyoto/Particles/CParticleElectric2Description.hpp"

#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"

CParticleElectric2Description::CParticleElectric2Description()
: CParticleDescription(NParticle::kPT_Electric2)
, mLifetime(nullptr)
, mSystemLifetime(nullptr)
, mRate(nullptr)
, mBoltCount(nullptr)
, mSegmentCount(nullptr)
, mSides(nullptr)
, mLeftRadius(nullptr)
, mRightRadius(nullptr)
, mRadiusScale(nullptr)
, mColor(nullptr)
, mNodeColor(nullptr)
, mTextureSpan(nullptr)
, mStartEmitter(nullptr)
, mEndEmitter(nullptr)
, mAmplitude(nullptr)
, mAmplitudeDelta(nullptr)
, mBranchDepth(nullptr)
, mAmplitudeFalloff(nullptr)
, mBranchNodeIndex(nullptr)
, mBIDF(nullptr)
, mBranchLength(nullptr)
, mBranchLengthDifference(nullptr)
, mBranchAngle(nullptr)
, mBCFF(nullptr)
, mSLFV(nullptr)
, mLengthwiseQuads(1)
, mNormalFormat(0)
, mBlendMode(NParticle::kBM_Unknown0)
, mSleepDistanceSq(0.0f)
, mZERY(false)
, mTEXW(false)
, mZBUF(false)
, mFPLB(false)
, mLinksRadii(true)
, mBLIT(false)
, mIsInverseExposed(true) {}

CParticleElectric2Description::~CParticleElectric2Description() {
  mLifetime.reset(nullptr);
  mSystemLifetime.reset(nullptr);
  mRate.reset(nullptr);
  mBoltCount.reset(nullptr);
  mSegmentCount.reset(nullptr);
  mSides.reset(nullptr);
  mLeftRadius.reset(nullptr);
  mRightRadius.reset(nullptr);
  mRadiusScale.reset(nullptr);
  mColor.reset(nullptr);
  mNodeColor.reset(nullptr);
  mTextureSpan.reset(nullptr);
  mStartEmitter.reset(nullptr);
  mEndEmitter.reset(nullptr);
  mAmplitude.reset(nullptr);
  mAmplitudeDelta.reset(nullptr);
  mBranchDepth.reset(nullptr);
  mAmplitudeFalloff.reset(nullptr);
  mBranchNodeIndex.reset(nullptr);
  mBIDF.reset(nullptr);
  mBranchLength.reset(nullptr);
  mBranchLengthDifference.reset(nullptr);
  mBranchAngle.reset(nullptr);
  mBCFF.reset(nullptr);
  mSLFV.reset(nullptr);
  mVisorEffect.Delete();
}

uint CParticleElectric2Description::ResType() { return 'ELC2'; }

bool CParticleElectric2Description::Compile(CBuildContext& ctx) {
  const bool result = CParticleDescription::Compile(ctx);
  x6b_5_ = false;
  mUsesGroupNode = mSwoosh.valid() || mStartParticles.valid() || mEndParticles.valid();
  if (mLinksRadii) {
    mRightRadius.reset(nullptr);
  }
  SetupFogFromBlendMode(mBlendMode);
  mVisorEffect.Compile();
  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));
  mParticleVars.reset(ctx.CompileAddVars(NEvaluator::kVC_Particle));
  mSubParticleVars.reset(ctx.CompileAddVars(NEvaluator::kVC_SubParticle));
  CParticleDescription::FinalizeRef(ctx);

  IElement* const elements[] = {mLifetime.get(),
                                mSystemLifetime.get(),
                                mRate.get(),
                                mBoltCount.get(),
                                mSegmentCount.get(),
                                mSides.get(),
                                mLeftRadius.get(),
                                mRightRadius.get(),
                                mRadiusScale.get(),
                                mColor.get(),
                                mNodeColor.get(),
                                mTextureSpan.get(),
                                mStartEmitter.get(),
                                mEndEmitter.get(),
                                mAmplitude.get(),
                                mAmplitudeDelta.get(),
                                mBranchDepth.get(),
                                mAmplitudeFalloff.get(),
                                mBranchNodeIndex.get(),
                                mBIDF.get(),
                                mBranchLength.get(),
                                mBranchLengthDifference.get(),
                                mBranchAngle.get(),
                                mBCFF.get(),
                                mSLFV.get(),
                                mVisorEffect.mOuterTint.get(),
                                mVisorEffect.mInnerTint.get(),
                                mVisorEffect.mTint.get(),
                                mVisorEffect.mBloomScale.get()};
  for (IElement* element : elements) {
    if (element != nullptr) {
      element->InitInputs(nullptr);
      element->FinalizeRef(ctx);
    }
  }
  if (mIntensityVar.mHasId) {
    mIntensityVar = ctx.FinalizeRef(mIntensityVar, 0xffff);
  }
  if (mSystemCustomMaterialData.get() != nullptr) {
    mSystemCustomMaterialData->FinalizeRef(ctx);
  }
  if (mParticleCustomMaterialData.get() != nullptr) {
    mParticleCustomMaterialData->FinalizeRef(ctx);
  }
  if (mTextureTransforms.get() != nullptr) {
    mTextureTransforms->FinalizeRef(ctx);
  }
  mVisorEffect.FinalizeRef(ctx);
  for (IElement* element : elements) {
    if (element != nullptr) {
      element->ClearCompile();
    }
  }
  CParticleDescription::ClearCompile();
  if (mSubParticleVars.get() != nullptr) {
    mSubParticleVars->ClearCompile();
  }
  return result;
}

void CParticleElectric2Description::GetCustomMaterialDataPtrs(
    const CTextureTransformCustomMaterialDataDescription*& texture,
    const CCustomMaterialDataDescription*& data) const {
  texture = mTextureTransforms.get();
  data = mParticleCustomMaterialData.get();
}

bool CParticleElectric2Description::InitStaticRenderStateImpl(uint& flags,
                                                              CParticleStaticRenderState& state) const {
  if (mFogSet) {
    flags |= 0x8000;
  }
  if (mZBUF) {
    flags |= 0x40;
  }
  flags |= 0x80;
  if (mTEXW) {
    flags |= 0x1000;
  }
  if (mBLIT) {
    flags |= 0x4000;
  }
  state.ProcessBlendMode(mBlendMode, reinterpret_cast< CParticleStaticRenderState::TFlags& >(flags));
  flags |= (flags & 0x200) != 0 ? 0x20000 : 0x10000;
  return true;
}

static inline bool HasLight(const rstl::optional_object< TToken< CGenDescription > >& particles) {
  return particles.valid() && particles->HasLoaded() &&
         TToken< CGenDescription >(*particles).GetT()->ReferencesLight();
}

bool CParticleElectric2Description::ReferencesLight() const {
  return HasLight(mStartParticles) || HasLight(mEndParticles);
}

bool CParticleElectric2Description::IsInverseExposed() const { return mIsInverseExposed; }

int CParticleElectric2Description::GetNumLengthwiseQuads() const { return mLengthwiseQuads; }
