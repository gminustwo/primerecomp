#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "MetroidPrime/Cameras/CCameraShakerData.hpp"
#include "types.h"

class CStateManager;

// A shake that is going on.
class CCameraShaker {
public:
  CCameraShaker(int id, CCameraShakerData&& data);
  CCameraShaker(CCameraShaker&& other) = default;
  CCameraShaker& operator=(CCameraShaker&& other) = default;

  CCameraShakerData::SShake GenerateShake(CStateManager& mgr) const;
  // From 1 where it shakes to 0 at the radius.
  float GetAttenuation(CStateManager& mgr) const;
  static float GetAttenuation(CStateManager& mgr, const CCameraShakerData& data);

  // The game inlines these; the names are guesses.
  inline const CCameraShakerData& GetData() const { return mData; }
  inline int GetId() const { return mId; }
  inline float GetTime() const { return mTime; }
  inline void AdvanceTime(float dt) { mTime += dt; }
  inline CAudioHandle& SoundHandle() { return mSoundHandle; }

private:
  CCameraShakerData mData;
  int mId;
  float mTime;
  CAudioHandle mSoundHandle;
};
CHECK_SIZEOF(CCameraShaker, 0x240);
