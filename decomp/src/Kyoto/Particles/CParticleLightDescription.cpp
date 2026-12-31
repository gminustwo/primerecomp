#include "Kyoto/Particles/CParticleLightDescription.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CRealElement.hpp"

#include <float.h>

namespace {

inline void Clamp(CElementTypeReal& element, float min, float max) {
  element = CElementTypeReal(new ("NA", nullptr) CREClampConstant(element, min, max));
}

} // namespace

CParticleLightDescription::CParticleLightDescription()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_ParticleLightDescription)
, mType(kLT_Invalid)
, mAttenuation(kLDA_Smooth)
, mColor(nullptr)
, mIntensity(nullptr)
, mRadius(nullptr)
, mFalloffStart(nullptr)
, mInnerAngle(nullptr)
, mOuterAngle(nullptr)
, mFraction(nullptr)
, mApplyInverseExposure(false) {}

CParticleLightDescription::~CParticleLightDescription() { Clear(); }

void CParticleLightDescription::Clear() {
  IElement::Clear();
  mColor.reset(nullptr);
  mIntensity.reset(nullptr);
  mRadius.reset(nullptr);
  mFalloffStart.reset(nullptr);
  mInnerAngle.reset(nullptr);
  mOuterAngle.reset(nullptr);
  mFraction.reset(nullptr);
}

void CParticleLightDescription::GatherInputs() {
  IElement* const inputs[] = {mColor.get(),        mIntensity.get(),  mRadius.get(),
                              mFalloffStart.get(), mInnerAngle.get(), mOuterAngle.get(),
                              mFraction.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 7));
  IElement::GatherInputs();
}

bool CParticleLightDescription::SwapInput(IElement* from, IElement* to) {
  if (mColor.get() == from) {
    mColor = CElementTypeColor(to);
    return true;
  }
  CElementTypeReal* const reals[] = {&mIntensity,  &mRadius,     &mFalloffStart,
                                     &mInnerAngle, &mOuterAngle, &mFraction};
  for (CElementTypeReal* real : reals) {
    if (real->get() == from) {
      *real = CElementTypeReal(to);
      return true;
    }
  }
  return false;
}

bool CParticleLightDescription::SetLightType(ELightType type) {
  mType = type;
  return true;
}

bool CParticleLightDescription::SetAttenuationType(ELightDistanceAttn type) {
  mAttenuation = type;
  return true;
}

void CParticleLightDescription::SetApplyInverseExposure(bool apply) {
  mApplyInverseExposure = apply;
}

ELightType CParticleLightDescription::DetermineLightType(NParticle::ELightType type) {
  switch (type) {
  case NParticle::kLT_Ambient:
    return ::kLT_Ambient;
  case NParticle::kLT_Directional:
    return ::kLT_Directional;
  case NParticle::kLT_Point:
    return ::kLT_Point;
  case NParticle::kLT_Spot:
    return ::kLT_Spot;
  default:
    return ::kLT_Invalid;
  }
}

ELightDistanceAttn
CParticleLightDescription::DetermineAttenuationType(NParticle::ELightFalloff falloff) {
  switch (falloff) {
  case NParticle::kLF_Constant:
    return kLDA_None;
  case NParticle::kLF_Linear:
    return kLDA_Linear;
  case NParticle::kLF_Quadratic:
    return kLDA_Quadratic;
  case NParticle::kLF_Smooth:
    return kLDA_Smooth;
  default:
    return ELightDistanceAttn(-1);
  }
}

void CParticleLightDescription::FixAttenuationType() {
  if (mType == ::kLT_Directional) {
    mAttenuation = kLDA_None;
  }
}

bool CParticleLightDescription::Compile(CBuildContext& ctx, IElement* parent) {
  FixAttenuationType();
  Clamp(mRadius, 0.1f, FLT_MAX);
  Clamp(mFalloffStart, 0.1f, FLT_MAX);
  if (mFraction.get() != nullptr) {
    Clamp(mFraction, 0.0f, 1.0f);
  }
  if (mType == ::kLT_Spot) {
    Clamp(mInnerAngle, 0.0f, 90.0f);
    Clamp(mOuterAngle, 0.1f, 90.0f);
  }
  return IElement::Compile(ctx, parent);
}
