#define MPR_GUID_TEXT
#include "Kyoto/Particles/CElectricDescription.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"

CElectricDescription::CElectricDescription()
: CParticleDescription(NParticle::kPT_Electric)
, mLifetime(nullptr)
, mSystemLifetime(nullptr)
, mRate(nullptr)
, mLineCount(nullptr)
, mSegmentCount(nullptr)
, mColor(nullptr)
, mStartEmitter(nullptr)
, mEndEmitter(nullptr)
, mAmplitude(nullptr)
, mAmplitudeDelta(nullptr)
, x148_(nullptr)
, mLineWidth1(nullptr)
, mLineWidth2(nullptr)
, mLineWidth3(nullptr)
, mLineColor1(nullptr)
, mLineColor2(nullptr)
, mLineColor3(nullptr)
, mSleepDistanceSq(0.0f)
, mZERY(false) {}

CElectricDescription::~CElectricDescription() {
  mLifetime.reset(nullptr);
  mSystemLifetime.reset(nullptr);
  mRate.reset(nullptr);
  mLineCount.reset(nullptr);
  mSegmentCount.reset(nullptr);
  mColor.reset(nullptr);
  mStartEmitter.reset(nullptr);
  mEndEmitter.reset(nullptr);
  mAmplitude.reset(nullptr);
  mAmplitudeDelta.reset(nullptr);
  x148_.reset(nullptr);
  mLineWidth1.reset(nullptr);
  mLineWidth2.reset(nullptr);
  mLineWidth3.reset(nullptr);
  mLineColor1.reset(nullptr);
  mLineColor2.reset(nullptr);
  mLineColor3.reset(nullptr);
}

uint CElectricDescription::ResType() { return 'ELSM'; }

bool CElectricDescription::Compile(CBuildContext& ctx) {
  const bool result = CParticleDescription::Compile(ctx);
  if (mLineWidth1.get() != nullptr || mLineWidth2.get() != nullptr || mLineWidth3.get() != nullptr) {
    static const CObjectId skLineSwoosh =
        CObjectId::FromString(rstl::string_l("90288653-aaeb-4e34-835d-58f1d95db8d0"));
    mLineSwoosh.assign(TToken< CSwooshDescription >(
        ctx.mStore->GetObj(CObjectTag('SWSH', skLineSwoosh, ctx.mTag.GetRequester(), nullptr))));
    mLineSwoosh->Lock();
  }
  x6b_5_ = false;
  mUsesGroupNode = mLineSwoosh.valid();
  if (mSwoosh.valid()) {
    mUsesGroupNode = true;
  }
  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));
  CParticleDescription::FinalizeRef(ctx);

  IElement* const elements[] = {
      mLifetime.get(),   mSystemLifetime.get(), mRate.get(),       mLineCount.get(),
      mSegmentCount.get(), mColor.get(),        mStartEmitter.get(), mEndEmitter.get(),
      mAmplitude.get(),  mAmplitudeDelta.get(), x148_.get(),       mLineWidth1.get(),
      mLineWidth2.get(), mLineWidth3.get(),     mLineColor1.get(), mLineColor2.get(),
      mLineColor3.get()};
  for (IElement* element : elements) {
    if (element != nullptr) {
      element->InitInputs(nullptr);
      element->FinalizeRef(ctx);
    }
  }
  for (IElement* element : elements) {
    if (element != nullptr) {
      element->ClearCompile();
    }
  }
  CParticleDescription::ClearCompile();
  return result;
}

bool CElectricDescription::ReferencesLight() const {
  if (mStartParticles.valid() && TToken< CGenDescription >(*mStartParticles).GetT()->ReferencesLight()) {
    return true;
  }
  if (mEndParticles.valid()) {
    return TToken< CGenDescription >(*mEndParticles).GetT()->ReferencesLight();
  }
  return false;
}
