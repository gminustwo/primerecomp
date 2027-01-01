#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// A point of an enemy's or a platform's way, which also says how to move on from there.
class CScriptWaypointMP1 : public CActorMP1 {
public:
  CScriptWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float speed, float pause,
                     int patternTranslate, int patternOrient, int patternFit, int behavior,
                     int behaviorOrient, int behaviorModifiers, uint animation);
  ~CScriptWaypointMP1() override {}

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

  TUniqueId NextWaypoint(CStateManager& mgr); // one of them, by chance
  TUniqueId FollowWaypoint(CStateManager& mgr) const;

  // The names are the GameCube game's.
  inline float GetSpeed() const { return mSpeed; }
  inline uint GetAnimation() const { return mAnimation; }
  inline float GetPause() const { return mPause; }
  inline uchar GetPatternTranslate() const { return mPatternTranslate; }
  inline uchar GetPatternOrient() const { return mPatternOrient; }
  inline uchar GetPatternFit() const { return mPatternFit; }
  inline uchar GetBehavior() const { return mBehavior; }
  inline uchar GetBehaviorOrient() const { return mBehaviorOrient; }
  inline ushort GetBehaviorModifiers() const { return mBehaviorModifiers; }

private:
  float mSpeed;
  uint mAnimation;
  float mPause;
  uchar mPatternTranslate;
  uchar mPatternOrient;
  uchar mPatternFit;
  uchar mBehavior;
  uchar mBehaviorOrient;
  ushort mBehaviorModifiers;

  friend struct SScriptWaypointMP1Layout;
};
CHECK_SIZEOF(CScriptWaypointMP1, 0x200);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptWaypointMP1Layout {
  CHECK_OFFSETOF(CScriptWaypointMP1, mSpeed, 0x1e8);
  CHECK_OFFSETOF(CScriptWaypointMP1, mBehaviorModifiers, 0x1fa);
};
#pragma clang diagnostic pop
