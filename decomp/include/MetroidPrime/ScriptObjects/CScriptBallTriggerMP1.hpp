#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "types.h"

// Pulls the Morph Ball to a place, and holds it there.
class CScriptBallTriggerMP1 : public CScriptTriggerMP1 {
public:
  CScriptBallTriggerMP1(const CEntityInfoMP1& info, const CVector3f& pos, const CVector3f& scale, float force,
                        float minAngle, float maxDistance, CVector3f forceAngle, bool stopPlayer,
                        bool teleportPlayer);
  ~CScriptBallTriggerMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void InhabitantAdded(CActorMP1& actor, CStateManager& mgr) override;
  void InhabitantExited(CActorMP1& actor, CStateManager& mgr) override;

private:
  float mForce;
  float mMinAngle; // in degrees
  float mMaxDistance;
  CVector3f mForceAngle;
  bool mCanApplyForce : 1; // the name is the GameCube game's: the ball has arrived
  bool mStopPlayer : 1;
  bool mTeleportPlayer : 1; // new, the name is a guess
};
CHECK_SIZEOF(CScriptBallTriggerMP1, 0x2c0);
