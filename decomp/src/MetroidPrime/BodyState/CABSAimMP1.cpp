#include "MetroidPrime/BodyState/CABSAimMP1.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"

CABSAimMP1::CABSAimMP1()
: mNeedsIdle(false)
, mHWeight(0.f)
, mHWeightVel(0.f)
, mVWeight(0.f)
, mVWeightVel(0.f) {}

bool CABSAimMP1::CanUseGrids() const {
  return mGrid.mAnim != -1 && mGrid.mParameterX != -1 && mGrid.mParameterY != -1;
}

void CABSAimMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CAnimDataMP1* const animData = bc.GetAnimData();
  CChar* const character = bc.GetOwner().Character();
  rstl::intrusive_ptr< CCharSolver > solver;
  if (bc.CommandMgr().GetAdditiveAimSolver() != 0) {
    solver = character->GetProceduralByHash(bc.CommandMgr().GetAdditiveAimSolver());
  }
  if (solver.get() != nullptr) {
    solver->Start();
  }

  const CPASAnimState* const aimState = animData->GetAnimState(pas::kAS_AdditiveAim);
  for (int i = 0; i < 4; ++i) {
    const CPASAnimParmData parms(pas::kAS_AdditiveAim, CPASAnimParm::FromEnum(i));
    const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
    mAnims[i] = best.second;
    mAngles[i] = aimState->GetAnimParmDataByIndex(best.mIndex, 1).GetReal32Value() * 0.0174532925f;
  }

  if (character) {
    if (mGrid.mAnim == -1) {
      mGrid.mLocomotionAnim = bc.GetBodyStateInfo().GetCurrentState()->LookupLocomotionAnim();
      mGrid.mLocomotionType = bc.GetLocomotionType();
      const CPASAnimParmData parms(pas::kAS_AdditiveAimGrid,
                                   CPASAnimParm::FromEnum(mGrid.mLocomotionAnim),
                                   CPASAnimParm::FromEnum(mGrid.mLocomotionType));
      const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
      if (best.first > 0.f) {
        mGrid.mAnim = best.second;
      } else {
        const rstl::optional_object< int > anim =
            character->GetInfo()->GetAnimIdByNameHash(string_hashed_case_l("Aim").GetHash());
        if (anim.valid()) {
          mGrid.mAnim = *anim;
        }
      }
    }
    if (mGrid.mParameterX == -1) {
      mGrid.mParameterX = character->GetNodeIdByName(string_hashed_case_l("AimX"), NAnim::kAS_Any);
      if (mGrid.mParameterX == -1) {
        mGrid.mParameterX =
            character->GetNodeIdByName(string_hashed_case_l("Aim.X"), NAnim::kAS_Any);
      }
    }
    if (mGrid.mParameterY == -1) {
      mGrid.mParameterY = character->GetNodeIdByName(string_hashed_case_l("AimY"), NAnim::kAS_Any);
      if (mGrid.mParameterY == -1) {
        mGrid.mParameterY =
            character->GetNodeIdByName(string_hashed_case_l("Aim.Y"), NAnim::kAS_Any);
      }
    }
  }

  if (CanUseGrids()) {
    if (character) {
      character->GetReal32Value(mGrid.mParameterX, mHWeight);
      character->GetReal32Value(mGrid.mParameterY, mVWeight);
      character->PlayAnimation(CAnimPlaybackParms(mGrid.mAnim, true));
    }
  } else {
    const CAnimDataMP1* const ownerAnim = bc.GetOwner().GetAnimationData();
    mHWeight = -ownerAnim->GetAdditiveAnimationWeight(mAnims[0]);
    mHWeight += ownerAnim->GetAdditiveAnimationWeight(mAnims[1]);
    mVWeight = -ownerAnim->GetAdditiveAnimationWeight(mAnims[3]);
    mVWeight += ownerAnim->GetAdditiveAnimationWeight(mAnims[2]);
  }

  mNeedsIdle = false;
  if (bc.CommandMgr().GetCmd(kBSC_AdditiveIdle)) {
    mNeedsIdle = true;
  }
}

pas::EAnimationState CABSAimMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  static const float maximumVelocity = 3.f;
  static const float maximumAcceleration = 10.f;

  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st != pas::kAS_Invalid) {
    return st;
  }

  CChar* const character = bc.GetOwner().Character();
  rstl::intrusive_ptr< CCharSolver > solver;
  if (character && bc.CommandMgr().GetAdditiveAimSolver() != 0) {
    solver = character->GetProceduralByHash(bc.CommandMgr().GetAdditiveAimSolver());
  }

  if (CanUseGrids()) {
    const pas::ELocomotionAnim locomotionAnim =
        bc.GetBodyStateInfo().GetCurrentState()->LookupLocomotionAnim();
    const pas::ELocomotionType locomotionType = bc.GetLocomotionType();
    if (mGrid.mLocomotionAnim != locomotionAnim || mGrid.mLocomotionType != locomotionType) {
      mGrid.mLocomotionAnim = locomotionAnim;
      mGrid.mLocomotionType = locomotionType;
      const CPASAnimParmData parms(pas::kAS_AdditiveAimGrid,
                                   CPASAnimParm::FromEnum(mGrid.mLocomotionAnim),
                                   CPASAnimParm::FromEnum(mGrid.mLocomotionType));
      const CPASSearchResult best = bc.FindBestAnimation(parms, bc.GetOwner().Area()->Random());
      if (best.first > 0.f) {
        mGrid.mAnim = best.second;
        character->PlayAnimation(CAnimPlaybackParms(mGrid.mAnim, true));
      }
    }
  }

  if (solver.get() == nullptr) {
    const CVector3f target = bc.CommandMgr().GetAdditiveTargetVector();
    if (target.IsNormalizable()) {
      const float hAngle =
          CMath::Clamp(-mAngles[0], atan2f(-target.GetX(), target.GetZ()), mAngles[1]);
      float velocity = CMath::Clamp(
          -maximumVelocity, (hAngle * 0.63661975f - mHWeight) * 0.25f / dt, maximumVelocity);
      mHWeightVel += dt * CMath::Clamp(-maximumAcceleration, (velocity - mHWeightVel) / dt,
                                       maximumAcceleration);

      const float level =
          CMath::SqrtF(target.GetZ() * target.GetZ() + target.GetX() * target.GetX());
      const float vAngle = CMath::Clamp(-mAngles[3], atan2f(target.GetY(), level), mAngles[2]);
      velocity = CMath::Clamp(-maximumVelocity, (vAngle * 0.63661975f - mVWeight) * 0.25f / dt,
                              maximumVelocity);
      mVWeightVel += dt * CMath::Clamp(-maximumAcceleration, (velocity - mVWeightVel) / dt,
                                       maximumAcceleration);

      const float hWeight = dt * mHWeightVel + mHWeight;
      const float vWeight = dt * mVWeightVel + mVWeight;
      if (CanUseGrids()) {
        if (character) {
          character->SetReal32Value(mGrid.mParameterX, hWeight);
          character->SetReal32Value(mGrid.mParameterY, vWeight);
        }
      } else {
        CAnimDataMP1& animData = *bc.GetOwner().AnimationData();
        if (hWeight != mHWeight) {
          if (__builtin_fabsf(mHWeight) > 0.f && mHWeight * hWeight <= 0.f) {
            animData.DelAdditiveAnimation(mAnims[mHWeight < 0.f ? 0 : 1]);
          }
          if (__builtin_fabsf(hWeight) > 0.f) {
            animData.AddAdditiveAnimation(mAnims[hWeight < 0.f ? 0 : 1], __builtin_fabsf(hWeight),
                                          true, false);
          }
        }
        if (vWeight != mVWeight) {
          if (__builtin_fabsf(mVWeight) > 0.f && mVWeight * vWeight <= 0.f) {
            animData.DelAdditiveAnimation(mAnims[mVWeight > 0.f ? 2 : 3]);
          }
          if (__builtin_fabsf(vWeight) > 0.f) {
            animData.AddAdditiveAnimation(mAnims[vWeight > 0.f ? 2 : 3], __builtin_fabsf(vWeight),
                                          true, false);
          }
        }
      }
      mHWeight = hWeight;
      mVWeight = vWeight;
    }
  }
  return pas::kAS_Invalid;
}

void CABSAimMP1::Shutdown(CBodyControllerMP1& bc) {
  CAnimDataMP1& animData = *bc.GetOwner().AnimationData();
  if (CanUseGrids()) {
    if (CChar* const character = bc.GetOwner().Character()) {
      character->StopAnim(CAnimStopParms(mGrid.mAnim, true, false));
      if (bc.CommandMgr().GetAdditiveAimSolver() != 0) {
        rstl::intrusive_ptr< CCharSolver > solver;
        solver = character->GetProceduralByHash(bc.CommandMgr().GetAdditiveAimSolver());
        if (solver.get() != nullptr) {
          solver->Stop(false);
        }
      }
    }
  } else {
    if (mHWeight != 0.f) {
      animData.DelAdditiveAnimation(mAnims[mHWeight < 0.f ? 0 : 1]);
    }
    if (mVWeight != 0.f) {
      animData.DelAdditiveAnimation(mAnims[mVWeight < 0.f ? 3 : 2]);
    }
  }
}

int CABSAimMP1::GetCurrentAnimId() const {
  if (CanUseGrids()) {
    return mGrid.mAnim;
  }
  if (mHWeight != 0.f) {
    return mAnims[mHWeight < 0.f ? 0 : 1];
  }
  if (mVWeight != 0.f) {
    return mAnims[mVWeight < 0.f ? 3 : 2];
  }
  return -1;
}

pas::EAnimationState CABSAimMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& cmdMgr = bc.CommandMgr();
  if (cmdMgr.GetCmd(kBSC_AdditiveReaction)) {
    return pas::kAS_AdditiveReaction;
  }
  if (cmdMgr.GetCmd(kBSC_AdditiveFlinch)) {
    return pas::kAS_AdditiveFlinch;
  }
  if (cmdMgr.GetCmd(kBSC_AdditiveIdle) || mNeedsIdle) {
    return pas::kAS_AdditiveIdle;
  }
  return pas::kAS_Invalid;
}
