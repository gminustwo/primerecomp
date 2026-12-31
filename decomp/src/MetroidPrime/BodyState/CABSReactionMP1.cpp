#include "MetroidPrime/BodyState/CABSReactionMP1.hpp"

#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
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

CABSReactionMP1::CABSReactionMP1()
: mWeight(1.f)
, mAnim(-1)
, mType(pas::kART_Invalid)
, mActive(false)
, x15_(false) {}

void CABSReactionMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCAdditiveReactionCmdMP1* cmd = static_cast< const CBCAdditiveReactionCmdMP1* >(
      bc.CommandMgr().GetCmd(kBSC_AdditiveReaction));
  mWeight = cmd->GetWeight();
  mType = cmd->GetType();
  mActive = cmd->GetIsActive();
  x15_ = cmd->Get_x19();

  CPASAnimParmData parms(pas::kAS_AdditiveReaction, CPASAnimParm::FromEnum(mType));
  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  mAnim = best.second;

  if (mAnim != -1) {
    CAnimDataMP1& animData = *bc.GetOwner().AnimationData();
    animData.AddAdditiveAnimation(mAnim, mWeight, mActive, false);
  }
}

pas::EAnimationState CABSReactionMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                 CStateManager& mgr) {
  pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    if (mAnim == -1) {
      return pas::kAS_AdditiveIdle;
    }
    CAnimDataMP1& animData = *bc.GetOwner().AnimationData();
    const bool active = mActive;
    if (active || x15_) {
      if (bc.CommandMgr().GetCmd(kBSC_StopReaction)) {
        StopAdditiveAnim(bc);
        st = pas::kAS_AdditiveIdle;
      }
    }
    if (!active) {
      if (animData.IsAdditiveAnimationActive(mAnim)) {
        if (close_enough(animData.GetSecondaryTimeRemaining(mAnim), 0.f)) {
          StopAdditiveAnim(bc);
          st = pas::kAS_AdditiveIdle;
        }
      } else {
        st = pas::kAS_AdditiveIdle;
      }
    }
  }
  return st;
}

void CABSReactionMP1::StopAdditiveAnim(CBodyControllerMP1& bc) {
  if (mAnim != -1) {
    bc.GetOwner().AnimationData()->DelAdditiveAnimation(mAnim);
    mAnim = -1;
  }
}

void CABSReactionMP1::Shutdown(CBodyControllerMP1& bc) { StopAdditiveAnim(bc); }

bool CABSReactionMP1::HasUnFreezeAnimation(CBodyControllerMP1& bc) {
  const CPASAnimParmData parms(pas::kAS_AdditiveReaction,
                               CPASAnimParm::FromEnum(pas::kART_IceBreakout));
  return bc.GetAnimData()->FindFirstPASAnimation(parms, 1.f).first > 0.f;
}

pas::EAnimationState CABSReactionMP1::GetBodyStateTransition(float dt,
                                                             CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();

  const CBCAdditiveReactionCmdMP1* cmd = static_cast< const CBCAdditiveReactionCmdMP1* >(
      bc.CommandMgr().GetCmd(kBSC_AdditiveReaction));
  if (cmd != nullptr && cmd->GetType() == pas::kART_IceBreakout)
    return pas::kAS_AdditiveReaction;

  return pas::kAS_Invalid;
}
