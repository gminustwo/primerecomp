#include "MetroidPrime/BodyState/CBSLocomotionMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"

const float CBSBiPedLocomotionMP1::skMinMoveVelocity = 0.01f;
const float CBSBiPedLocomotionMP1::skMinWalkPercent = 0.5f;
const float CBSBiPedLocomotionMP1::skMaxWalkPercent = 0.4f;
const float CBSBiPedLocomotionMP1::skMinStateTime = 0.2f;
const float CBSFlyerLocomotionMP1::skMinEffectivePitch = CRelAngle::FromDegrees(10.f).AsRadians();

CBSLocomotionMP1::CBSLocomotionMP1()
: mLocomotionType(pas::kLT_Invalid) {}

void CBSLocomotionMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  mLocomotionType = bc.GetLocomotionType();

  if (bc.CommandMgr().GetCmd(kBSC_MaintainVelocity)) {
    ReStartBodyState(bc, mgr, true);
  } else {
    ReStartBodyState(bc, mgr, false);
  }
}

pas::EAnimationState CBSLocomotionMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                  CStateManager& mgr) {
  const pas::EAnimationState st = GetBodyStateTransition(dt, bc);
  if (st == pas::kAS_Invalid) {
    const float velMag = ApplyLocomotionPhysics(dt, bc, mgr);
    UpdateLocomotionAnimation(dt, velMag, bc, false);
  }

  return st;
}

void CBSLocomotionMP1::Shutdown(CBodyControllerMP1& bc) { bc.MultiplyPlaybackRate(1.f); }

float CBSLocomotionMP1::ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc,
                                               CStateManager& mgr) {
  if (const CPhysicsActorMP1* act = TCastToConstPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    const CBodyStateCmdMgrMP1& cmdMgr = bc.GetCommandMgr();
    const CVector3f& moveVec = cmdMgr.GetMoveVector();
    const CVector3f& faceVec = cmdMgr.GetFaceVector();
    const CVector3f vec =
        close_enough(faceVec, CVector3f::skZeroVector, 0.0001f) ? moveVec : faceVec;

    if (vec.IsNormalizable()) {
      if (IsPitchable()) {
        const CVector3f forward = act->GetTransform().GetColumn(2);
        CVector3f level(forward.GetX(), 0.f, forward.GetZ());
        level.Normalize();
        const CVector3f levelVec(vec.GetX(), 0.f, vec.GetZ());
        bc.FaceDirection3D(mgr, levelVec, level, dt);

        CVector3f pitched(forward.GetX(), vec.GetY(), forward.GetZ());
        pitched.Normalize();
        if (!close_enough(level, pitched, 0.0001f)) {
          pitched = CVector3f::Slerp(
              level, pitched,
              CRelAngle::FromRadians(rstl::min_val(CVector3f::GetAngleDiff(vec, levelVec),
                                                   bc.GetBodyStateInfo().GetMaximumPitch())));
        }
        bc.FaceDirection3D(mgr, pitched, forward, dt);

        const CVector3f right = -act->GetTransform().GetColumn(0);
        bc.FaceDirection3D(mgr, CVector3f(right.GetX(), 0.f, right.GetZ()), right, dt);
      } else if (bc.Get_x4c0() == 0 || IsMoving()) {
        bc.FaceDirection(mgr, vec.AsNormalized(), dt);
      }
    }

    return __builtin_fminf(moveVec.Magnitude(), 1.f);
  }

  return 0.f;
}

void CBSLocomotionMP1::ReStartBodyState(CBodyControllerMP1& bc, CStateManager& mgr,
                                        bool maintainVel) {
  UpdateLocomotionAnimation(0.f, maintainVel ? GetStartVelocityMagnitude(bc, mgr) : 0.f, bc, true);
}

float CBSLocomotionMP1::GetStartVelocityMagnitude(CBodyControllerMP1& bc,
                                                  CStateManager& mgr) const {
  if (const CPhysicsActorMP1* act = TCastToConstPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    const float velocityMag = act->GetSpeed(mgr);
    const float maxSpeed = bc.GetBodyStateInfo().GetMaxSpeed();
    float ret = maxSpeed > 0.f ? velocityMag / maxSpeed : 0.f;
    ret = __builtin_fminf(ret, 1.f);
    return ret;
  }
  return 0.f;
}

float CBSLocomotionMP1::ComputeWeightPercentage(const rstl::pair< int, float >& a,
                                                const rstl::pair< int, float >& b, float f) const {
  const float range = b.second - a.second;
  if (range > __FLT_EPSILON__) {
    return rstl::max_val(__builtin_fminf((f - a.second) / range, 1.f), 0.f);
  }
  return 0.f;
}

void CBSLocomotionMP1::FindBestAnimation(const CActorMP1& actor, const CAnimDataMP1& animData,
                                         const CPASAnimParmData& parms, CPASSearchResult& result) {
  result = animData.FindBestPASAnimation(parms, -1);
}

pas::EAnimationState CBSLocomotionMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) {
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
    cmdMgr.ClearLocomotionCmds();
  } else {
    if (cmdMgr.GetCmd(kBSC_Slide)) {
      return pas::kAS_Slide;
    }
    if (cmdMgr.GetCmd(kBSC_Generate)) {
      return pas::kAS_Generate;
    }
    if (cmdMgr.GetCmd(kBSC_MeleeAttack)) {
      return pas::kAS_MeleeAttack;
    }
    if (cmdMgr.GetCmd(kBSC_ProjectileAttack)) {
      return pas::kAS_ProjectileAttack;
    }
    if (cmdMgr.GetCmd(kBSC_LoopAttack)) {
      return pas::kAS_LoopAttack;
    }
    if (cmdMgr.GetCmd(kBSC_LoopReaction)) {
      return pas::kAS_LoopReaction;
    }
    if (cmdMgr.GetCmd(kBSC_Jump)) {
      return pas::kAS_Jump;
    }
    if (cmdMgr.GetCmd(kBSC_Taunt)) {
      return pas::kAS_Taunt;
    }
    if (cmdMgr.GetCmd(kBSC_Step)) {
      return pas::kAS_Step;
    }
    if (cmdMgr.GetCmd(kBSC_Cover)) {
      return pas::kAS_Cover;
    }
    if (cmdMgr.GetCmd(kBSC_WallHang)) {
      return pas::kAS_WallHang;
    }
    if (cmdMgr.GetCmd(kBSC_Scripted)) {
      return pas::kAS_Scripted;
    }
    if (!cmdMgr.GetMoveVector().IsNonZero()) {
      if (cmdMgr.GetFaceVector().IsNonZero()) {
        if (!IsMoving()) {
          return pas::kAS_Turn;
        }
      }
    }
    if (mLocomotionType != bc.GetLocomotionType()) {
      return pas::kAS_Locomotion;
    }
  }

  return pas::kAS_Invalid;
}

CBSBiPedLocomotionMP1::CBSBiPedLocomotionMP1(CActorMP1& actor)
: mAnims(14, rstl::reserved_vector< TAnim, 8 >(8, TAnim(0, 0.f)))
, mAnim(pas::kLA_Invalid)
, mPrimeTime(0.f) {
  const CAnimDataMP1& animData = *actor.GetAnimationData();
  for (int i = 0; i < 14; ++i) {
    for (int j = 0; j < 8; ++j) {
      const CPASAnimParmData parms(pas::kAS_Locomotion, CPASAnimParm::FromEnum(j),
                                   CPASAnimParm::FromEnum(i));
      const CPASSearchResult best = animData.FindBestPASAnimation(parms, -1);
      float avgVel = 0.f;
      if (best.second != -1) {
        avgVel = actor.GetAverageAnimVelocity(best.second);
        avgVel = j != 0 ? avgVel : 0.f;
      }
      mAnims[i][j] = rstl::pair< int, float >(best.second, avgVel);
    }
  }
}

float CBSBiPedLocomotionMP1::GetLocomotionSpeed(pas::ELocomotionType type,
                                                pas::ELocomotionAnim anim) const {
  return GetLocoAnimation(type, anim).second;
}

void CBSBiPedLocomotionMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  mPrimeTime = 0.f;
  CBSLocomotionMP1::Start(bc, mgr);
}

pas::EAnimationState CBSBiPedLocomotionMP1::UpdateBody(float dt, CBodyControllerMP1& bc,
                                                       CStateManager& mgr) {
  if (mPrimeTime < skMinStateTime) {
    mPrimeTime += dt;
  }
  return CBSLocomotionMP1::UpdateBody(dt, bc, mgr);
}

float CBSBiPedLocomotionMP1::UpdateLocomotionAnimation(float dt, float velMag,
                                                       CBodyControllerMP1& bc, bool init) {
  float ret = 1.f;

  if (init || mPrimeTime >= skMinStateTime) {
    const pas::ELocomotionAnim anim = init ? pas::kLA_Invalid : mAnim;
    const float maxSpeed = velMag * GetLocomotionSpeed(mLocomotionType, pas::kLA_Run);
    if (IsStrafing(bc) && velMag >= skMinMoveVelocity) {
      ret = UpdateStrafe(velMag, bc, anim);
    } else if (maxSpeed < skMinMoveVelocity) {
      if (anim != pas::kLA_Idle || init) {
        if (!bc.GetBodyStateInfo().GetLocoAnimChangeAtEndOfAnimOnly() ||
            bc.GetAnimTimeRemainingAllowIgnoreLooping() <= dt || init) {
          const rstl::pair< int, float >& best = GetLocoAnimation(mLocomotionType, pas::kLA_Idle);
          if (bc.GetCurrentAnimId() != best.first) {
            bc.SetCurrentAnimation(
                CAnimPlaybackParmsMP1(best.first, CAnimPlaybackParmsMP1::kL_Yes, false));
            mPrimeTime = 0.f;
          }
          mAnim = pas::kLA_Idle;
        }
      }
    } else {
      const rstl::pair< int, float >& best = GetLocoAnimation(mLocomotionType, pas::kLA_Walk);
      if (maxSpeed < best.second) {
        ret = UpdateWalk(maxSpeed, bc, anim);
      } else {
        ret = UpdateRun(maxSpeed, bc, anim);
      }
    }
  }

  return ret;
}

const rstl::pair< int, float >&
CBSBiPedLocomotionMP1::GetLocoAnimation(pas::ELocomotionType type,
                                        pas::ELocomotionAnim anim) const {
  return mAnims[static_cast< int >(type)][static_cast< int >(anim)];
}

bool CBSBiPedLocomotionMP1::IsStrafing(CBodyControllerMP1& bc) const {
  const CBodyStateCmdMgrMP1& cmdMgr = bc.GetCommandMgr();
  const CVector3f& moveVec = cmdMgr.GetMoveVector();
  const CVector3f& faceVec = cmdMgr.GetFaceVector();
  return !close_enough(moveVec, CVector3f::skZeroVector, 0.0001f) &&
         !close_enough(faceVec, CVector3f::skZeroVector, 0.0001f);
}

float CBSBiPedLocomotionMP1::UpdateStrafe(float vel, CBodyControllerMP1& bc,
                                          pas::ELocomotionAnim anim) {
  static const pas::ELocomotionAnim strafes[6] = {
      pas::kLA_StrafeLeft, pas::kLA_StrafeRight, pas::kLA_StrafeUp,
      pas::kLA_StrafeDown, pas::kLA_Walk,        pas::kLA_BackUp,
  };

  if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    CVector3f localVec = bc.GetCommandMgr().GetMoveVector();
    localVec = act->GetTransform().TransposeRotate(localVec);
    const CVector3f localVecSq = CVector3f::ByElementMultiply(localVec, localVec);
    int maxComp = 0;
    for (int i = 0; i < 3; ++i) {
      if (localVecSq[i] >= localVecSq[maxComp]) {
        maxComp = i;
      }
    }

    const int side = localVec[maxComp] > 0.f ? 0 : 1;
    const int strafeKey = maxComp * 2 + side;
    const pas::ELocomotionAnim strafeType = strafes[strafeKey];
    const float rate = vel * GetLocomotionSpeed(mLocomotionType, strafeType);
    if (anim != strafeType) {
      const rstl::pair< int, float >& strafe = GetLocoAnimation(mLocomotionType, strafeType);
      if (bc.GetCurrentAnimId() != strafe.first) {
        bc.SetCurrentAnimation(
            CAnimPlaybackParmsMP1(strafe.first, CAnimPlaybackParmsMP1::kL_Yes, false));
        mPrimeTime = 0.f;
      }
      mAnim = strafeType;
    }

    const rstl::pair< int, float >& idle = GetLocoAnimation(mLocomotionType, pas::kLA_Idle);
    const rstl::pair< int, float >& strafe = GetLocoAnimation(mLocomotionType, strafeType);
    const float perc = rstl::max_val(skMinWalkPercent, ComputeWeightPercentage(idle, strafe, rate));
    bc.MultiplyPlaybackRate(perc);
  }

  return 1.f;
}

float CBSBiPedLocomotionMP1::UpdateWalk(float vel, CBodyControllerMP1& bc,
                                        pas::ELocomotionAnim anim) {
  if (anim != pas::kLA_Walk) {
    const rstl::pair< int, float >& walk = GetLocoAnimation(mLocomotionType, pas::kLA_Walk);
    if (bc.GetCurrentAnimId() != walk.first) {
      bc.SetCurrentAnimation(
          CAnimPlaybackParmsMP1(walk.first, CAnimPlaybackParmsMP1::kL_Yes, false));
      mPrimeTime = 0.f;
    }
    mAnim = pas::kLA_Walk;
  }

  const rstl::pair< int, float >& idle = GetLocoAnimation(mLocomotionType, pas::kLA_Idle);
  const rstl::pair< int, float >& walk = GetLocoAnimation(mLocomotionType, pas::kLA_Walk);
  const float perc = rstl::max_val(skMinWalkPercent, ComputeWeightPercentage(idle, walk, vel));
  bc.MultiplyPlaybackRate(perc);
  return perc;
}

float CBSBiPedLocomotionMP1::UpdateRun(float vel, CBodyControllerMP1& bc,
                                       pas::ELocomotionAnim anim) {
  const rstl::pair< int, float >& walk = GetLocoAnimation(mLocomotionType, pas::kLA_Walk);
  const rstl::pair< int, float >& run = GetLocoAnimation(mLocomotionType, pas::kLA_Run);
  const float perc = ComputeWeightPercentage(walk, run, vel);
  const int walkAnim = walk.first;
  const int runAnim = run.first;
  float rate;

  if (perc < skMaxWalkPercent) {
    rate = walk.second > 0.f ? vel / walk.second : 1.f;
    if (anim != pas::kLA_Walk && bc.GetCurrentAnimId() != walkAnim) {
      bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(walkAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
      mPrimeTime = 0.f;
    }
    bc.MultiplyPlaybackRate(rate);
    mAnim = pas::kLA_Walk;
  } else {
    rate = __builtin_fminf(vel / run.second, 1.f);
    if (anim != pas::kLA_Run && bc.GetCurrentAnimId() != runAnim) {
      bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(runAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
      mPrimeTime = 0.f;
    }
    bc.MultiplyPlaybackRate(rate);
    mAnim = pas::kLA_Run;
  }

  return rate;
}

CBSRestrictedLocomotionMP1::CBSRestrictedLocomotionMP1(CActorMP1& actor)
: mAnims(14, -1)
, mAnim(pas::kLA_Invalid) {
  const CAnimDataMP1& animData = *actor.GetAnimationData();
  for (int i = 0; i < 14; ++i) {
    CPASAnimParmData parms(pas::kAS_Locomotion, CPASAnimParm::FromEnum(0),
                           CPASAnimParm::FromEnum(i));
    const CPASSearchResult best = animData.FindBestPASAnimation(parms, -1);
    mAnims[i] = best.second;
  }
}

float CBSRestrictedLocomotionMP1::UpdateLocomotionAnimation(float dt, float velMag,
                                                            CBodyControllerMP1& bc, bool init) {
  const pas::ELocomotionAnim anim = init ? pas::kLA_Invalid : mAnim;
  if (anim != pas::kLA_Idle) {
    const int newAnim = mAnims[static_cast< int >(mLocomotionType)];
    if (newAnim != bc.GetCurrentAnimId()) {
      bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(newAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
    }
    mAnim = pas::kLA_Idle;
  }

  return 1.f;
}

CBSFlyerLocomotionMP1::CBSFlyerLocomotionMP1(CActorMP1& actor, const bool pitchable)
: CBSBiPedLocomotionMP1(actor)
, mPitchable(pitchable) {}

float CBSFlyerLocomotionMP1::ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc,
                                                    CStateManager& mgr) {
  const float ret = CBSLocomotionMP1::ApplyLocomotionPhysics(dt, bc, mgr);

  if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    if (__builtin_fabsf(bc.GetCommandMgr().GetMoveVector().GetY()) > 0.01f &&
        (!mPitchable || bc.GetBodyStateInfo().GetMaximumPitch() < skMinEffectivePitch)) {
      const float maxSpeed = bc.GetBodyStateInfo().GetMaxSpeed();
      CVector3f dir(-0.f, dt * (maxSpeed * bc.GetCommandMgr().GetMoveVector().GetY()), 0.f);
      CVector3f impulse = act->GetMoveToORImpulseWR(mgr, dir, dt);
      act->ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
    }
  }

  return ret;
}

CBSWallWalkerLocomotionMP1::CBSWallWalkerLocomotionMP1(CActorMP1& actor)
: CBSBiPedLocomotionMP1(actor) {}

float CBSWallWalkerLocomotionMP1::ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc,
                                                         CStateManager& mgr) {
  if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    const float maxSpeed = bc.GetBodyStateInfo().GetMaxSpeed();
    const CVector3f scaledMove = bc.CommandMgr().GetMoveVector() * maxSpeed;

    const CVector3f tmp =
        CVector3f::GetAngleDiff(bc.CommandMgr().GetFaceVector(), scaledMove) < CMath::skPi / 2.f
            ? scaledMove
            : bc.CommandMgr().GetFaceVector();
    if (tmp.IsNormalizable()) {
      bc.FaceDirection3D(mgr, scaledMove.AsNormalized(), act->GetTransform().GetColumn(2), dt);
    }

    const CVector3f moveDt = scaledMove * dt;
    CVector3f moveImpulse =
        act->GetMoveToORImpulseWR(mgr, act->GetTransform().TransposeRotate(moveDt), dt);
    CVector3f impulse;
    impulse = act->GetMass(mgr) > __FLT_EPSILON__ ? moveImpulse / act->GetMass(mgr)
                                                  : CVector3f(-0.f, 0.f, act->GetSpeed(mgr));

    if (maxSpeed > __FLT_EPSILON__) {
      return __builtin_fminf(impulse.Magnitude() / maxSpeed, 1.f);
    }
  }

  return 0.f;
}

CBSAiMovedFlyerLocomotionMP1::CBSAiMovedFlyerLocomotionMP1(CActorMP1& actor)
: CBSBiPedLocomotionMP1(actor) {}

float CBSAiMovedFlyerLocomotionMP1::ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc,
                                                           CStateManager& mgr) {
  if (TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    bc.FaceDirection(mgr, bc.CommandMgr().GetFaceVector(), dt);
  }

  return 0.f;
}

float CBSAiMovedFlyerLocomotionMP1::UpdateLocomotionAnimation(float dt, float velMag,
                                                              CBodyControllerMP1& bc, bool init) {

  static const pas::ELocomotionAnim runStrafes[6] = {
      pas::kLA_StrafeLeft, pas::kLA_StrafeRight, pas::kLA_StrafeUp,
      pas::kLA_StrafeDown, pas::kLA_Run,         pas::kLA_BackUp,
  };

  if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(&bc.GetOwner())) {
    pas::ELocomotionAnim strafeType = pas::kLA_Idle;
    const CBodyStateCmdMgrMP1& cmdMgr = bc.GetCommandMgr();
    if (cmdMgr.GetMoveVector().IsNormalizable()) {
      CVector3f localVec = act->GetTransform().TransposeRotate(cmdMgr.GetMoveVector());
      CVector3f localVecSq = CVector3f::ByElementMultiply(localVec, localVec);
      int maxComp = 0;
      for (int i = 0; i < 3; ++i) {
        if (localVecSq[i] >= localVecSq[maxComp]) {
          maxComp = i;
        }
      }

      const int side = localVec[maxComp] > 0.f ? 0 : 1;
      const int strafeKey = maxComp * 2 + side;
      strafeType = runStrafes[strafeKey];
    }

    if (init || strafeType != mAnim) {
      const rstl::pair< int, float >& strafe = GetLocoAnimation(mLocomotionType, strafeType);
      const int anim = strafe.first;
      if (init || bc.GetCurrentAnimId() != anim) {
        bc.SetCurrentAnimation(CAnimPlaybackParmsMP1(anim, CAnimPlaybackParmsMP1::kL_Yes, false));
      }
      mAnim = strafeType;
    }
  }

  return 1.f;
}

CBSFloaterLocomotionMP1::CBSFloaterLocomotionMP1(CActorMP1& actor)
: CBSRestrictedLocomotionMP1(actor) {}

float CBSFloaterLocomotionMP1::ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc,
                                                      CStateManager& mgr) {
  if (CPhysicsActorMP1* act = TCastToPtr< CPhysicsActorMP1 >(bc.GetOwner())) {
    bc.FaceDirection3D(mgr, bc.GetCommandMgr().GetFaceVector(), act->GetTransform().GetColumn(2),
                       dt);
    const float moveSpeed = bc.GetRestrictedFlyerMoveSpeed();
    const float mass = act->GetMass(mgr);
    CVector3f impulse = bc.GetCommandMgr().GetMoveVector() * moveSpeed * mass;
    act->ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
  }

  return 0.f;
}
