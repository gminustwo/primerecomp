#include "MetroidPrime/BodyState/CBSProjectileAttackMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"

CBSProjectileAttackMP1::CBSProjectileAttackMP1()
: mGridAnim(-1)
, mGridParameter(-1) {}

void CBSProjectileAttackMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CBCProjectileAttackCmdMP1* cmd = static_cast< const CBCProjectileAttackCmdMP1* >(
      bc.CommandMgr().GetCmd(kBSC_ProjectileAttack));

  CActorMP1& actor = bc.GetOwner();
  CVector3f diff = cmd->GetTargetPosition() - actor.GetTranslation();
  CVector3f localDelta = actor.GetTransform().TransposeRotate(diff);

  CAbsAngle angle = CAbsAngle::FromRadians(atan2f(localDelta.GetZ(), -localDelta.GetX()));

  const CPASAnimParmData parms(
      pas::kAS_ProjectileAttack, CPASAnimParm::FromEnum(cmd->GetAttackSeverity()),
      CPASAnimParm::FromReal32(angle.AsDegrees()), CPASAnimParm::FromEnum(bc.GetLocomotionType()));

  const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
  int anim = best.second;
  if (cmd->BlendTwoClosest()) {
    if (CChar* const character = bc.GetOwner().Character()) {
      if (mGridAnim == -1) {
        const rstl::optional_object< int > grid = character->GetInfo()->GetAnimIdByNameHash(
            string_hashed_case_l("ProjectileAttack").GetHash());
        if (grid.valid()) {
          mGridAnim = *grid;
        }
      }
      if (mGridParameter == -1) {
        mGridParameter =
            character->GetNodeIdByName(string_hashed_case_l("ProjectileAttack.X"), NAnim::kAS_Any);
      }
    }
    if (CanUseGrids()) {
      CChar* const character = bc.GetOwner().Character();
      if (!character) {
        return;
      }
      character->SetReal32Value(mGridParameter, angle.AsDegrees());
      anim = mGridAnim;
    } else {
      // Prime 1 blended the two closest animations; all that is left of it is looking them up.
      const CPASSearchResult second = bc.GetAnimData()->FindBestPASAnimation(
          parms, bc.GetOwner().Area()->Random(), best.second);
      const CPASAnimState* const state = bc.GetAnimData()->GetAnimState(pas::kAS_ProjectileAttack);
      const CPASAnimParm bestAngle = state->GetAnimParmDataByIndex(best.mIndex, 1);
      const CPASAnimParm secondAngle = state->GetAnimParmDataByIndex(second.mIndex, 1);
      bestAngle.GetReal32Value();
      secondAngle.GetReal32Value();
    }
  }
  bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(anim, CAnimPlaybackParmsMP1::kL_No, false));
}

bool CBSProjectileAttackMP1::CanUseGrids() const { return mGridAnim != -1 && mGridParameter != -1; }

pas::EAnimationState CBSProjectileAttackMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                        CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
    if (cmdMgr.GetTargetVector().IsNonZero()) {
      bc.FaceDirection(mgr, cmdMgr.GetTargetVector(), dt);
    }
  }
  return st;
}

void CBSProjectileAttackMP1::Shutdown(CBodyControllerMP1& p1) {}

pas::EAnimationState CBSProjectileAttackMP1::GetBodyStateTransition(float dt,
                                                                    CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (cmdMgr.GetCmd(kBSC_Hurled)) {
    return pas::kAS_Hurled;
  }
  if (cmdMgr.GetCmd(kBSC_KnockDown)) {
    return pas::kAS_Fall;
  }
  if (cmdMgr.GetCmd(kBSC_LoopHitReaction)) {
    return pas::kAS_LoopReaction;
  }
  if (cmdMgr.GetCmd(kBSC_KnockBack)) {
    return pas::kAS_KnockBack;
  }
  if (cmdMgr.GetCmd(kBSC_Locomotion)) {
    return pas::kAS_Locomotion;
  }
  if (bc.IsAnimationOver() || cmdMgr.GetCmd(kBSC_NextState)) {
    return pas::kAS_Locomotion;
  }
  return pas::kAS_Invalid;
}

bool CBSProjectileAttackMP1::CanShoot() const { return true; }
