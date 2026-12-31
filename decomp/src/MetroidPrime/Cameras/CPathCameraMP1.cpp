#include "MetroidPrime/Cameras/CPathCameraMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraHintMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"

static const CIncludeExcludeCollisionFilterMP1 skLineOfSightFilter(
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough)));

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

void* CPathCameraMP1::TypesMatch(int type) const {
  return type == kTI_CPathCameraMP1 ? const_cast< CPathCameraMP1* >(this) : CGameCameraMP1::TypesMatch(type);
}

CPathCameraMP1::CPathCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags, float lengthExtent,
                               float filterMag, float filterProportion, EInitialSplinePosition initPos,
                               float minEaseDist, float maxEaseDist, float nearz, float farz, bool easeAtEnds,
                               float startLength, float endLength)
: CGameCameraMP1(info, xf, CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), nearz, farz,
                 CCameraManagerMP1::GetDefaultAspectRatio(), kInvalidUniqueId, false, 0, false)
, mSpline(flags & 1)
, mPos(0.f)
, mTime(0.f)
, mLengthExtent(lengthExtent)
, mFilterMag(filterMag)
, mFilterProportions(filterProportion)
, mInitialPosition(initPos)
, mFlags(flags)
, mMinEaseDist(minEaseDist)
, mMaxEaseDist(maxEaseDist)
, mEaseAtEnds(easeAtEnds)
, mStartLength(startLength)
, mEndLength(endLength) {}

CPathCameraMP1::~CPathCameraMP1() {}

void CPathCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f playerPos = logic.GetPlayer()->GetTranslation();
  playerPos.SetY(playerPos.GetY() + gpTweakPlayer->GetPlayerBallHalfExtent());
  const float closest = mSpline.FindClosestLengthOnSpline(0.f, playerPos);
  const float back = closest - mLengthExtent;
  const float negLength = back <= 0.f ? 0.f : back;
  const CVector3f negPoint = mSpline.GetInterpolatedSplinePointByLength(negLength).GetTranslation();
  const float posLength = rstl::min_val(mSpline.GetLength(), closest + mLengthExtent);
  const CVector3f posPoint = mSpline.GetInterpolatedSplinePointByLength(posLength).GetTranslation();

  CTransform4f camera = logic.GetCameraManager()->GetBallCamera()->GetTransform();
  if (logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
    camera = logic.GetCameraManager()->GetCurrentCameraTransform(mgr);
  }

  bool negative = false;
  const CVector3f cameraPos = camera.GetTranslation();
  if (mInitialPosition == kISP_BallCamBasis) {
    const CVector3f toPlayer = playerPos - negPoint;
    if (toPlayer.IsNormalizable()) {
      negative = CVector3f::Dot(camera.GetColumn(2), toPlayer.AsNormalized()) > 0.f;
    }
  } else {
    negative = mInitialPosition == kISP_Negative;
  }

  // The rays' results aren't used.
  CVector3f direction = negPoint - cameraPos;
  float distance = 1.f;
  if (direction.IsNormalizable()) {
    distance = direction.NormalizeWithMagnitude();
  } else {
    direction = CVector3f::skUpVector;
  }
  logic.RayStaticIntersection(cameraPos, direction, distance, skLineOfSightFilter);
  direction = posPoint - cameraPos;
  distance = 1.f;
  if (direction.IsNormalizable()) {
    distance = direction.NormalizeWithMagnitude();
  } else {
    direction = CVector3f::skUpVector;
  }
  logic.RayStaticIntersection(cameraPos, direction, distance, skLineOfSightFilter);

  CVector3f viewPoint;
  if (negative) {
    mPos = negLength;
    viewPoint = negPoint;
  } else {
    mPos = posLength;
    viewPoint = posPoint;
  }
  if (mInitialPosition == kISP_ClampBasis) {
    if (mSpline.FindClosestSplineEnd(playerPos, false, skLineOfSightFilter, mgr) <= negLength) {
      mPos = negLength;
      viewPoint = negPoint;
    } else {
      mPos = posLength;
      viewPoint = posPoint;
    }
  }
  const CVector3f lookPos = logic.GetCameraManager()->GetBallCamera()->GetFixedLookPos();
  SetTransform(CTransform4f::LookAt(viewPoint, lookPos, CVector3f::skUpVector, 1.9073486e-06f));
}

// How much of the distance to keep: none of it once the player is far away.
static inline float Ease(float distance, float minDist, float maxDist) {
  const float radians = CMath::Clamp(0.f, (distance - minDist) / (maxDist - minDist), 1.f) * 90.f * 0.017453292f;
  return 1.f - Limit(__builtin_fabsf(sinf(radians)), 1.f);
}

CTransform4f CPathCameraMP1::MoveAlongSpline(float dt, CStateManager& mgr) {
  CTransform4f result = GetTransform();
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const float halfExtent = gpTweakPlayer->GetPlayerBallHalfExtent();
  const float closest = mSpline.FindClosestLengthOnSpline(mTime, playerPos);
  float extent = mLengthExtent;
  mTime = closest;
  if (mFlags & 8) {
    const CVector3f point = mSpline.GetInterpolatedSplinePointByLength(closest).GetTranslation();
    if (!mEaseAtEnds) {
      const CVector3f toPlayer(playerPos.GetX() - point.GetX(), 0.f, playerPos.GetZ() - point.GetZ());
      const float distance = toPlayer.IsNormalizable() ? toPlayer.Magnitude() : 0.f;
      extent *= Ease(distance, mMinEaseDist, mMaxEaseDist);
    } else {
      const CVector3f toPlayer(playerPos.GetX() - point.GetX(), playerPos.GetY() + halfExtent - point.GetY(),
                               playerPos.GetZ() - point.GetZ());
      const CVector3f toPlayerFlat(playerPos.GetX() - point.GetX(), 0.f, playerPos.GetZ() - point.GetZ());
      const float start = mStartLength;
      const float end = mSpline.GetLength() - mEndLength;
      const float time = mTime;
      const float pos = mPos;
      float flat;
      if (pos > time ? time < start : time > end) {
        const CVector3f nearest =
            mSpline.GetInterpolatedSplinePointByLength(time < start ? start : end).GetTranslation();
        flat = CVector3f(playerPos.GetX() - nearest.GetX(), 0.f, playerPos.GetZ() - nearest.GetZ()).Magnitude();
      } else {
        flat = toPlayerFlat.Magnitude();
      }
      flat = CMath::FastMin(flat, mMaxEaseDist);
      const float full = CMath::FastMin(toPlayer.Magnitude(), mMaxEaseDist);
      const float weight = NBlendUtils::LinearInterpolant(0.f, toPlayer.Magnitude(), mMaxEaseDist) * 0.45f + 0.f;
      extent *= Ease(flat * weight + full * (1.f - weight), mMinEaseDist, mMaxEaseDist);
      if (time < start) {
        extent += pos > time ? start - mTime : 3.f;
      } else if (time > end) {
        extent += pos > time ? 3.f : mTime - end;
      }
    }
  }

  float newPos;
  if (mSpline.IsClosed()) {
    const float posLength = mSpline.ValidateLength(closest + extent);
    const float negLength = mSpline.ValidateLength(closest - extent);
    const float distance = __builtin_fabsf(mPos - closest);
    const float remaining = mSpline.GetLength() - distance;
    if (mPos > closest) {
      newPos = distance <= remaining ? posLength : negLength;
    } else {
      newPos = distance <= remaining ? negLength : posLength;
    }
  } else {
    newPos = mSpline.ValidateLength(mPos > closest ? closest + extent : closest - extent);
  }

  if (mFlags & 2) {
    mPos = newPos;
  } else if (mSpline.IsClosed()) {
    float distance = __builtin_fabsf(newPos - mPos);
    if (distance > mSpline.GetLength() - distance) {
      distance = mSpline.GetLength() - distance;
    }
    float step = mFilterMag * dt * Limit(distance / mFilterProportions, 1.f);
    const float delta = __builtin_fabsf(mPos - newPos);
    const float remaining = mSpline.GetLength() - delta;
    if (mPos > newPos ? delta <= remaining : delta > remaining) {
      step = -step;
    }
    mPos = mSpline.ValidateLength(mPos + step);
  } else {
    mPos = mSpline.ValidateLength(mPos + mFilterMag * dt * Limit((newPos - mPos) / mFilterProportions, 1.f));
  }
  result = mSpline.GetInterpolatedSplinePointByLength(mPos);
  return result;
}

void CPathCameraMP1::AvoidDoorCollisions(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(
          logic.GetObjectById(logic.GetCameraManager()->GetBallCamera()->GetTooCloseActorId()))) {
    if (!door->IsOpen() && CBallCameraMP1::CheckDoorProximity(GetTranslation(), mgr)) {
      mPos = mTime + (mPos > mTime ? -mLengthExtent : mLengthExtent);
      SetTranslation(mSpline.GetInterpolatedSplinePointByLength(mPos).GetTranslation());
    }
  }
}

void CPathCameraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetCameraManager()->GetPathCameraId() != GetUniqueId()) {
    return;
  }
  CTransform4f xf = GetTransform();
  if (mSpline.GetKnotCount() <= 0) {
    return;
  }

  CVector3f ballLook = logic.GetCameraManager()->GetBallCamera()->GetLookPos();
  if (mFlags & 0x10) {
    if (const CScriptCameraHintMP1* hint = logic.GetCameraManager()->GetCameraHint(mgr)) {
      ballLook.SetY(hint->GetTranslation().GetY());
    }
  }

  const CVector3f toCamera = GetTranslation() - ballLook;
  const CVector3f velocity = logic.GetPlayer()->GetVelocityWR(mgr);
  if (!velocity.IsNormalizable() && toCamera.IsNormalizable()) {
    if (mFlags & 4) {
      SetTransform(mSpline.GetInterpolatedSplinePointByLength(mPos));
    } else {
      SetTransform(CTransform4f::LookAt(GetTranslation(), ballLook, CVector3f::skUpVector, 1.9073486e-06f));
    }
    return;
  }

  xf = MoveAlongSpline(dt, mgr);
  SetTranslation(xf.GetTranslation());
  if (mFlags & 0x20) {
    AvoidDoorCollisions(mgr);
  }
  CVector3f toLook = ballLook - GetTranslation();
  toLook.SetY(0.f);
  if (toLook.IsNormalizable()) {
    SetTransform(CTransform4f::LookAt(GetTranslation(), ballLook, CVector3f::skUpVector, 1.9073486e-06f));
  }
  if (mFlags & 4) {
    SetTransform(xf);
  }
}

void CPathCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

void CPathCameraMP1::Render(const CStateManager& mgr) const {}

void CPathCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_InitializedInArea && GetActive()) {
    mSpline.Initialise(*this, GetConnectionList(), mgr);
    mSpline.UpdateLength();
  }
}
