#include "MetroidPrime/CLookTrackingMP1.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "libm.h"
#include "rstl/optional_object.hpp"

static const float skRad2Deg = 57.295776f;

CLookTrackingMP1::CLookTrackingMP1(CActorMP1& actor, float maxYaw, float maxPitch,
                                   const CStringHashedCase& anim, const CStringHashedCase& yawNode,
                                   const CStringHashedCase& pitchNode,
                                   const CStringHashedCase& originNode, float speed)
: mActor(&actor)
, mTargetLocation(0.f, 0.f, 0.f)
, mAnim(-1)
, mYawNode(-1)
, mPitchNode(-1)
, mOriginNode(-1)
, mAngles(svector2_Identity)
, mMaxYaw(maxYaw)
, mMaxPitch(maxPitch)
, mSpeed(speed)
, mTracking(false)
, mStopping(false)
, mUseTargetLocation(false)
, mCanTrackYaw(true)
, mCanTrackPitch(true) {
  const rstl::optional_object< int > id =
      actor.Character()->GetInfo()->GetAnimIdByNameHash(anim.GetHash());
  if (id.valid()) {
    mAnim = *id;
  }
  if (mYawNode == -1) {
    mYawNode = Character()->GetNodeIdByName(yawNode, NAnim::EAttrSpace(3));
  }
  if (mPitchNode == -1) {
    mPitchNode = Character()->GetNodeIdByName(pitchNode, NAnim::EAttrSpace(3));
  }
  if (mOriginNode == -1) {
    mOriginNode = Character()->GetNodeIdByName(originNode, NAnim::EAttrSpace(3));
  }
}

CChar* CLookTrackingMP1::Character() { return mActor->Character(); }

bool CLookTrackingMP1::IsLookTracking() const { return mTracking && !mStopping; }

void CLookTrackingMP1::StartLookTracking(bool useTargetLocation) {
  mUseTargetLocation = useTargetLocation;
  if (mTracking) {
    mStopping = false;
  } else if (mAnim != -1) {
    const CAnimPlaybackParms parms(mAnim, true);
    if (CChar* character = Character()) {
      character->PlayAnimation(parms);
      mTracking = true;
      mLastForward.clear();
    }
  }
}

void CLookTrackingMP1::SetLookTrackingUseTargetLocation(bool use) { mUseTargetLocation = use; }

void CLookTrackingMP1::StopLookTracking() {
  if (mTracking) {
    mStopping = true;
  }
}

void CLookTrackingMP1::StopLookTrackingImmediately() {
  if (!mTracking) {
    return;
  }
  mTracking = false;
  mStopping = false;
  mAngles = svector2_Identity;
  if (CChar* character = Character()) {
    if (mYawNode != -1) {
      character->SetReal32Value(mYawNode, 0.f);
    }
    if (mPitchNode != -1) {
      character->SetReal32Value(mPitchNode, 0.f);
    }
    if (mAnim != -1) {
      character->StopAnim(CAnimStopParms(mAnim, CAnimStopParms::EStop(1)));
    }
  }
}

void CLookTrackingMP1::UpdateLookTracking(CStateManager& mgr, float dt) {
  if (!mTracking || mYawNode == -1 || mPitchNode == -1) {
    return;
  }
  float yaw = 0.f;
  float pitch = 0.f;
  if (!mStopping) {
    CVector3f target = mTargetLocation;
    if (!mUseTargetLocation) {
      target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    }
    CVector3f forward = mActor->GetTransform().GetColumn(2);
    CTransform4f toLocal;
    if (mOriginNode != -1) {
      toLocal = Character()->GetTransform(mOriginNode).GetInverse();
      forward = Character()->GetTransform(mOriginNode).GetColumn(2);
    } else {
      toLocal = mActor->GetTransform().GetInverse();
    }
    const CVector3f dir = (toLocal * target).AsNormalizedOrZero();
    if (mCanTrackYaw) {
      yaw = -skRad2Deg * float(atan2(dir.GetX(), dir.GetZ()));
    }
    if (mCanTrackPitch) {
      pitch = float(asin(dir.GetY())) * skRad2Deg;
    }
    yaw = CMath::Clamp(-mMaxYaw, yaw, mMaxYaw);
    pitch = CMath::Clamp(-mMaxPitch, pitch, mMaxPitch);
    // what the body turned since is taken back at once
    if (mLastForward.valid()) {
      const float turned =
          CVector2f::GetAngleDiff(CVector2f(mLastForward->GetX(), mLastForward->GetZ()),
                                  CVector2f(forward.GetX(), forward.GetZ())) *
          skRad2Deg;
      const float delta = yaw - mAngles.GetX();
      mAngles.SetX(mAngles.GetX() + (__builtin_fabsf(delta) < turned
                                         ? delta
                                         : CMath::FastFSel(delta, turned, -turned)));
    }
    mLastForward = forward;
  } else if (close_enough(mAngles, svector2_Identity, 1.f)) {
    Character()->StopAnim(CAnimStopParms(mAnim, CAnimStopParms::EStop(1)));
    mTracking = false;
    mStopping = false;
    mAngles = svector2_Identity;
  }
  const float t = mSpeed * (mStopping ? 12.f : 3.f) * dt;
  mAngles.SetX(CMath::Clamp(-mMaxYaw, t * yaw + mAngles.GetX() * (1.f - t), mMaxYaw));
  mAngles.SetY(CMath::Clamp(-mMaxPitch, t * pitch + mAngles.GetY() * (1.f - t), mMaxPitch));
  Character()->SetReal32Value(mYawNode, mAngles.GetX());
  Character()->SetReal32Value(mPitchNode, mAngles.GetY());
}

void CLookTrackingMP1::SetLookTrackingTargetLocation(const CVector3f& target) {
  mTargetLocation = target;
}

void CLookTrackingMP1::SetCanTrackYaw(bool can) { mCanTrackYaw = can; }

void CLookTrackingMP1::SetCanTrackPitch(bool can) { mCanTrackPitch = can; }

const CChar* CLookTrackingMP1::GetCharacter() const { return mActor->GetCharacter(); }
