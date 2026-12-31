#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"

#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CABSReactionMP1.hpp"
#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CBodyControllerMP1::CBodyControllerMP1(CActorMP1& actor, float turnSpeed,
                                       CBodyStateInfoMP1::EBodyType bodyType)
: mActor(&actor)
, mBodyStateInfo(actor, bodyType)
, mRotation(CQuaternion::sNoRotation)
, mRelativeFaceDirection(kRFD_All)
, mTurnMethod(kTM_RotateBody)
, x4c0_(0)
, mLocomotionType(pas::kLT_Relaxed)
, mFallState(pas::kFS_Zero)
, mBodyType(bodyType)
, mCurrentAnim(-1)
, mTurnSpeed(turnSpeed)
, mAnimationOver(false)
, mActive(false)
, mFrozen(false)
, mHasBeenFrozen(false)
, mPlayDeathAnims(true)
, mIgnoreLooping(false)
, mIntoFreezeDur(0.f)
, mFrozenDur(0.f)
, mBreakoutDur(0.f)
, mTimeFrozen(0.f)
, mBackedUpMomentum(CVector3f::skZeroVector)
, mFireDur(0.f)
, mElectrocutionDur(0.f)
, mTimeOnFire(0.f)
, mTimeElectrocuting(0.f)
, mRestrictedFlyerMoveSpeed(0.f) {
  mBodyStateInfo.SetBodyController(this);
}

void CBodyControllerMP1::Activate(CStateManager& mgr) {
  mActive = true;
  mBodyStateInfo.SetState(
      static_cast< pas::EAnimationState >(mActor->GetAnimationData()->GetDefaultState()));
  mBodyStateInfo.GetCurrentState()->Start(*this, mgr);
  mBodyStateInfo.CurrentAdditiveState()->Start(*this, mgr);
}

void CBodyControllerMP1::Update(float dt, CStateManager& mgr) {
  SetPlaybackRate(1.f);
  if (!mActive) {
    return;
  }
  mAnimationOver = !mActor->AnimationData()->IsAnimTimeRemaining(dt);
  mCommandMgr.BlendSteeringCmds();
  mRotation = CQuaternion::sNoRotation;
  UpdateBody(dt, mgr);
  if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(mActor)) {
    actor->RotateInOneFrameOR(mgr, mRotation, dt);
  }
  mCommandMgr.Reset();
}

void CBodyControllerMP1::SetPlaybackRate(float rate) const {
  mActor->AnimationData()->SetPlaybackRate(rate);
}

void CBodyControllerMP1::UpdateBody(float dt, CStateManager& mgr) {
  UpdateFrozenInfo(dt, mgr);
  if (mFireDur > 0.f) {
    if (mTimeOnFire > mFireDur) {
      mTimeOnFire = 0.f;
      mFireDur = 0.f;
    } else {
      mTimeOnFire += dt;
    }
  } else if (mElectrocutionDur > 0.f) {
    if (mTimeElectrocuting > mElectrocutionDur) {
      mTimeElectrocuting = 0.f;
      mElectrocutionDur = 0.f;
    } else {
      mTimeElectrocuting += dt;
    }
  }

  if (GetPercentageFrozen() < 1.f && mPlayDeathAnims) {
    pas::EAnimationState next = mBodyStateInfo.GetCurrentState()->UpdateBody(dt, *this, mgr);
    if (next != pas::kAS_Invalid) {
      mBodyStateInfo.GetCurrentState()->Shutdown(*this);
      mBodyStateInfo.SetState(next);
      mBodyStateInfo.GetCurrentState()->Start(*this, mgr);
    }
    next = mBodyStateInfo.CurrentAdditiveState()->UpdateBody(dt, *this, mgr);
    if (next != pas::kAS_Invalid) {
      mBodyStateInfo.CurrentAdditiveState()->Shutdown(*this);
      mBodyStateInfo.SetAdditiveState(next);
      mBodyStateInfo.CurrentAdditiveState()->Start(*this, mgr);
    }
  }
}

bool CBodyControllerMP1::HasBodyState(pas::EAnimationState state) const {
  return mActor->GetAnimationData()->HasAnimState(state);
}

pas::EFallState CBodyControllerMP1::GetFallState() const { return mFallState; }

void CBodyControllerMP1::SetFallState(pas::EFallState state) { mFallState = state; }

void CBodyControllerMP1::UpdateFrozenInfo(float dt, CStateManager& mgr) {
  if (!mFrozen) {
    return;
  }
  const float total = mIntoFreezeDur + mFrozenDur + mBreakoutDur;
  if (mTimeFrozen > total &&
      mBodyStateInfo.GetCurrentAdditiveStateId() != pas::kAS_AdditiveReaction) {
    UnFreeze(mgr);
    mActor->SendScriptMsgs(kSS_UnFrozen, mgr, kSM_None);
    static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())
        ->GetActorModelParticles()
        ->StartIce(*mActor);
    return;
  }
  if (mTimeFrozen <= total) {
    float unfrozen = 1.f;
    if (mTimeFrozen < total - mBreakoutDur) {
      unfrozen = 1.f - GetPercentageFrozen();
    }
    MultiplyPlaybackRate(unfrozen);
    mTimeFrozen += dt;
    mActor->SetVolume(int(unfrozen * 127.f));
    if (mTimeFrozen > total && CABSReactionMP1::HasUnFreezeAnimation(*this)) {
      mCommandMgr.DeliverCmd(CBCAdditiveReactionCmdMP1(pas::kART_IceBreakout, 1.f, false));
    }
  }
}

float CBodyControllerMP1::GetPercentageFrozen() const {
  const float total = mIntoFreezeDur + mFrozenDur + mBreakoutDur;
  if (mTimeFrozen == 0.f || total == 0.f) {
    return 0.f;
  }
  if (mIntoFreezeDur > 0.f && mTimeFrozen <= mIntoFreezeDur) {
    return mTimeFrozen / mIntoFreezeDur;
  }
  if (mBreakoutDur > 0.f && mTimeFrozen >= total - mBreakoutDur) {
    return 1.f - (mTimeFrozen - (mIntoFreezeDur + mFrozenDur)) / mBreakoutDur;
  }
  return 1.f;
}

void CBodyControllerMP1::SetLocomotionType(pas::ELocomotionType type) { mLocomotionType = type; }

void CBodyControllerMP1::SetTurnSpeed(float speed) { mTurnSpeed = CMath::NeonMax(speed, 0.f); }

void CBodyControllerMP1::EnableAnimation(bool enable) const {
  mActor->AnimationData()->SetIsAnimating(enable);
}

void CBodyControllerMP1::SetCurrentAnimation(const CAnimPlaybackParmsMP1& parms) {
  mActor->AnimationData()->SetAnimation(parms);
  mCurrentAnim = parms.GetAnimationId();
}

void CBodyControllerMP1::DisableLooping() const {
  if (mActor->HasModelData()) {
    mActor->ModelData()->DisableLooping();
  }
}

float CBodyControllerMP1::GetAnimTimeRemaining() const {
  return mActor->GetAnimationData()->GetAnimTimeRemaining(false);
}

float CBodyControllerMP1::GetAnimTimeRemainingAllowIgnoreLooping() const {
  return mActor->GetAnimationData()->GetAnimTimeRemaining(mIgnoreLooping);
}

void CBodyControllerMP1::MultiplyPlaybackRate(float rate) const {
  mActor->AnimationData()->MultiplyPlaybackRate(rate);
}

void CBodyControllerMP1::SetDeltaRotation(const CQuaternion& rotation) {
  mRotation = CQuaternion::Multiply(mRotation, rotation);
}

void CBodyControllerMP1::SetRelativeFaceDirection(ERelativeFaceDirection direction) {
  mRelativeFaceDirection = direction;
}

static inline CRelAngle Degrees(float degrees) {
  return CRelAngle::FromRadians(degrees * 0.017453292f);
}

void CBodyControllerMP1::FaceDirection(CStateManager& mgr, const CVector3f& direction,
                                       float dt) const {
  if (mFrozen) {
    return;
  }
  const CVector3f flat(direction.GetX(), 0.f, direction.GetZ());
  if (flat.IsNormalizable()) {
    if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(mActor)) {
      const CVector3f to = flat.AsNormalized();
      const CVector3f from = mActor->GetTransform().GetColumn(2);
      const CQuaternion rotation = CQuaternion::LookAt(
          CUnitVector3f(from.GetX(), from.GetY(), from.GetZ()),
          CUnitVector3f(to.GetX(), to.GetY(), to.GetZ()), Degrees(mTurnSpeed * dt));
      const CQuaternion local(rotation.GetScalar(),
                              mActor->GetTransform().TransposeRotate(rotation.GetVector()));
      actor->RotateInOneFrameOR(mgr, local, dt);
    }
  }
}

void CBodyControllerMP1::FaceDirection3D(CStateManager& mgr, const CVector3f& direction,
                                         const CVector3f& facing, float dt) const {
  if (mFrozen) {
    return;
  }
  if (direction.IsNormalizable() && facing.IsNormalizable()) {
    if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(mActor)) {
      const CUnitVector3f from(facing);
      CUnitVector3f to(from);
      if (mRelativeFaceDirection == kRFD_AroundUp) {
        const CVector3f up = mActor->GetTransform().GetColumn(1);
        const CVector3f flat = direction - up * CVector3f::Dot(up, direction);
        if (!close_enough(flat, CVector3f::skZeroVector, 0.0001f)) {
          to = CUnitVector3f(flat);
        }
      } else if (mRelativeFaceDirection == kRFD_All) {
        to = CUnitVector3f(direction);
      }

      const float dot = CVector3f::Dot(to, from);
      if (__builtin_fabsf(dot - 1.f) < 0.00001f) {
        return;
      }
      CQuaternion rotation = CQuaternion::sNoRotation;
      if (dot < -0.99981f) {
        const CVector3f up = actor->GetTransform().GetColumn(1);
        rotation = CQuaternion::AxisAngle(CUnitVector3f(up.GetX(), up.GetY(), up.GetZ()),
                                          Degrees(mTurnSpeed * dt));
      } else {
        rotation = CQuaternion::ShortestRotationArcClamped(from, to, Degrees(mTurnSpeed * dt));
      }
      const CQuaternion local(rotation.GetScalar(),
                              mActor->GetTransform().TransposeRotate(rotation.GetVector()));
      actor->RotateInOneFrameOR(mgr, local, dt);
    }
  }
}

bool CBodyControllerMP1::HasBodyInfo(CActorMP1& actor) {
  return static_cast< const CPASDatabase* >(
             actor.GetAnimationData()->GetRequiredActiveParamDataBase())
             ->GetNumAnimStates() != 0;
}

const CAnimDataMP1* CBodyControllerMP1::GetAnimData() const { return mActor->GetAnimationData(); }

CPASSearchResult CBodyControllerMP1::FindBestAnimation(const CPASAnimParmData& parms,
                                                               CRandom16& random) const {
  return mActor->GetAnimationData()->FindBestPASAnimation(parms, random, -1);
}

CPASSearchResult CBodyControllerMP1::FindFirstAnimation(const CPASAnimParmData& parms,
                                                                float weight) const {
  return mActor->GetAnimationData()->FindFirstPASAnimation(parms, weight);
}

void CBodyControllerMP1::PlayBestAnimation(const CPASAnimParmData& parms, CRandom16& random) {
  const rstl::pair< float, int > best = FindBestAnimation(parms, random);
  SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
}

void CBodyControllerMP1::LoopBestAnimation(const CPASAnimParmData& parms, CRandom16& random) {
  const rstl::pair< float, int > best = FindBestAnimation(parms, random);
  SetCurrentAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_Yes, false));
}

void CBodyControllerMP1::Freeze(CStateManager& mgr, float intoFreezeDur, float frozenDur,
                                float breakoutDur) {
  mIntoFreezeDur = intoFreezeDur;
  mFrozenDur = frozenDur;
  mBreakoutDur = breakoutDur;
  mFrozen = true;
  mHasBeenFrozen = true;
  CPhysicsActorMP1& actor = *TCastToPtr< CPhysicsActorMP1 >(*mActor);
  mBackedUpMomentum = actor.GetMomentumWR(mgr);
  actor.SetMomentumWR(mgr, CVector3f::skZeroVector);
  actor.SetConstantForceWR(mgr, CVector3f::skZeroVector);
  mFireDur = 0.f;
  mTimeOnFire = 0.f;
  mTimeFrozen = 0.f;
}

void CBodyControllerMP1::BeginUnFreeze() {
  if (mFrozen) {
    const float time = mIntoFreezeDur + mFrozenDur;
    if (mTimeFrozen < time) {
      mTimeFrozen = time;
    }
  }
}

void CBodyControllerMP1::UnFreeze(CStateManager& mgr) {
  SetPlaybackRate(1.f);
  mFrozen = false;
  mIntoFreezeDur = 0.f;
  mFrozenDur = 0.f;
  mBreakoutDur = 0.f;
  mTimeFrozen = 0.f;
  mActor->SetVolume(127);
  CPhysicsActorMP1& actor = *TCastToPtr< CPhysicsActorMP1 >(*mActor);
  actor.SetMomentumWR(mgr, mBackedUpMomentum);
  actor.SetVelocityWR(mgr, mBackedUpMomentum / actor.GetMass(mgr));
}

void CBodyControllerMP1::SetOnFire(CStateManager& mgr, float duration) {
  mFireDur = duration;
  mTimeOnFire = 0.f;
  if (mFrozen) {
    UnFreeze(mgr);
  }
}

void CBodyControllerMP1::DouseFlames() {
  if (IsOnFire()) {
    mFireDur = 0.f;
    mTimeOnFire = 0.f;
  }
}

void CBodyControllerMP1::SetElectrocuting(CStateManager& mgr, float duration) {
  if (!IsElectrocuting()) {
    mCommandMgr.DeliverCmd(CBCAdditiveReactionCmdMP1(pas::kART_Electrocution, 1.f, true));
  }
  mElectrocutionDur = duration;
  mTimeElectrocuting = 0.f;
  if (mFrozen) {
    UnFreeze(mgr);
  } else {
    DouseFlames();
  }
}

void CBodyControllerMP1::DouseElectrocuting() {
  mElectrocutionDur = 0.f;
  mTimeElectrocuting = 0.f;
  mCommandMgr.DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
}
