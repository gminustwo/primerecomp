#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Turns the actors it is connected to, with everything that stands on them.
class CScriptActorRotateMP1 : public CEntityMP1 {
public:
  CScriptActorRotateMP1(const CEntityInfoMP1& info, const CVector3f& rotation, float maxTime, bool updateActors,
                        bool updateOnCreation, bool turnsSlaves);
  ~CScriptActorRotateMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  void RotatePlatformSlaveList(rstl::vector< CScriptPlatformMP1::SRiders >& slaves, CScriptPlatformMP1* platform,
                               const CTransform4f& xf, CStateManager& mgr);
  void RotatePlatformSlaves(CScriptPlatformMP1* platform, const CTransform4f& xf, CStateManager& mgr);
  void ResetAllSpiderBallWaypoints(CStateManager& mgr);
  void StartRotation(bool atEnd, CStateManager& mgr);

  CVector3f mRotation;
  float mMaxTime;
  float mCurrentTime;
  rstl::vector< rstl::pair< TUniqueId, CTransform4f > > mActors;
  bool mUpdateRotation : 1;
  bool mUpdateSpiderBallWaypoints : 1;
  bool mUpdateActors : 1;
  bool mUpdateOnCreation : 1;
  bool mTurnsSlaves : 1; // new: with the platform's own transform; a guess

  friend struct SScriptActorRotateMP1Layout;
};
struct SScriptActorRotateMP1Layout {
  CHECK_OFFSETOF(CScriptActorRotateMP1, mRotation, 0x1c);
  CHECK_OFFSETOF(CScriptActorRotateMP1, mActors, 0x30);
};
CHECK_SIZEOF(CScriptActorRotateMP1, 0x48);
