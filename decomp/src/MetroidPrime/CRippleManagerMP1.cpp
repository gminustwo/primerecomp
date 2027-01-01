#include "MetroidPrime/CRippleManagerMP1.hpp"

#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "rstl/algorithm.hpp"

CRippleManagerMP1::CRippleManagerMP1(int maxRipples, float alpha)
: mMaxTimeFalloff(0.f), mAlpha(alpha) {
  Init(maxRipples);
}

void CRippleManagerMP1::Init(int maxRipples) {
  mRipples.resize(maxRipples, CRippleMP1());
  for (auto it = mRipples.begin(); it != mRipples.end(); ++it) {
    it->SetTime(CFluidPlaneManagerMP1::kOldestTime);
  }
}

float CRippleManagerMP1::RippleTimeRemaining() const {
  float remaining = 0.f;
  for (const CRippleMP1& ripple : mRipples) {
    remaining = rstl::max_val(ripple.GetTimeFalloff() - ripple.GetTime(), remaining);
  }
  return remaining;
}

bool CRippleManagerMP1::AreRipplesActive() const {
  for (const CRippleMP1& ripple : mRipples) {
    if (ripple.GetTime() < ripple.GetTimeFalloff()) {
      return true;
    }
  }
  return false;
}

void CRippleManagerMP1::Update(float dt) {
  for (auto it = mRipples.begin(); it != mRipples.end(); ++it) {
    it->SetTime(it->GetTime() + dt);
    if (it->GetTime() > CFluidPlaneManagerMP1::kOldestTime) {
      it->SetTime(CFluidPlaneManagerMP1::kOldestTime);
    }
  }
}

float CRippleManagerMP1::GetLastRippleDeltaTime(TUniqueId id) const {
  float time = CFluidPlaneManagerMP1::kOldestTime;
  for (auto it = mRipples.begin(); it != mRipples.end(); ++it) {
    if (id == it->GetUniqueId() && time > it->GetTime()) {
      time = it->GetTime();
    }
  }
  return time;
}

void CRippleManagerMP1::AddRipple(const CRippleMP1& ripple) {
  float maxTime = 0.f;
  auto oldest = mRipples.end();
  for (auto it = mRipples.begin(); it != mRipples.end(); ++it) {
    if (it->GetTime() == CFluidPlaneManagerMP1::kOldestTime) {
      oldest = it;
      break;
    }
    if (it->GetTime() > maxTime) {
      oldest = it;
      maxTime = it->GetTime();
    }
  }
  if (oldest != mRipples.end()) {
    *oldest = ripple;
    oldest->SetTime(0.f);
    mMaxTimeFalloff = rstl::max_val(ripple.GetTimeFalloff(), mMaxTimeFalloff);
  }
}
