#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraWaypointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlayerActorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

static const float skLookAtEpsilon = 1.9073486e-06f;
static const float skTooClose = 0.0011920929f; // seen from above, to look at something

CCinematicCameraMP1::CCinematicCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float duration,
                                         float fovy, float nearz, float farz, float fadeStart, float fadeDistance,
                                         float aspect, uint flags, const TFunctorR< void, CStateManager& >& onThink,
                                         bool morphballShadow)
: CGameCameraMP1(info, xf, fovy, nearz, farz, aspect, kInvalidUniqueId, (flags & kF_DisableInput) != 0, 0,
                 morphballShadow)
, mDuration(duration)
, mCurTime(0.f)
, mOriginalFov(fovy)
, mPassedViewPoint(0)
, mPassedTarget(0)
, mOriginalOrientation(CQuaternion::FromMatrix(xf))
, mLookAtId(kInvalidUniqueId)
, mPlayerEye(CVector3f::skZeroVector)
, mFadeStart(fadeStart)
, mFadeDistance(fadeDistance)
, mFlags(flags)
, x330_0_(false)
, mNumFollowWaypoints(-1)
, mOnThink(onThink) {}

CCinematicCameraMP1::~CCinematicCameraMP1() {}

void* CCinematicCameraMP1::TypesMatch(int type) const {
  return type == kTI_CCinematicCameraMP1 ? const_cast< CCinematicCameraMP1* >(this)
                                         : CGameCameraMP1::TypesMatch(type);
}

void CCinematicCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {}

void CCinematicCameraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  mOnThink(mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);

  CVector3f viewPoint = GetTranslation();
  if (mViewPoints.size() > 0) {
    int index = 0;
    viewPoint = GetInterpolatedSplinePoint(mViewPoints, index, mCurTime);
    if (index > mPassedViewPoint) {
      mPassedViewPoint = index;
      SendArrivedMsg(mViewPointArrivals[mPassedViewPoint], mgr);
    }
  }

  const CQuaternion orientation = GetInterpolatedOrientation(mViewOrientations, mCurTime);
  if ((mFlags & kF_LookAtPlayer) != 0) {
    const CPlayerMP1* const player = logic.GetPlayer();
    CVector3f target = player->GetTranslation();
    target += CVector3f(0.f,
                        player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed
                            ? player->GetMorphBall()->GetBallRadius()
                            : player->GetEyeHeight(),
                        0.f);
    const CVector3f up = orientation.Transform(CVector3f::skUpVector);
    const CVector3f delta = target - viewPoint;
    if (CVector2f(delta.GetX(), delta.GetZ()).Magnitude() < skTooClose) {
      SetTranslation(target);
    } else {
      SetTransform(CTransform4f::LookAt(viewPoint, target, up, skLookAtEpsilon));
    }
  } else if (mTargets.size() > 0) {
    int index = 0;
    CVector3f target = GetInterpolatedSplinePoint(mTargets, index, mCurTime);
    if (mTargets.size() == 1) {
      if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mTargetArrivals[0]))) {
        target = actor->GetTranslation();
      } else {
        mCurTime = mDuration;
      }
    }
    if (index > mPassedTarget) {
      mPassedTarget = index;
      SendArrivedMsg(mTargetArrivals[mPassedTarget], mgr);
    }
    const CVector3f up = orientation.Transform(CVector3f::skUpVector);
    const CVector3f delta = target - viewPoint;
    if (CVector2f(delta.GetX(), delta.GetZ()).Magnitude() < skTooClose) {
      SetTranslation(target);
    } else {
      SetTransform(CTransform4f::LookAt(viewPoint, target, up, skLookAtEpsilon));
    }
  } else {
    SetTransform(orientation.BuildTransform4f(viewPoint));
  }

  SetFov(GetInterpolatedVerticalFov(mViewFovs, mCurTime));

  if (mLookAtId != kInvalidUniqueId) {
    if (CScriptPlayerActorMP1* const playerActor =
            TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(mLookAtId))) {
      playerActor->SetFadeAlpha(GetMoveOutofIntoAlpha());
    } else if (CScriptActorMP1* const actor = TCastToPtr< CScriptActorMP1 >(logic.ObjectById(mLookAtId))) {
      actor->SetModelFlags(CModelFlagsMPT::AlphaBlended(GetMoveOutofIntoAlpha()));
    }
  }

  mCurTime += dt;
  if (mCurTime > mDuration) {
    for (int i = mPassedViewPoint + 1; i < mViewPointArrivals.size(); ++i) {
      SendArrivedMsg(mViewPointArrivals[i], mgr);
    }
    for (int i = mPassedTarget + 1; i < mTargetArrivals.size(); ++i) {
      SendArrivedMsg(mTargetArrivals[i], mgr);
    }
    DeactivateSelf(mgr);
  }
}

CVector3f CCinematicCameraMP1::GetInterpolatedSplinePoint(const rstl::vector< CVector3f >& points, int& index,
                                                          float time) const {
  const int count = points.size();
  if (count > 1) {
    const float cycle = fmodf(time, mDuration);
    const float perPoint = mDuration / float(count - 1);
    const int at = int(cycle / perPoint);
    const float t = (cycle - perPoint * float(at)) / perPoint;
    index = at;
    if (count == 2) {
      return points[0] + (points[1] - points[0]) * t;
    }

    CVector3f a = CVector3f::skZeroVector;
    if (at > 0) {
      a = points[at - 1];
    } else {
      a = points[0] - (points[1] - points[0]);
    }
    const CVector3f b = points[at];
    CVector3f c = CVector3f::skZeroVector;
    if (at + 1 >= count) {
      c = points[count - 1] - (points[count - 2] - points[count - 1]);
    } else {
      c = points[at + 1];
    }
    CVector3f d = CVector3f::skZeroVector;
    if (at + 2 >= count) {
      d = points[count - 1] - (points[count - 2] - points[count - 1]);
    } else {
      d = points[at + 2];
    }
    return CMath::GetCatmullRomSplinePoint(a, b, c, d, t);
  }
  index = 0;
  return count == 1 ? points[0] : CVector3f::skZeroVector;
}

void CCinematicCameraMP1::SendArrivedMsg(TUniqueId reached, CStateManager& mgr) const {
  GameLogicMP1(mgr).DeliverScriptMsg(reached, GetUniqueId(), kSM_Arrived);
}

CQuaternion CCinematicCameraMP1::GetInterpolatedOrientation(const rstl::vector< CQuaternion >& orientations,
                                                            float time) const {
  if (orientations.size() == 0) {
    return mOriginalOrientation;
  }
  if (orientations.size() == 1) {
    return orientations[0];
  }
  const int last = orientations.size() - 1;
  const float cycle = fmodf(time, mDuration);
  const float perPoint = mDuration / float(last);
  const int at = int(cycle / perPoint);
  return CQuaternion::Slerp(orientations[at], orientations[at + 1], (cycle - perPoint * float(at)) / perPoint);
}

float CCinematicCameraMP1::GetInterpolatedVerticalFov(const rstl::vector< float >& fovs, float time) const {
  if (fovs.size() == 0) {
    return mOriginalFov;
  }
  if (fovs.size() == 1) {
    return fovs[0];
  }
  const int last = fovs.size() - 1;
  const float cycle = fmodf(time, mDuration);
  const float perPoint = mDuration / float(last);
  const int at = int(cycle / perPoint);
  const float t = (cycle - perPoint * float(at)) / perPoint;
  return fovs[at] + (fovs[at + 1] - fovs[at]) * t;
}

float CCinematicCameraMP1::GetMoveOutofIntoAlpha() const {
  const float start = GetNearClipDistance() + mFadeStart;
  const float end = start + mFadeDistance;
  const float distance = (GetTranslation() - mPlayerEye).Magnitude();
  if (distance >= start && distance <= end && !(__builtin_fabsf(start - end) < 0.00001f)) {
    return (distance - start) / (end - start);
  }
  return distance > end ? 1.f : 0.f;
}

void CCinematicCameraMP1::DeactivateSelf(CStateManager& mgr) {
  SetActive(false);
  SendScriptMsgs(kSS_Inactive, mgr, kSM_None);
  WasDeactivated(mgr);
}

void CCinematicCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

void CCinematicCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Activate:
    CalculateWaypoints(mgr);
    if ((mFlags & kF_LookAtPlayer) == 0 && x330_0_ && mTargets.size() == 0) {
      break;
    }
    mCurTime = 0.f;
    Think(0.f, mgr);
    logic.GetCameraManager()->AddCinemaCamera(GetUniqueId(), mgr);
    mPassedViewPoint = 0;
    if (mViewPointArrivals.size() > 0) {
      SendArrivedMsg(mViewPointArrivals[mPassedViewPoint], mgr);
    }
    mPassedTarget = 0;
    if (mTargetArrivals.size() > 0) {
      SendArrivedMsg(mTargetArrivals[mPassedTarget], mgr);
    }
    if ((mFlags & kF_StopAi) != 0) {
      logic.SetAiStopped(true);
    }
    mActivated.Send(mgr);
    break;
  case kSM_Deactivate:
    WasDeactivated(mgr);
    break;
  case kSM_Deleted:
    mActivated.DisconnectAll();
    break;
  case kSM_InitializedInArea:
    if ((mFlags & (kF_OutofPlayerEye | kF_IntoPlayerEye)) != 0) {
      for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
        const TUniqueId id = logic.GetIdForScript(it->GetTarget());
        const CScriptActorMP1* const actor = TCastToConstPtr< CScriptActorMP1 >(logic.GetObjectById(id));
        if (actor && actor->IsPlayerActor()) {
          mLookAtId = id;
          if (!(it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Deactivate, true)) &&
              !(it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Reset, true))) {
            break;
          }
        }
      }
    }
    break;
  default:
    break;
  }
}

void CCinematicCameraMP1::CalculateWaypoints(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const SConnection* firstViewPoint = nullptr;
  const SConnection* firstTarget = nullptr;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_CameraPath, kSM_Activate, true)) {
      firstViewPoint = &*it;
    } else if (IsMP1Connection(mgr, *it, kSS_CameraTarget, kSM_Activate, true)) {
      firstTarget = &*it;
    }
  }

  mViewPoints.clear();
  mViewPoints.reserve(3);
  mViewOrientations.clear();
  mViewOrientations.reserve(3);
  mViewPointArrivals.clear();
  mViewPointArrivals.reserve(3);
  mTargets.clear();
  mTargets.reserve(3);
  mTargetArrivals.clear();
  mTargetArrivals.reserve(3);
  mViewFovs.clear();
  mViewFovs.reserve(3);
  x330_0_ = false;

  if ((mFlags & kF_OutofPlayerEye) != 0 && (mFlags & kF_NoPlayerEye) == 0) {
    GenerateMoveOutofIntoPoints(true, mgr);
  }

  if (firstViewPoint) {
    const CActorMP1* waypoint =
        TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(firstViewPoint->GetTarget())));
    while (waypoint) {
      mViewPoints.reserve_back(1);
      mViewPoints.push_back(waypoint->GetTranslation());
      mViewOrientations.reserve_back(1);
      mViewOrientations.push_back(CQuaternion::FromMatrix(waypoint->GetTransform()));
      if (const CScriptCameraWaypointMP1* const camera = TCastToConstPtr< CScriptCameraWaypointMP1 >(waypoint)) {
        mViewFovs.reserve_back(1);
        mViewFovs.push_back(logic.GetCameraManager()->ConvertMP1HorizontalFovToRS14VerticalFov(
            camera->GetHFov(), CCameraManagerMP1::kFT_Converted));
      }
      if (rstl::find(mViewPointArrivals.begin(), mViewPointArrivals.end(), waypoint->GetUniqueId()) !=
          mViewPointArrivals.end()) {
        break;
      }
      mViewPointArrivals.reserve_back(1);
      mViewPointArrivals.push_back(waypoint->GetUniqueId());
      SConnectionTarget next(kInvalidEditorId, kInvalidUniqueId);
      if (!PickRandomActiveConnection(waypoint, next, mgr)) {
        break;
      }
      waypoint = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(next)));
    }
  }

  if (firstTarget) {
    const CActorMP1* target =
        TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(firstTarget->GetTarget())));
    while (target) {
      mTargets.reserve_back(1);
      mTargets.push_back(target->GetTranslation());
      if (rstl::find(mTargetArrivals.begin(), mTargetArrivals.end(), target->GetUniqueId()) !=
          mTargetArrivals.end()) {
        break;
      }
      mTargetArrivals.reserve_back(1);
      mTargetArrivals.push_back(target->GetUniqueId());
      SConnectionTarget next(kInvalidEditorId, kInvalidUniqueId);
      if (!PickRandomActiveConnection(target, next, mgr)) {
        break;
      }
      target = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(next)));
    }
  }

  if ((mFlags & kF_IntoPlayerEye) != 0 && (mFlags & kF_NoPlayerEye) == 0) {
    GenerateMoveOutofIntoPoints(false, mgr);
  }
}

void CCinematicCameraMP1::WasDeactivated(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.GetCameraManager()->RemoveCinemaCamera(GetUniqueId(), mgr);
  logic.GetPlayer()->MorphBall()->SetMorphBallType(mgr);
  if ((mFlags & kF_StopAi) != 0) {
    logic.SetAiStopped(false);
  }
  mViewPoints = rstl::vector< CVector3f >();
  mViewOrientations = rstl::vector< CQuaternion >();
  mViewPointArrivals = rstl::vector< TUniqueId >();
  mTargets = rstl::vector< CVector3f >();
  mTargetArrivals = rstl::vector< TUniqueId >();
  mViewFovs = rstl::vector< float >();
}

rstl::single_ptr< ISlot >
CCinematicCameraMP1::ConnectActivatedSignal(TFunctorR< void, CStateManager& > callback) {
  return mActivated.Connect(callback);
}

int CCinematicCameraMP1::GetNumFollowWaypoints(CStateManager& mgr) {
  if (mNumFollowWaypoints < 0) {
    CacheNumFollowWaypoints(mgr);
  }
  return mNumFollowWaypoints;
}

void CCinematicCameraMP1::CacheNumFollowWaypoints(CStateManager& mgr) {
  if (mNumFollowWaypoints >= 0) {
    return;
  }
  if (mViewPoints.size() != 0) {
    mNumFollowWaypoints = mViewPoints.size();
    return;
  }

  mNumFollowWaypoints = 0;
  const SConnection* first = nullptr;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_CameraPath, kSM_Activate, true)) {
      first = &*it;
    }
  }
  if (!first) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  rstl::vector< TUniqueId > seen;
  seen.reserve(3);
  const CActorMP1* waypoint =
      TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(first->GetTarget())));
  while (waypoint) {
    if (rstl::find(seen.begin(), seen.end(), waypoint->GetUniqueId()) != seen.end()) {
      break;
    }
    seen.reserve_back(1);
    seen.push_back(waypoint->GetUniqueId());
    SConnectionTarget next(kInvalidEditorId, kInvalidUniqueId);
    if (!PickRandomActiveConnection(waypoint, next, mgr)) {
      break;
    }
    waypoint = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(next)));
  }
  mNumFollowWaypoints = seen.size();
}

void CCinematicCameraMP1::GenerateMoveOutofIntoPoints(bool outof, CStateManager& mgr) {
  const float distance = gpTweakPlayerRes->GetCinematicMoveOutofIntoPlayerDistance();
  const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  mViewPoints.reserve_back(2);
  mViewOrientations.reserve_back(2);
  mViewPointArrivals.reserve_back(2);
  mTargets.reserve_back(2);
  mTargetArrivals.reserve_back(2);

  const CQuaternion orientation = CQuaternion::FromMatrix(player->GetTransform());
  const CVector3f eye = player->GetEyePosition();
  CVector3f position = eye;
  CVector3f step = orientation.Transform(CVector3f(0.f, 0.f, -distance));
  if (!outof) {
    position += step;
    step = -step;
  }
  for (int i = 0; i < 2; ++i) {
    mViewPoints.push_back(position);
    mViewOrientations.push_back(orientation);
    mViewPointArrivals.push_back(player->GetUniqueId());
    mTargets.push_back(eye);
    mTargetArrivals.push_back(kInvalidUniqueId);
    position += step;
  }
  UpdateMoveOutofIntoPoints(outof, mgr);
}

bool CCinematicCameraMP1::PickRandomActiveConnection(const CActorMP1* actor, SConnectionTarget& target,
                                                     CStateManager& mgr) {
  if (!actor) {
    return false;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const SConnectionList& connections = actor->GetConnectionList();
  if (connections.size() == 0) {
    return false;
  }

  int count = 0;
  for (SConnectionList::const_iterator it = connections.begin(); it != connections.end(); ++it) {
    if (actor->IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, false)) {
      const CActorMP1* const next =
          TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(it->GetTarget())));
      if (next && next->GetActive()) {
        ++count;
      }
    }
  }
  if (count == 0) {
    return false;
  }

  const int chosen = Area()->Random().Next() % count;
  int index = 0;
  for (SConnectionList::const_iterator it = connections.begin(); it != connections.end(); ++it) {
    if (actor->IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
      const CActorMP1* const next =
          TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetIdForScript(it->GetTarget())));
      if (next && next->GetActive()) {
        if (index == chosen) {
          target = it->GetTarget();
          break;
        }
        ++index;
      }
    }
  }
  return true;
}

void CCinematicCameraMP1::UpdateMoveOutofIntoPoints(bool outof, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* const player = logic.GetPlayer();
  CQuaternion orientation = CQuaternion::FromMatrix(player->GetTransform());
  CVector3f eye = player->GetEyePosition();
  if (mLookAtId != kInvalidUniqueId) {
    const CScriptPlayerActorMP1* actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(mLookAtId));
    if (actor && actor->GetLinkedPlayerActorId() != kInvalidUniqueId) {
      actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(actor->GetLinkedPlayerActorId()));
    }
    if (actor) {
      const CTransform4f joint = actor->GetCameraTargetJointTransform(CScriptPlayerActorMP1::kFBP_Yes);
      eye = joint.GetTranslation();
      orientation = CQuaternion::FromMatrix(joint);
    }
  }

  const CVector3f behind =
      orientation.Transform(CVector3f(-0.f, 0.f, -gpTweakPlayerRes->GetCinematicMoveOutofIntoPlayerDistance()));
  if (outof) {
    mViewPoints[0] = eye;
    mViewOrientations[0] = orientation;
    mTargets[0] = eye;
    mViewPoints[1] = eye + behind;
    mViewOrientations[1] = orientation;
    mTargets[1] = eye;
  } else {
    const CVector3f position = eye + behind;
    mViewPoints[mViewPoints.size() - 2] = position;
    mViewOrientations[mViewOrientations.size() - 2] = orientation;
    mTargets[mTargets.size() - 2] = eye;
    mViewPoints[mViewPoints.size() - 1] = position - behind;
    mViewOrientations[mViewOrientations.size() - 1] = orientation;
    mTargets[mTargets.size() - 1] = eye;
  }
  mPlayerEye = eye;
}
