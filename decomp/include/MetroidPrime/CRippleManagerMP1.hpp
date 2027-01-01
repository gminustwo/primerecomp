#pragma once

#include "MetroidPrime/CRippleMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The ripples there are: a new one takes the oldest one's place.
class CRippleManagerMP1 {
public:
  CRippleManagerMP1(int maxRipples, float alpha);

  void Init(int maxRipples);
  float RippleTimeRemaining() const;
  bool AreRipplesActive() const;
  void Update(float dt);
  float GetLastRippleDeltaTime(TUniqueId id) const;
  void AddRipple(const CRippleMP1& ripple);

  inline float GetAlpha() const { return mAlpha; }
  inline void SetAlpha(float alpha) { mAlpha = alpha; }

private:
  float mMaxTimeFalloff;
  rstl::vector< CRippleMP1 > mRipples;
  float mAlpha;
};
CHECK_SIZEOF(CRippleManagerMP1, 0x20);
