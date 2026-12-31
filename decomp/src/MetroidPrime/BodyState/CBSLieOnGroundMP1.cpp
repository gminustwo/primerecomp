#include "MetroidPrime/BodyState/CBSLieOnGroundMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSLieOnGroundMP1::CBSLieOnGroundMP1(const CActorMP1& actor)
: mHasGroundHit(false) {
  mHasGroundHit = actor.GetAnimationData()->HasAnimState(pas::kAS_GroundHit);
}

void CBSLieOnGroundMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  int fallState = bc.GetFallState();

  const CPASAnimParmData parms(pas::kAS_LieOnGround, CPASAnimParm::FromEnum(fallState));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  if (best.first > 0.f) {
    bc.SetCurrentAnimation(
        CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_Yes, false));
  } else {
    bc.EnableAnimation(false);
  }
}

pas::EAnimationState CBSLieOnGroundMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                   CStateManager& mgr) {
  return GetBodyStateTransition(dt, bc);
}

void CBSLieOnGroundMP1::Shutdown(CBodyControllerMP1& bc) { bc.EnableAnimation(true); }

pas::EAnimationState CBSLieOnGroundMP1::GetBodyStateTransition(float dt,
                                                               CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();

  if (commandMgr.GetCmd(kBSC_Die)) {
    return pas::kAS_Death;
  }
  if (mHasGroundHit && commandMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_GroundHit;
  }
  if (!commandMgr.GetCmd(kBSC_Locomotion) && commandMgr.GetCmd(kBSC_Getup)) {
    return pas::kAS_Getup;
  }
  return pas::kAS_Invalid;
}
