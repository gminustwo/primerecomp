#include "MetroidPrime/BodyState/CABSFlinchMP1.hpp"

#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CABSFlinchMP1::CABSFlinchMP1()
: mWeight(1.f)
, mAnim(0) {}

void CABSFlinchMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCAdditiveFlinchCmdMP1* cmd =
      static_cast< const CBCAdditiveFlinchCmdMP1* >(bc.CommandMgr().GetCmd(kBSC_AdditiveFlinch));
  mWeight = cmd->GetWeight();

  CPASAnimParmData parms(pas::kAS_AdditiveFlinch);
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  mAnim = best.second;

  CAnimDataMP1& animData = *bc.GetOwner().AnimationData();
  animData.AddAdditiveAnimation(mAnim, mWeight, false, true);
}

pas::EAnimationState CABSFlinchMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                               CStateManager& mgr) {
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    const CAnimDataMP1& animData = *bc.GetOwner().GetAnimationData();
    if (close_enough(animData.GetSecondaryTimeRemaining(mAnim), 0.f)) {
      st = pas::kAS_AdditiveIdle;
    }
  }
  return st;
}

void CABSFlinchMP1::Shutdown(CBodyControllerMP1& bc) {}

pas::EAnimationState CABSFlinchMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
  if (commandMgr.GetCmd(kBSC_AdditiveReaction))
    return pas::kAS_AdditiveReaction;

  return pas::kAS_Invalid;
}
