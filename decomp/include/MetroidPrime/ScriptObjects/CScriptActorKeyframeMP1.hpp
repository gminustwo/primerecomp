#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Plays an animation on the actors it is connected to, or on an enemy that gets to a waypoint
// connected to it.
class CScriptActorKeyframeMP1 : public CEntityMP1 {
public:
  // The animation has a name now, not a number.
  CScriptActorKeyframeMP1(const CEntityInfoMP1& info, CStringHashedCase animation, bool looping,
                          float lifetime, bool passive, uint fadeOut, float playbackRate);
  ~CScriptActorKeyframeMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void UpdateEntity(TUniqueId id, CStateManager& mgr);

  inline bool IsPassive() const { return mPassive; }
  inline void SetPassive(bool passive) { mPassive = passive; }

private:
  CStringHashedCase mAnimation;
  float mInitialLifetime;
  float mPlaybackRate;
  float mLifetime;
  bool mLooping : 1;
  bool mPassive : 1;
  bool mFadeOut : 1;
  bool mTimedLoop : 1;
  bool mPlaying : 1;

  friend struct SScriptActorKeyframeMP1Layout;
};
CHECK_SIZEOF(CScriptActorKeyframeMP1, 0x50);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptActorKeyframeMP1Layout {
  CHECK_OFFSETOF(CScriptActorKeyframeMP1, mAnimation, 0x20);
  CHECK_OFFSETOF(CScriptActorKeyframeMP1, mInitialLifetime, 0x40);
};
#pragma clang diagnostic pop
