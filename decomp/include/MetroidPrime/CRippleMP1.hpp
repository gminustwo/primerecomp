#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "types.h"

// A ring of waves that spreads on water.
class CRippleMP1 {
public:
  CRippleMP1(TUniqueId id = kInvalidUniqueId, const CVector3f& center = CVector3f::skZeroVector,
             float intensity = 0.f);

  static const float kDefaultScale;

  inline TUniqueId GetUniqueId() const { return mId; }
  inline float GetTime() const { return mTime; }
  inline void SetTime(float time) { mTime = time; }
  inline const CVector3f& GetCenter() const { return mCenter; }
  inline float GetTimeFalloff() const { return mTimeFalloff; }
  inline float GetAmplitude() const { return mAmplitude; }

private:
  TUniqueId mId;
  float mTime;
  CVector3f mCenter;
  float mTimeFalloff;
  float mDistFalloff;
  float mFrequency;
  float mAmplitude;
  float mLookupAmplitude;
  float mOoTimeFalloff;
  float mOoDistFalloff;
  float mOoPhase;
  float mPhase;
  float mLookupPhase;
  uint mFreqTableIndex; // the name is a guess
};
CHECK_SIZEOF(CRippleMP1, 0x40);
