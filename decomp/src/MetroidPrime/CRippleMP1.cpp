#include "MetroidPrime/CRippleMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"

const float CRippleMP1::kDefaultScale = 0.5f;

CRippleMP1::CRippleMP1(TUniqueId id, const CVector3f& center, float intensity)
: mId(id)
, mTime(0.f)
, mCenter(center)
, mTimeFalloff(2.f)
, mDistFalloff(12.f)
, mFrequency(3.f)
, mAmplitude(0.25f)
, mLookupAmplitude(0.0009803922f)
, mOoTimeFalloff(0.f)
, mOoDistFalloff(0.f)
, mOoPhase(0.f)
, mPhase(0.f)
, mLookupPhase(0.f)
, mFreqTableIndex(CFluidPlaneManagerMP1::GetFreqTableIndex(intensity)) {
  if (!(intensity < 0.f || intensity > 1.f)) {
    static CRandom16 sRippleRandom(0xABBA);
    const float rippleFactor = sRippleRandom.Float();
    float scale = (rippleFactor - 0.5f) * intensity * 2.f * 0.1f + intensity;
    if (scale < 0.f) {
      scale = 0.f;
    } else if (scale > 1.f) {
      scale = 1.f;
    }
    scale *= 2.f;
    mTimeFalloff = scale * 0.5f + 1.5f;
    mDistFalloff = scale * 4.f + 8.f;
    mFrequency = scale + 2.f;
    mAmplitude = scale * 0.15f + 0.099999994f;
    mLookupAmplitude = mAmplitude / 255.f;
  }
  mOoTimeFalloff = 1.f / mTimeFalloff;
  mOoDistFalloff = 1.f / mDistFalloff;
  mOoPhase = mDistFalloff / 2.5f;
  mPhase = 1.f / mOoPhase;
  mLookupPhase = mPhase * 256.f;
}
