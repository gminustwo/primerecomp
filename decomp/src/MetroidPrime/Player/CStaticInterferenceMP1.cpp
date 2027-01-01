#include "MetroidPrime/Player/CStaticInterferenceMP1.hpp"

#include "Kyoto/Math/CMath.hpp"

extern const TUniqueId kInvalidUniqueId;

CStaticInterferenceMP1::CStaticInterferenceMP1(int sourceCount) { mSources.reserve(sourceCount); }

// Never grows past the room it was made with.
void CStaticInterferenceMP1::AddSource(TUniqueId id, float magnitude, float duration) {
  magnitude = 0.f - magnitude >= 0.f ? 0.f : magnitude;
  magnitude = magnitude + -1.f >= 0.f ? 1.f : magnitude;

  for (int i = 0; i < mSources.size(); ++i) {
    if (mSources[i].mId == id) {
      mSources[i].mMagnitude = magnitude;
      mSources[i].mTimeLeft = duration;
      return;
    }
  }
  if (mSources.size() < mSources.capacity()) {
    mSources.push_back(CStaticInterferenceSourceMP1{id, magnitude, duration});
  }
}

void CStaticInterferenceMP1::RemoveSource(TUniqueId id) {
  for (auto it = mSources.begin(); it != mSources.end(); ++it) {
    if (it->mId == id) {
      mSources.erase(it);
      return;
    }
  }
}

float CStaticInterferenceMP1::GetTotalInterference() const {
  float own = 0.f;
  float other = 0.f;
  for (int i = 0; i < mSources.size(); ++i) {
    const CStaticInterferenceSourceMP1& source = mSources[i];
    if (source.mId == kInvalidUniqueId) {
      own += source.mMagnitude;
    } else {
      other += source.mMagnitude;
    }
  }
  return __builtin_fminf(own + CMath::NeonMin(other, 0.8f), 1.f);
}

void CStaticInterferenceMP1::Update(CStateManager& mgr, float dt) {
  rstl::vector< CStaticInterferenceSourceMP1 > finished;
  finished.reserve(mSources.size());
  for (auto it = mSources.begin(); it != mSources.end(); ++it) {
    if (it->mTimeLeft < 0.f) {
      finished.push_back(*it);
    } else {
      it->mTimeLeft -= dt;
    }
  }
  for (int i = 0; i < finished.size(); ++i) {
    RemoveSource(finished[i].mId);
  }
}
