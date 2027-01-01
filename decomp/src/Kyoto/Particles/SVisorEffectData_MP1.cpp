#include "Kyoto/Particles/SVisorEffectData_MP1.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "Kyoto/Particles/SVisorEffectDataDescription_MP1.hpp"

SVisorEffectData_MP1::SVisorEffectData_MP1(const CColor4f& outerTint, const CColor4f& innerTint, const CColor4f& tint,
                                           float bloomScale, float splatSize1, float splatSize2, int duration)
: mOuterTint(outerTint)
, mInnerTint(innerTint)
, mTint(tint)
, mBloomScale(bloomScale)
, mSplatSize1(splatSize1)
, mSplatSize2(splatSize2)
, mDuration(duration) {}

// The game inlines this; the name is a guess.
static inline CColor4f ToColor4f(const CColor4f16& color) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

void SVisorEffectData_MP1::ExtractCurrentData(const NEvaluator::CVarContext& ctx, int time,
                                              const SVisorEffectDataDescription_MP1& description,
                                              rstl::optional_object< SVisorEffectData_MP1 >& out) {
  CColor4f16 outerTint = CColor4f16::White();
  if (description.mOuterTint.get() != nullptr) {
    description.mOuterTint->GetValue(ctx, time, outerTint);
  }
  CColor4f16 innerTint = CColor4f16::White();
  if (description.mInnerTint.get() != nullptr) {
    description.mInnerTint->GetValue(ctx, time, innerTint);
  }
  CColor4f16 tint = CColor4f16::White();
  if (description.mTint.get() != nullptr) {
    description.mTint->GetValue(ctx, time, tint);
  }
  float bloomScale = 1.f;
  if (description.mBloomScale.get() != nullptr) {
    description.mBloomScale->GetValue(ctx, time, bloomScale);
  }
  out = SVisorEffectData_MP1(
      ToColor4f(outerTint), ToColor4f(innerTint), ToColor4f(tint), bloomScale,
      description.mSplatSize1.valid() ? *description.mSplatSize1 : CParticleValues::skVisorEffectParticleMinScale,
      description.mSplatSize2.valid() ? *description.mSplatSize2 : CParticleValues::skVisorEffectParticleMaxScale,
      description.mDuration.valid() ? *description.mDuration : CParticleValues::skVisorEffectOverrideTimeTicks);
}
