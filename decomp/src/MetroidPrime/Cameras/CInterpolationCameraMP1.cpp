#include "MetroidPrime/Cameras/CInterpolationCameraMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CSpindleCameraMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"

static const CIncludeExcludeCollisionFilterMP1 skCameraFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_ProjectilePassthrough, kMT_CameraPassthrough, kMT_Player, kMT_Character)));

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

static inline CTransform4f LookFrom(const CVector3f& from, const CVector3f& direction) {
  return CTransform4f::LookAt(from, from + direction, CVector3f::skUpVector, 1.9073486e-06f);
}

CInterpolationCameraMP1::CInterpolationCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float nearz,
                                                 float farz)
: CGameCameraMP1(info, xf, CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), nearz, farz,
                 CCameraManagerMP1::GetDefaultAspectRatio(), kInvalidUniqueId, false, 0, false)
, mTargetId(kInvalidUniqueId)
, mTime(0.f)
, mMaxTime(0.f)
, mStartTransform(CTransform4f::skIdentity)
, mLookPos(CVector3f::skZeroVector)
, mPositionSpeed(0.f)
, mRotationSpeed(0.f)
, mSinusoidal(false)
, mCloseInAngle(2.f * CMath::skPi) {}

CInterpolationCameraMP1::~CInterpolationCameraMP1() {}

void CInterpolationCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {}

bool CInterpolationCameraMP1::InterpolateTransform(const CStateManager& mgr, CTransform4f& xf,
                                                   const CVector3f& targetOrigin, const CVector3f& lookPos,
                                                   float positionSpeed, float rotationSpeed, float dt, float maxTime,
                                                   float curTime) {
  CVector3f position = xf.GetTranslation();
  CVector3f toTarget = targetOrigin - position;
  const float step = positionSpeed * dt;
  bool positionDone = false;
  if (toTarget.IsNormalizable() && toTarget.Magnitude() > step) {
    const float distance = toTarget.Magnitude();
    toTarget.Normalize();
    const float scale = step * Limit(distance / 0.5f, 1.f);
    position += toTarget * scale;
    if (distance < scale) {
      position = targetOrigin;
      positionDone = true;
    }
  } else {
    position = targetOrigin;
    positionDone = true;
  }

  CVector3f lookDelta = lookPos - mLookPos;
  if (lookDelta.Magnitude() > step) {
    const float distance = lookDelta.Magnitude();
    lookDelta.Normalize();
    const float scale = step * Limit(distance / 0.5f, 1.f);
    mLookPos += lookDelta * scale;
  } else {
    mLookPos = lookPos;
  }

  CVector3f lookDir = mLookPos - position;
  if (lookDir.IsNormalizable()) {
    lookDir.Normalize();
  } else {
    lookDir = GetTransform().GetColumn(2);
  }
  const float lookDot = Limit(CVector3f::Dot(xf.GetColumn(2), lookDir), 1.f);
  const float slowdown = Limit(acosf(lookDot) / (CMath::skPi / 6.f), 1.f);
  CVector3f lookDirFlat = lookDir;
  lookDirFlat.SetY(0.f);
  bool rotationDone = false;
  if (lookDirFlat.IsNormalizable()) {
    CTransform4f look = LookFrom(position, lookDir);
    if (lookDot < 0.999999f) {
      const CQuaternion turn =
          CQuaternion::LookAt(xf.GetColumn(2), lookDir, CRelAngle::FromRadians(rotationSpeed * dt * slowdown));
      look = turn.BuildTransform4f() * xf.GetRotation();
    } else {
      rotationDone = true;
    }
    look.SetTranslation(position);
    xf = look;
  } else {
    xf = GetTransform();
    xf.SetTranslation(position);
    rotationDone = true;
  }

  bool collided = false;
  if (CollideCamera(mgr, GetTranslation(), position)) {
    xf = LookFrom(targetOrigin, lookDir);
    collided = true;
  }
  return (positionDone && rotationDone) || collided || (curTime >= maxTime && lookDot >= 0.9999f);
}

bool CInterpolationCameraMP1::CollideCamera(const CStateManager& mgr, const CVector3f& from, const CVector3f& to) {
  const CSphere sphere(GetTranslation(), 0.3f);
  CVector3f direction = to - from;
  if (!direction.IsNormalizable()) {
    return false;
  }
  float distance = direction.NormalizeWithMagnitude();
  CCollisionInfoList list;
  return NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), sphere, skCameraFilter,
                                              CUnitVector3f(AsUnitVector(direction)), distance, list) !=
         NCollisionRayCast::kRR_Miss;
}

bool CInterpolationCameraMP1::InterpolateTransformByTime(const CStateManager& mgr, CTransform4f& xf,
                                                         const CVector3f& targetOrigin, CVector3f lookPos,
                                                         float maxTime, float curTime) {
  if (curTime > maxTime) {
    curTime = maxTime;
  }
  const float t = Limit(curTime / maxTime, 1.f);
  const float eased = Limit(sinf(t * (CMath::skPi / 2.f)), 1.f);
  const float blend = 2.f * t - eased;
  const CVector3f position = targetOrigin + (GetTranslation() - targetOrigin) * (1.f - blend);
  CVector3f lookDir = lookPos - position;
  if (lookDir.IsNormalizable()) {
    lookDir.Normalize();
  } else {
    lookDir = GetTransform().GetColumn(2);
  }
  CVector3f lookDirFlat = lookDir;
  lookDirFlat.SetY(0.f);
  if (lookDirFlat.IsNormalizable()) {
    const float lookDot = Limit(CVector3f::Dot(GetTransform().GetColumn(2), lookDir), 1.f);
    float angle = acosf(lookDot) * (1.f - Limit(2.f * t, 1.f));
    if (angle > mCloseInAngle) {
      angle = mCloseInAngle;
    } else {
      mCloseInAngle = angle;
    }
    CTransform4f look = LookFrom(position, lookDir);
    if (__builtin_fabsf(lookDot) < 0.999999f) {
      const CQuaternion turn =
          CQuaternion::LookAt(lookDir, GetTransform().GetColumn(2), CRelAngle::FromRadians(angle));
      look = LookFrom(position, turn.Transform(lookDir));
    }
    if (CollideCamera(mgr, GetTranslation(), position)) {
      look = LookFrom(targetOrigin, lookDir);
      curTime = maxTime;
    }
    xf = look;
  } else {
    xf = GetTransform();
    xf.SetTranslation(position);
  }
  return curTime >= maxTime;
}

void CInterpolationCameraMP1::SetupInterpolation(const CTransform4f& xf, CVector3f lookPos, TUniqueId targetId,
                                                 bool sinusoidal, float maxTime, float positionSpeed,
                                                 float rotationSpeed, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SetActive(true);
  SetTransform(xf);
  mStartTransform = xf;
  mLookPos = lookPos;
  mTargetId = targetId;
  mSinusoidal = sinusoidal;
  mMaxTime = maxTime;
  mPositionSpeed = positionSpeed;
  mRotationSpeed = rotationSpeed;
  mCloseInAngle = 2.f * CMath::skPi;
  mTime = 0.f;
  if (const CGameCameraMP1* camera = TCastToConstPtr< CGameCameraMP1 >(logic.GetObjectById(targetId))) {
    SetFov(camera->GetFov());
  }
}

void CInterpolationCameraMP1::EndInterpolation(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SetActive(false);
  if (!logic.GetCameraManager()->IsInDebugCamera()) {
    logic.GetCameraManager()->SetCurrentCamera(mTargetId);
  }
}

void CInterpolationCameraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SetFov(logic.GetCameraManager()->GetBallCamera()->GetFov());
  if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    EndInterpolation(mgr);
  }
  mTime += dt;
  if (mTime > mMaxTime) {
    mTime = mMaxTime;
  }
  CTransform4f xf = GetTransform();
  const CGameCameraMP1* target = TCastToConstPtr< CGameCameraMP1 >(logic.GetObjectById(mTargetId));
  if (target == nullptr) {
    EndInterpolation(mgr);
    return;
  }
  const CVector3f targetOrigin = target->GetTranslation();
  const CBallCameraMP1* ballCamera = logic.GetCameraManager()->GetBallCamera();
  CVector3f lookPos = ballCamera->GetLookPos();
  switch (ballCamera->GetBehavior()) {
  case CBallCameraMP1::kBCB_HintFixedPosition:
    if (ballCamera->IsFixedCameraConstrained()) {
      CVector3f direction = lookPos - targetOrigin;
      const float distance = direction.NormalizeOrZeroWithMagnitude();
      lookPos = targetOrigin + ballCamera->ConstrainFixedCamera(direction, mgr) * distance;
    }
    break;
  case CBallCameraMP1::kBCB_SpindleCamera:
    if (const CSpindleCameraMP1* spindle = TCastToConstPtr< CSpindleCameraMP1 >(
            logic.GetObjectById(logic.GetCameraManager()->GetSpindleCameraId()))) {
      const float distance = (logic.GetPlayer()->GetBallPosition() - spindle->GetTranslation()).Magnitude();
      lookPos = spindle->GetTranslation() + spindle->GetTransform().GetColumn(2) * distance;
    }
    break;
  default:
    break;
  }
  const bool done = mSinusoidal ? InterpolateTransformByTime(mgr, xf, targetOrigin, lookPos, mMaxTime, mTime)
                                : InterpolateTransform(mgr, xf, targetOrigin, lookPos, mPositionSpeed, mRotationSpeed,
                                                       dt, mMaxTime, mTime);
  SetTransform(xf);
  if (done) {
    EndInterpolation(mgr);
  }
}

void CInterpolationCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

void CInterpolationCameraMP1::Render(const CStateManager& mgr) const {}

void CInterpolationCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
}
