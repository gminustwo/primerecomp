#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CPathCameraMP1.hpp"
#include "MetroidPrime/Cameras/CSpindleCameraMP1.hpp"
#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraHintMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"

static const CMaterialListMP1 kLineOfSightIncludeList(kMT_Solid);
static const CMaterialListMP1 kLineOfSightExcludeList(kMT_ProjectilePassthrough, kMT_Player, kMT_Character,
                                                      kMT_CameraPassthrough);
static const CMaterialListMP1 kSplineIncludeList(kMT_Solid, kMT_Floor, kMT_Wall);
static const CMaterialListMP1 kSplineExcludeList(kMT_ProjectilePassthrough, kMT_Player, kMT_Character,
                                                 kMT_CameraPassthrough);
static const CMaterialFilterMP1 kLineOfSightFilter =
    CMaterialFilterMP1::MakeIncludeExclude(kLineOfSightIncludeList, kLineOfSightExcludeList);
static const CMaterialFilterMP1 kSplineFilter =
    CMaterialFilterMP1::MakeIncludeExclude(kSplineIncludeList, kSplineExcludeList);
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 kSplineCollisionFilter(kSplineFilter);
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 kLineOfSightCollisionFilter(kLineOfSightFilter);

const ICollisionFilter& NBallCameraMP1::GetLineOfSightCollisionFilter() { return kLineOfSightCollisionFilter; }

static const float skElevation = 2.736f;
static const float skLookAtOffsetTime = 0.25f;

// How far out of what it is in, in diameters, one try after the other.
static const float skPushOut[5] = {0.01f, 0.1f, 0.25f, 0.5f, 1.f};

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

// The tweaks have Z up.
static inline CVector3f FromTweak(const CVector3f& v) { return CVector3f(-v.GetX(), v.GetZ(), v.GetY()); }

SBallToFirstCameraTransitionVarsMP1::SBallToFirstCameraTransitionVarsMP1()
: mPlayerXf(CTransform4f::skIdentity)
, mCamXf(CTransform4f::skIdentity)
, mLookPos(CVector3f::skZeroVector)
, mBehindPos(CVector3f::skZeroVector)
, x78_(CVector3f::skZeroVector)
, mPlayerPos(CVector3f::skZeroVector) {}

SFirstToBallCameraTransitionVarsMP1::SFirstToBallCameraTransitionVarsMP1() {}

void* CBallCameraMP1::TypesMatch(int type) const {
  return type == kTI_CBallCameraMP1 ? const_cast< CBallCameraMP1* >(this) : CGameCameraMP1::TypesMatch(type);
}

CBallCameraMP1::CBallCameraMP1(const CEntityInfoMP1& info, TUniqueId watched, const CTransform4f& xf, float fovy,
                               float nearz, float farz, float aspect)
: CGameCameraMP1(info, xf, fovy, nearz, farz, aspect, watched, false, 0, false)
, mBehavior(kBCB_Default)
, x290_0_(true)
, mChaseAllowed(true)
, mBoostAllowed(true)
, mObscureAvoidance(true)
, mVolumeCollider(true)
, mClampAttitude(false)
, mClampAzimuth(false)
, mClearLOS(true)
, mPrevClearLOS(true)
, mAvoidGeometryFull(false)
, mLookAtBall(false)
, mForceProcessing(false)
, mObtuseDirection(false)
, mNoElevationInterp(false)
, mDirectElevation(false)
, mOverrideLookDir(false)
, mNoElevationVelClamp(false)
, mNoSpline(false)
, x290_18_(false)
, mNearbyDoorClosed(false)
, mNearbyDoorClosing(false)
, x290_21_(false)
, mCurMinDistance(gpTweakBall->GetBallCameraMinSpeedDistance())
, mTargetMinDistance(gpTweakBall->GetBallCameraMinSpeedDistance())
, mMaxDistance(gpTweakBall->GetBallCameraMaxSpeedDistance())
, mBackwardsDistance(gpTweakBall->GetBallCameraBackwardsDistance())
, mElevation(skElevation)
, mCurAnglePerSecond(gpTweakBall->GetBallCameraAnglePerSecond())
, mTargetAnglePerSecond(gpTweakBall->GetBallCameraAnglePerSecond())
, mAttitudeRange(1.553343f)
, mAzimuthRange(1.553343f)
, mLookAtOffset(FromTweak(gpTweakBall->GetBallCameraOffset()))
, mLookPosAhead(CVector3f::skZeroVector)
, mFixedLookPos(CVector3f::skZeroVector)
, mLookPos(CVector3f::skZeroVector)
, mNextLookXf(CTransform4f::skIdentity)
, mSpring(gpTweakBall->GetBallCameraSpringConstant(), gpTweakBall->GetBallCameraSpringMax(),
          gpTweakBall->GetBallCameraSpringTardis())
, mCentroidSpring(gpTweakBall->GetBallCameraCentroidSpringConstant(), gpTweakBall->GetBallCameraCentroidSpringMax(),
                  gpTweakBall->GetBallCameraCentroidSpringTardis())
, mLookAtSpring(gpTweakBall->GetBallCameraLookAtSpringConstant(), gpTweakBall->GetBallCameraLookAtSpringMax(),
                gpTweakBall->GetBallCameraLookAtSpringTardis() * 1.1f)
, mCentroidDistanceSpring(gpTweakBall->GetBallCameraCentroidDistanceSpringConstant(),
                          gpTweakBall->GetBallCameraCentroidDistanceSpringMax(),
                          gpTweakBall->GetBallCameraCentroidDistanceSpringTardis())
, mDampedPos(CVector3f::skZeroVector)
, mSmallCentroid(0.f, 0.f, 1.f)
, mMediumCentroid(0.f, 0.f, 1.f)
, mLargeCentroid(0.f, 0.f, 1.f)
, mSmallObscuredCount(0)
, mMediumObscuredCount(0)
, mLargeObscuredCount(0)
, mSmallColliderIndex(0)
, mMediumColliderIndex(0)
, mLargeColliderIndex(0)
, mPrevBallPos(CVector3f::skZeroVector)
, mBallVelFlat(0.f)
, mMaxBallVel(0.f)
, mBallDelta(CVector3f::skZeroVector)
, mBallDeltaFlat(CVector3f::skZeroVector)
, mSpeedFactor(0.f)
, mSpeedingTime(0.f)
, mIdealLookVec(CVector3f::skZeroVector)
, mPredictedLookPos(CVector3f::skZeroVector)
, mAvoidGeomCycle(0)
, mColliderMag(1.f)
, mClearColliderThreshold(0.2f)
, mCollidersBox(CAABox::skZeroBox)
, mObscuredTime(0.f)
, mObscuringMaterial(kMT_NoStepLogic)
, mUnobscureMag(0.f)
, mSplineIntermediatePos(CVector3f::skZeroVector)
, mObscuringObjectId(kInvalidUniqueId)
, mSplineState(kBSS_Invalid)
, mReevalSplineEnd(false)
, mSplineCtrl(0.f)
, mSplineCtrlRange(0.f)
, mSpline(false)
, mCollisionExcludeList(kMT_NoStepLogic)
, mBehindFloorOrWall(false)
, mElevInterpTimer(0.f)
, mElevInterpStart(0.f)
, mTooCloseActorId(kInvalidUniqueId)
, mTooCloseActorDistance(10000.f)
, mPendingFailsafe(false)
, x4f8_(0.f)
, x4fc_(0.f)
, x500_(0.f)
, x504_(2.f)
, x508_(0.f)
, x50c_(0.f)
, mState(kBCS_Default)
, mChaseElevation(gpTweakBall->GetBallCameraChaseElevation())
, mChaseDistance(gpTweakBall->GetBallCameraChaseDistance())
, mChaseAnglePerSecond(gpTweakBall->GetBallCameraChaseAnglePerSecond())
, mChaseLookAtOffset(FromTweak(gpTweakBall->GetBallCameraChaseLookAtOffset()))
, mChaseSpring(gpTweakBall->GetBallCameraChaseSpringConstant(), gpTweakBall->GetBallCameraChaseSpringMax(),
               gpTweakBall->GetBallCameraChaseSpringTardis())
, mBoostElevation(gpTweakBall->GetBallCameraBoostElevation())
, mBoostDistance(gpTweakBall->GetBallCameraBoostDistance())
, mBoostAnglePerSecond(gpTweakBall->GetBallCameraBoostAnglePerSecond())
, mBoostLookAtOffset(FromTweak(gpTweakBall->GetBallCameraBoostLookAtOffset()))
, mBoostSpring(gpTweakBall->GetBallCameraBoostSpringConstant(), gpTweakBall->GetBallCameraBoostSpringMax(),
               gpTweakBall->GetBallCameraBoostSpringTardis())
, mOverrideBallToCam(CVector3f::skZeroVector)
, mConservativeDoorCamDistance(gpTweakBall->GetConservativeDoorCameraDistance())
, mCollisionActorId(kInvalidUniqueId)
, mClampVelTimer(0.f)
, mClampVelRange(0.f)
, mShortMoveCount(0)
, mBallToFirst(NEW SBallToFirstCameraTransitionVarsMP1)
, mFirstToBall(NEW SFirstToBallCameraTransitionVarsMP1)
, mLookAtOffsetStart(FromTweak(gpTweakBall->GetBallCameraOffset()))
, mLookAtOffsetEnd(FromTweak(gpTweakBall->GetBallCameraOffset()))
, mLookAtOffsetTime(0.f)
, x5bc_(0.f)
, x5c0_(0)
, x5c4_(0.f) {
  SetupColliders(mSmallColliders, 7.f * 0.33f, 7.f * 0.33f, 0.1f, 3, 2.f, 0.5f, -1.5707964f);
  SetupColliders(mMediumColliders, 7.f * 0.66f, 7.f * 0.66f, 0.1f, 6, 2.f, 0.5f, -1.5707964f);
  SetupColliders(mLargeColliders, 7.f, 7.f, 0.1f, 12, 2.f, 0.5f, -1.5707964f);
}

void CBallCameraMP1::SetupColliders(TColliders& out, float xMag, float yMag, float radius, int count, float k,
                                    float max, float startAngle) {
  out.reserve(count);
  float angle = startAngle;
  for (int i = 0; i < count; ++i) {
    float y = cosf(angle) * yMag;
    if (angle > 1.5707964f) {
      y *= 0.25f;
    }
    out.push_back(CCameraColliderMP1(radius, CVector3f(sinf(angle) * xMag, y, 0.f), CCameraSpringMP1(k, max, 1.f), 1.f));
    angle += 6.2831855f / float(count);
  }
}

CBallCameraMP1::~CBallCameraMP1() {}

void CBallCameraMP1::TeleportColliders(TColliders& colliders, CVector3f pos) {
  for (int i = 0; i < colliders.size(); ++i) {
    colliders[i].SetRealPosition(pos);
    colliders[i].SetDesiredPosition(pos);
    colliders[i].SetLookAtPosition(pos);
  }
}

void CBallCameraMP1::ForceCollidersPosition(const CVector3f& pos, CStateManager& mgr) {
  mDampedPos = pos;
  TeleportColliders(mSmallColliders, pos);
  TeleportColliders(mMediumColliders, pos);
  TeleportColliders(mLargeColliders, pos);
  if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mCollisionActorId))) {
    actor->SetTranslation(pos);
  }
}

void CBallCameraMP1::TeleportLookAtStuff(CStateManager& mgr) {
  mLookPos = GameLogicMP1(mgr).GetPlayer()->GetBallPosition();
  mLookPos.SetY(mLookPos.GetY() + mLookAtOffset.GetY());
  mLookPosAhead = mLookPos;
  mFixedLookPos = mLookPos;
}

void CBallCameraMP1::TeleportCamera(const CTransform4f& xf, CStateManager& mgr) {
  SetTransform(xf);
  ForceCollidersPosition(xf.GetTranslation(), mgr);
}

void CBallCameraMP1::ResetToTweaks(CStateManager& mgr) {
  mBehavior = kBCB_Default;
  mChaseAllowed = true;
  mBoostAllowed = true;
  mObscureAvoidance = true;
  mVolumeCollider = true;
  mClampAttitude = false;
  mClampAzimuth = false;
  mTargetMinDistance = gpTweakBall->GetBallCameraMinSpeedDistance();
  mMaxDistance = gpTweakBall->GetBallCameraMaxSpeedDistance();
  mBackwardsDistance = gpTweakBall->GetBallCameraBackwardsDistance();
  mSpring = CCameraSpringMP1(gpTweakBall->GetBallCameraSpringConstant(), gpTweakBall->GetBallCameraSpringMax(),
                             gpTweakBall->GetBallCameraSpringTardis());
  mCentroidDistanceSpring = CCameraSpringMP1(gpTweakBall->GetBallCameraCentroidDistanceSpringConstant(),
                                             gpTweakBall->GetBallCameraCentroidDistanceSpringMax(),
                                             gpTweakBall->GetBallCameraCentroidDistanceSpringTardis());
  SetLookAtOffset(FromTweak(gpTweakBall->GetBallCameraOffset()));
  mChaseLookAtOffset = FromTweak(gpTweakBall->GetBallCameraChaseLookAtOffset());
  mElevation = skElevation;
  mAttitudeRange = 1.5707964f;
  mAzimuthRange = 1.5707964f;
  InterpolateFOV(GetFov(), CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), 1.f, 0.f);
  mTargetAnglePerSecond = gpTweakBall->GetBallCameraAnglePerSecond();
  mNoElevationInterp = false;
  mDirectElevation = false;
  mOverrideLookDir = false;
  mNoElevationVelClamp = false;
  mNoSpline = false;
  x290_18_ = false;
}

void CBallCameraMP1::SetLookAtOffset(CVector3f offset) {
  if (!close_enough(offset, mLookAtOffsetEnd, 0.0001f)) {
    mLookAtOffsetStart = mLookAtOffset;
    mLookAtOffsetEnd = offset;
    mLookAtOffsetTime = 0.f;
  }
}

void CBallCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mSpring.Reset();
  mCentroidSpring.Reset();
  mLookAtSpring.Reset();
  mCentroidDistanceSpring.Reset();
  mChaseSpring.Reset();
  mBoostSpring.Reset();
  mCurMinDistance = gpTweakBall->GetBallCameraMinSpeedDistance();
  mElevation = skElevation;

  const CVector3f desired = FindDesiredPosition(mCurMinDistance, mElevation, xf.GetColumn(2), mgr, false);
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(GetWatchedObject()));
  if (player == nullptr) {
    return;
  }
  SnapLookAtOffset();
  TeleportLookAtStuff(mgr);
  mIdealLookVec = mLookAtOffset;
  mPredictedLookPos = mLookPos;
  CVector3f toLook = mLookPos - desired;
  toLook.SetY(0.f);
  if (toLook.IsNormalizable()) {
    TeleportCamera(CTransform4f::LookAt(desired, mLookPos, CVector3f::skUpVector, 1.9073486e-06f), mgr);
  } else {
    CTransform4f camera = player->CreateTransformFromMovementDirection();
    camera.SetTranslation(desired);
    TeleportCamera(camera, mgr);
    logic.GetCameraManager()->CancelInterpolation(mgr, GetUniqueId());
  }

  mBallVelFlat = 0.f;
  mMaxBallVel = 0.f;
  mCurMinDistance = mTargetMinDistance;
  mBallDeltaFlat = CVector3f::skZeroVector;
  mBallDelta = CVector3f::skZeroVector;
  mObtuseDirection = false;
  mSpeedFactor = 0.f;
  mPrevBallPos = player->GetBallPosition();
  mDampedPos = GetTranslation();
  mSmallCentroid = CVector3f::skZeroVector;
  mMediumCentroid = CVector3f::skZeroVector;
  mLargeCentroid = CVector3f::skZeroVector;
  mSmallObscuredCount = 0;
  mMediumObscuredCount = 0;
  mLargeObscuredCount = 0;
  mSmallColliderIndex = 0;
  mMediumColliderIndex = 0;
  mLargeColliderIndex = 0;
  mAvoidGeomCycle = 0;
  mColliderMag = 1.f;
  mAvoidGeometryFull = true;
  mForceProcessing = true;
  Think(0.1f, mgr);
  mAvoidGeometryFull = false;
  mForceProcessing = false;
  x5bc_ = 0.f;
  x5c4_ = 0.f;
}

void CBallCameraMP1::SnapLookAtOffset() {
  mLookAtOffset = mLookAtOffsetEnd;
  mLookAtOffsetTime = skLookAtOffsetTime;
}

void CBallCameraMP1::UpdateCollidersDistances(TColliders& colliders, float xMag, float yMag, float startAngle) {
  float angle = startAngle;
  for (int i = 0; i < colliders.size(); ++i) {
    float y = cosf(angle) * yMag;
    if (angle > 1.5707964f) {
      y *= 0.25f;
    }
    colliders[i].SetDesiredPosition(CVector3f(-Limit(sinf(angle), 1.f) * xMag, y, 0.f));
    angle += 6.2831855f / float(colliders.size());
  }
}

// The centroid of the area between the free colliders; Z says if there is one.
CVector3f CBallCameraMP1::CalculateCollidersCentroid(const TColliders& colliders, int obscured) const {
  const int count = colliders.size();
  if (count < 3) {
    return CVector3f(0.f, 0.f, 1.f);
  }
  float sumX = 0.f;
  float sumY = 0.f;
  float sumCross = 0.f;
  int blocked = 0;
  int prev = count - 1;
  for (int i = 0; i < count; ++i) {
    const CCameraColliderMP1& a = colliders[prev];
    const CCameraColliderMP1& b = colliders[i];
    if (a.GetOcclusionCount() < 2 && b.GetOcclusionCount() < 2) {
      const float scale = a.GetScale();
      const float ax = scale * -a.GetPosition().GetX();
      const float ay = scale * a.GetPosition().GetY();
      const float bx = scale * -b.GetPosition().GetX();
      const float by = scale * b.GetPosition().GetY();
      const float cross = ax * by - ay * bx;
      sumX += (ax + bx) * cross;
      sumY += (ay + by) * cross;
      sumCross += cross;
    } else {
      ++blocked;
    }
    prev = i;
  }
  if (float(blocked) / float(count) <= mClearColliderThreshold) {
    return CVector3f(0.f, 0.f, 1.f);
  }
  if (sumCross == 0.f) {
    return CVector3f(0.f, 0.f, 2.f);
  }
  return CVector3f(sumX / (sumCross * 3.f), sumY / (sumCross * 3.f), 0.f);
}

CVector3f CBallCameraMP1::ApplyColliders() {
  const CVector3f small = CalculateCollidersCentroid(mSmallColliders, mSmallObscuredCount);
  const CVector3f medium = CalculateCollidersCentroid(mMediumColliders, mMediumObscuredCount);
  const CVector3f large = CalculateCollidersCentroid(mLargeColliders, mLargeObscuredCount);
  mSmallCentroid = small.GetZ() == 0.f ? small : CVector3f::skZeroVector;
  float x = mSmallCentroid.GetX();
  float y = mSmallCentroid.GetY();
  mMediumCentroid = medium.GetZ() == 0.f ? medium : CVector3f::skZeroVector;
  x += mMediumCentroid.GetX();
  y += mMediumCentroid.GetY();
  mLargeCentroid = large.GetZ() == 0.f ? large : CVector3f::skZeroVector;
  x += mLargeCentroid.GetX();
  y += mLargeCentroid.GetY();

  if (mClearLOS) {
    x /= 1.5f;
  }
  y /= 3.f;
  if (!mClearLOS && mObscuringObjectId == kInvalidUniqueId) {
    float xScale = 1.5f;
    float yScale = 1.f;
    if (mObscuringMaterial.HasMaterial(kMT_Floor)) {
      yScale += 2.f * mUnobscureMag;
    }
    if (mObscuringMaterial.HasMaterial(kMT_Wall)) {
      xScale += 3.f * CMath::Clamp(0.f, mUnobscureMag - 0.25f, 1.f);
    }
    x *= xScale;
    y *= yScale;
  }
  if (!mVolumeCollider) {
    return CVector3f::skZeroVector;
  }
  if (__builtin_fabsf(x) < 0.05f) {
    x = 0.f;
  }
  if (__builtin_fabsf(y) < 0.05f) {
    y = 0.f;
  }
  if (mClearLOS) {
    y *= 0.5f;
  }
  return CVector3f(-x, y, 0.f);
}

int CBallCameraMP1::CountObscuredColliders(const TColliders& colliders) const {
  int count = 0;
  for (int i = 0; i < colliders.size(); ++i) {
    if (colliders[i].GetOcclusionCount() >= 2) {
      ++count;
    }
  }
  return count;
}

CAABox CBallCameraMP1::CalculateCollidersBoundingBox(const TColliders& colliders, const CStateManager& mgr) const {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  CAABox box(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  for (int i = 0; i < colliders.size(); ++i) {
    box.AccumulateBounds(colliders[i].GetRealPosition());
  }
  box.AccumulateBounds(player->GetTranslation());
  return box;
}

CVector3f CBallCameraMP1::AvoidGeometryFull(const CTransform4f& xf, TNearList& nearList, float dt,
                                            CStateManager& mgr) {
  UpdateColliders(xf, mSmallColliders, mSmallColliderIndex, mSmallColliders.size(), 4.f, nearList, dt, mgr);
  UpdateColliders(xf, mMediumColliders, mMediumColliderIndex, mMediumColliders.size(), 4.f, nearList, dt, mgr);
  UpdateColliders(xf, mLargeColliders, mLargeColliderIndex, mLargeColliders.size(), 4.f, nearList, dt, mgr);
  return ApplyColliders();
}

// A few of them each time.
CVector3f CBallCameraMP1::AvoidGeometry(const CTransform4f& xf, TNearList& nearList, float dt, CStateManager& mgr) {
  switch (mAvoidGeomCycle) {
  case 0:
    UpdateColliders(xf, mSmallColliders, mSmallColliderIndex, 1, 4.f, nearList, dt, mgr);
    break;
  case 1:
    UpdateColliders(xf, mMediumColliders, mMediumColliderIndex, 3, 4.f, nearList, dt, mgr);
    break;
  case 2:
  case 3:
    UpdateColliders(xf, mLargeColliders, mLargeColliderIndex, 4, 4.f, nearList, dt, mgr);
    break;
  default:
    break;
  }
  ++mAvoidGeomCycle;
  if (mAvoidGeomCycle >= 4) {
    mAvoidGeomCycle = 0;
  }
  return ApplyColliders();
}

CTransform4f CBallCameraMP1::FindDesiredTransform(CVector3f direction, CStateManager& mgr) {
  if (!direction.IsNormalizable()) {
    direction = CVector3f(-0.f, 0.f, 1.f);
  }
  float distance = mCurMinDistance;
  float elevation = mElevation;
  ConstrainUpOffsetAndDistance(elevation, distance, 0.f, mgr);
  const CVector3f pos = FindDesiredPosition(distance, elevation, direction, mgr, false);
  UpdateLookAtPosition(0.f, mgr);
  return CTransform4f::LookAt(pos, mLookPos, CVector3f::skUpVector, 1.9073486e-06f);
}

// Looks ahead of the ball, further the faster it is.
void CBallCameraMP1::UpdateLookAtPosition(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(GetWatchedObject()));
  if (player == nullptr) {
    return;
  }
  const CVector3f ballPos = player->GetBallPosition();
  if (player->GetMorphBallTransitionState()) {
    mLookPos = ballPos;
    mLookPos.SetY(mLookPos.GetY() + mLookAtOffset.GetY());
    mLookPosAhead = mLookPos;
    mFixedLookPos = mLookPos;
    x5c4_ = 0.f;
    return;
  }

  CVector3f direction = player->GetMovementDirection();
  direction.Normalize();
  x5c4_ = CMath::FastMin(x5c4_ + dt, 1.f);
  const float part = NBlendUtils::LinearInterpolant(0.f, x5c4_, 1.f);
  CVector3f offset(part * (mSpeedFactor * mLookAtOffset.GetX()), mLookAtOffset.GetY(),
                   part * (mSpeedFactor * mLookAtOffset.GetZ()));
  if (mChaseAllowed && (mState == kBCS_Chase || mBehavior == kBCB_FreezeLookPosition)) {
    offset = CVector3f(mSpeedFactor * mChaseLookAtOffset.GetX(), mChaseLookAtOffset.GetY(),
                       mSpeedFactor * mChaseLookAtOffset.GetZ());
  }
  if (logic.GetCameraManager()->IsInInterpolationCamera()) {
    offset = CVector3f(0.f, mLookAtOffset.GetY(), 0.f);
    x5c4_ = 0.f;
  }
  const CTransform4f rotation = player->CreateTransformFromMovementDirection().GetRotation();
  if (mBallDeltaFlat.IsNormalizable()) {
    offset = rotation * offset;
  }

  const CVector3f previous = mLookPos;
  CVector3f look = ballPos + offset;
  mLookPosAhead = look;
  mFixedLookPos = ballPos + CVector3f(0.f, offset.GetY(), 0.f);
  CVector3f delta = previous - look;
  const float length = delta.Magnitude();
  if (delta.IsNormalizable()) {
    delta.Normalize();
  }
  const float scale = 1.f + 2.f * CMath::Clamp(0.f, mSpeedingTime / 3.f, 1.f);
  // Doesn't lag behind when it wasn't updated in the last frame.
  const uint frame = logic.GetCameraManager()->GetUpdateCount();
  const uint lastFrame = x5c0_;
  float distance = mLookAtSpring.ApplyDistanceSpringNoMax(0.f, length, scale * dt);
  if (frame - lastFrame >= 2) {
    distance = 0.f;
  }
  x5c0_ = frame;
  if (distance > 0.0001f) {
    look += distance * delta;
  }
  if (mLookAtBall) {
    mLookPos = ballPos;
    mLookPos.SetY(mLookPos.GetY() + mLookAtOffset.GetY());
  } else {
    mLookPos = look;
  }

  switch (mBehavior) {
  case kBCB_HintFixedPosition:
  case kBCB_HintFixedTransform:
  case kBCB_SpindleCamera:
    mLookPos = mFixedLookPos;
    mLookPosAhead = mFixedLookPos;
    break;
  default:
    if (logic.GetCameraManager()->IsInInterpolationCamera()) {
      mLookPos = mLookPosAhead;
      mFixedLookPos = mLookPosAhead;
    }
    break;
  }
  if (mDirectElevation) {
    mLookPos.SetY(ballPos.GetY() + mLookAtOffset.GetY());
    mLookPosAhead.SetY(mLookPos.GetY());
    mFixedLookPos.SetY(mLookPos.GetY());
  }
  if (mOverrideLookDir && logic.GetCameraManager()->GetCameraHint(mgr) != nullptr) {
    const CVector3f forward = logic.GetCameraManager()->GetCameraHint(mgr)->GetTransform().GetColumn(2);
    mLookPos = forward * 10.f + GetTranslation();
    mLookPosAhead = mLookPos;
    mFixedLookPos = mLookPos;
  }
}

void CBallCameraMP1::UpdateObjectTooCloseId(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mTooCloseActorDistance = 1000000.f;
  mTooCloseActorId = kInvalidUniqueId;
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  const CVector3f cameraPos = GetTranslation();
  for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GetGameObjectSmallList(kGOL_PlatformAndDoor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(*object->GetEntityMP1());
    if (door == nullptr || door->GetAreaId() != logic.GetPlayer()->GetAreaId()) {
      continue;
    }
    const float cameraDistance = (door->GetTranslation() - cameraPos).Magnitude();
    const float ballDistance = (door->GetTranslation() - ballPos).Magnitude();
    const float distance = CMath::FastMin(cameraDistance, ballDistance);
    if (distance < 30.f && distance < mTooCloseActorDistance) {
      mTooCloseActorId = door->GetUniqueId();
      mTooCloseActorDistance = distance;
    }
  }
}

// Turns around the way it looks only slowly while it looks nearly straight up or down.
CTransform4f CBallCameraMP1::LimitZRotation(const CTransform4f& from, const CTransform4f& to, float dt) {
  CTransform4f result = to;
  if (__builtin_fabsf(from.GetColumn(2).GetY()) > 0.9f && __builtin_fabsf(to.GetColumn(2).GetY()) > 0.9f) {
    CVector3f right = from.GetColumn(0);
    if (!(CVector3f::Dot(right, to.GetColumn(0)) > 0.999f)) {
      const CQuaternion turn = CQuaternion::ShortestRotationArcClamped(
          CUnitVector3f(right), CUnitVector3f(to.GetColumn(0)), CRelAngle::FromDegrees(dt + dt));
      right = turn.BuildTransform4f() * from.GetColumn(0);
      if (!(__builtin_fabsf(CVector3f::Dot(right, to.GetColumn(2))) > 0.999f)) {
        const CVector3f up = CVector3f::Cross(to.GetColumn(2), right).AsNormalized();
        right = CVector3f::Cross(up, to.GetColumn(2).AsNormalized());
        result = CTransform4f::FromColumns(right, up, to.GetColumn(2), to.GetTranslation());
      }
    }
  }
  return result;
}

void CBallCameraMP1::UpdatePlayerMovement(float dt, CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  mMaxBallVel = __builtin_fabsf(player->GetActualBallMaxVelocity(mgr, dt));
  const CVector3f ballPos = player->GetBallPosition();
  mBallDelta = ballPos - mPrevBallPos;
  mBallDeltaFlat = mBallDelta;
  mBallDeltaFlat.SetY(0.f);
  if (mBallDeltaFlat.IsNormalizable()) {
    mBallVelFlat = mBallDeltaFlat.Magnitude() / dt;
  } else {
    mBallVelFlat = 0.f;
  }
  mPrevBallPos = ballPos;

  mObtuseDirection = false;
  CVector3f toBall = ballPos - GetTranslation();
  toBall.SetY(0.f);
  if (toBall.IsNormalizable()) {
    toBall.Normalize();
    const float angle = acosf(Limit(CVector3f::Dot(toBall, player->GetMovementDirection()), 1.f));
    if (__builtin_fabsf(angle) > 1.7453293f) {
      mObtuseDirection = true;
    }
  }

  mSpeedFactor = 0.f;
  const float speed = mBallVelFlat - 4.f;
  if (speed > 0.f) {
    const float radians = speed / (mMaxBallVel - 4.f) * 90.f * 0.017453292f;
    mSpeedFactor = Limit(__builtin_fabsf(sinf(radians)), 1.f);
  }
  mCurMinDistance = mTargetMinDistance + mSpeedFactor * (mMaxDistance - mTargetMinDistance);
  if (mSpeedFactor > 0.5f && player->GetPlayerMovementState() == NPlayer::kMS_OnGround) {
    mSpeedingTime += mSpeedFactor * dt;
  } else {
    mSpeedingTime = 0.f;
  }
  mSpeedingTime = CMath::Clamp(0.f, mSpeedingTime, 3.f);
}

// Stays at its height while a floor is in the way, then returns within a second.
CVector3f CBallCameraMP1::AvoidGround(CVector3f pos, float dt) {
  if (mElevation < 2.f) {
    return pos;
  }
  if (!mClearLOS && mObscuringMaterial.HasMaterial(kMT_Floor)) {
    mElevInterpTimer = 1.f;
    pos.SetY(GetTranslation().GetY());
    mElevInterpStart = GetTranslation().GetY();
  } else if (mElevInterpTimer > 0.f) {
    mElevInterpTimer -= dt;
    const float timer = CMath::Clamp(0.f, mElevInterpTimer, 1.f);
    pos.SetY(mElevInterpStart + (1.f - timer) * (pos.GetY() - mElevInterpStart));
  }
  return pos;
}

// Not close to the surface.
CVector3f CBallCameraMP1::CheckAgainstWaterPlane(CVector3f pos, CStateManager& mgr) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CScriptWaterMP1* water =
          TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(logic.GetPlayer()->InFluidId()))) {
    const float surface = water->GetTriggerBoundsWR().GetMaxPoint().GetY();
    const float y = pos.GetY();
    const float height = y - surface;
    if (y >= surface && height <= 0.25f) {
      pos.SetY(surface + 0.25f);
    } else if (y < surface && height >= -0.12f) {
      pos.SetY(surface + -0.12f);
    }
  }
  return pos;
}

bool CBallCameraMP1::CheckDoorProximity(const CVector3f& pos, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(
      logic.GetObjectById(logic.GetCameraManager()->GetBallCamera()->GetTooCloseActorId()));
  if (door == nullptr || door->IsOpen()) {
    return false;
  }
  const rstl::optional_object< CAABox > bounds = door->GetTouchBounds();
  const CAABox around(pos + CVector3f(-0.3f, -0.3f, -0.3f), pos + CVector3f(0.3f, 0.3f, 0.3f));
  if (!bounds.valid() || !bounds->DoBoundsOverlap(around)) {
    return false;
  }
  const CScriptDockMP1* dock = TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(door->GetDockId()));
  if (dock == nullptr) {
    return false;
  }
  return __builtin_fabsf(dock->GetDockPlane().GetHeight(pos)) < 1.15f;
}

void CBallCameraMP1::UpdateUsingSpindleCamera(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CSpindleCameraMP1* camera =
          TCastToPtr< CSpindleCameraMP1 >(logic.ObjectById(logic.GetCameraManager()->GetSpindleCameraId()))) {
    TeleportCamera(camera->GetTransform(), mgr);
    mLookAtBall = true;
  }
}

void CBallCameraMP1::UpdateUsingPathCamera(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CPathCameraMP1* camera =
          TCastToPtr< CPathCameraMP1 >(logic.ObjectById(logic.GetCameraManager()->GetPathCameraId()))) {
    TeleportCamera(camera->GetTransform(), mgr);
    mLookAtBall = true;
  }
}

CVector3f CBallCameraMP1::TweenVelocity(const CVector3f& current, const CVector3f& wanted, float rate, float dt) {
  CVector3f result = current;
  const CVector3f delta = wanted - current;
  if (delta.IsNormalizable()) {
    const float part = Limit(delta.Magnitude() / (rate * dt), 1.f);
    result += delta.AsNormalized() * rate * dt * part;
  } else {
    result = wanted;
  }
  return result;
}

CVector3f CBallCameraMP1::LimitVelocity(CVector3f current, CVector3f delta, float dt) {
  float length = delta.Magnitude();
  if (mClampVelTimer > 0.f && delta.IsNormalizable() && !mObtuseDirection) {
    delta = delta.AsNormalized() * Limit(length, mClampVelRange);
  }
  return delta;
}

void CBallCameraMP1::UpdateAngularSpeed(float dt) {
  const float delta = mTargetAnglePerSecond - mCurAnglePerSecond;
  if (__builtin_fabsf(delta) >= 0.0017453292f) {
    mCurAnglePerSecond += dt * 10.471975f * Limit(delta / 3.1415927f, 1.f);
  } else {
    mCurAnglePerSecond = mTargetAnglePerSecond;
  }
}

void CBallCameraMP1::CheckDoorStartedClosing(TUniqueId id) {
  if (id == mTooCloseActorId) {
    mNearbyDoorClosing = true;
  }
}

void CBallCameraMP1::CheckDoorFinishedClosing(TUniqueId id) {
  if (id == mTooCloseActorId) {
    mNearbyDoorClosed = true;
  }
}

bool CBallCameraMP1::ShouldShortCircuitThink(const CStateManager& mgr) const {
  const CPlayerMP1::EPlayerCameraState state = GameLogicMP1(mgr).GetPlayer()->GetCameraState();
  return state != CPlayerMP1::kCS_Ball && state != CPlayerMP1::kCS_Two && state != CPlayerMP1::kCS_Transitioning &&
         !mForceProcessing;
}

void CBallCameraMP1::BlendLookAtOffset(float dt) {
  if (mLookAtOffsetTime < skLookAtOffsetTime) {
    mLookAtOffsetTime = CMath::FastMin(skLookAtOffsetTime, mLookAtOffsetTime + dt);
    const float part = NBlendUtils::LinearInterpolant(0.f, mLookAtOffsetTime, skLookAtOffsetTime);
    mLookAtOffset = (1.f - part) * mLookAtOffsetStart + part * mLookAtOffsetEnd;
  } else {
    mLookAtOffset = mLookAtOffsetEnd;
  }
}

void CBallCameraMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TAreaId area = mgr.AreaManager()->GetCurrentAreaId();
  logic.SetEntityAreaId(*this, area);
  UpdatePlayerMovement(dt, mgr);
  CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(mCollisionActorId));
  if (actor != nullptr) {
    logic.SetEntityAreaId(*actor, area);
  }

  if (ShouldShortCircuitThink(mgr) && logic.GetCameraManager()->GetCurrentCameraId() != GetUniqueId()) {
    if (actor != nullptr) {
      actor->SetActive(false);
    }
    BlendLookAtOffset(dt);
    return;
  }
  if (actor != nullptr) {
    actor->SetActive(true);
  }

  const CTransform4f old = GetTransform();
  if (logic.GetPlayer()->GetBombJumpCount() != 1) {
    BlendLookAtOffset(dt);
    UpdateLookAtPosition(dt, mgr);
  }
  CheckFailSafe(dt, mgr);
  UpdateObjectTooCloseId(mgr);
  UpdateAngularSpeed(dt);

  switch (mState) {
  case kBCS_Default:
  case kBCS_Chase:
  case kBCS_Boost:
    switch (mBehavior) {
    case kBCB_Default:
    case kBCB_FreezeLookPosition:
    case kBCB_HintBallToCam:
    case kBCB_PathCameraDesiredPos:
      if (mSplineState != kBSS_Invalid) {
        UpdateUsingAvoidance(dt, mgr);
      } else {
        UpdateUsingColliders(dt, mgr);
      }
      break;
    case kBCB_HintFixedPosition:
    case kBCB_HintFixedTransform:
      UpdateUsingFixedCamera(dt, mgr);
      break;
    case kBCB_PathCamera:
      UpdateUsingPathCamera(dt, mgr);
      break;
    case kBCB_SpindleCamera:
      UpdateUsingSpindleCamera(dt, mgr);
      break;
    default:
      break;
    }
    break;
  case kBCS_ToBall:
  case kBCS_FromBall:
    UpdateUsingTransitions(dt, mgr);
    break;
  default:
    break;
  }

  CTransform4f xf = LimitZRotation(old, GetTransform(), dt);
  xf = ValidateCameraTransform(xf, old);
  SetTransform(xf);
}

void CBallCameraMP1::SetState(EBallCameraState state, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (state) {
  case kBCS_ToBall: {
    const CTransform4f xf = logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform();
    TeleportCamera(xf, mgr);
    InterpolateFOV(logic.GetCameraManager()->GetFirstPersonCamera()->GetFov(),
                   CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), 1.f, 0.f);
    mSplineState = kBSS_Invalid;
  }
  case kBCS_Default:
  case kBCS_Chase:
  case kBCS_Boost:
    logic.SetGameState(CStateManagerGameLogicMP1::kGS_Running);
    break;
  case kBCS_FromBall:
    logic.GetCameraManager()->CancelInterpolation(mgr, GetUniqueId());
    logic.SetGameState(CStateManagerGameLogicMP1::kGS_Running);
    InterpolateFOV(GetFov(), CCameraManagerMP1::GetDefaultFirstPersonVerticalFOV(), 1.f, 0.f);
    mSplineState = kBSS_Invalid;
    break;
  default:
    break;
  }
  mState = state;
}

void CBallCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {
  if (input.GetControllerIndex() != 0) {
    return;
  }
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(GameLogicMP1(mgr).GetObjectById(GetWatchedObject()));
  if (player == nullptr || player->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
    return;
  }
  switch (mState) {
  case kBCS_Default:
    if (mChaseAllowed && mgr.GetCommandFrame().GetDigitalPressedInput(
                             NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(0x18)), input,
                             CCommandFrame::kFM_Filtered)) {
      SetState(kBCS_Chase, mgr);
    }
    break;
  case kBCS_Chase:
    if (!mgr.GetCommandFrame().GetDigitalHeldInput(
            NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(0x18)), input,
            CCommandFrame::kFM_Filtered) ||
        player->IsInFreeLook()) {
      SetState(kBCS_Default, mgr);
    }
    break;
  case kBCS_Boost:
    if (!player->GetMorphBall()->IsBoosting()) {
      SetState(kBCS_Default, mgr);
    }
    break;
  default:
    break;
  }
  if (mBoostAllowed && mState != kBCS_Boost &&
      (player->GetMorphBall()->IsBoosting() || player->GetMorphBall()->GetBoostChargeTimer() > 0.f)) {
    SetState(kBCS_Boost, mgr);
  }
}

void CBallCameraMP1::OverrideCameraInfo(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptCameraHintMP1* hint = logic.GetCameraManager()->GetCameraHint(mgr);
  if (hint == nullptr) {
    return;
  }
  ResetToTweaks(mgr);
  mBehavior = hint->GetBehaviorType();
  const CCameraOverrideInfoMP1& info = hint->GetInfo();
  mChaseAllowed = (hint->GetOverrideFlags() & 2) != 0;
  mBoostAllowed = (hint->GetOverrideFlags() & 4) != 0;
  mObscureAvoidance = (hint->GetOverrideFlags() & 8) != 0;
  mVolumeCollider = (hint->GetOverrideFlags() & 0x10) != 0;
  if (hint->GetOverrideFlags() & 0x40) {
    mLookAtBall = true;
  }
  mNoElevationInterp = (hint->GetOverrideFlags() & 0x4000) != 0;
  mDirectElevation = (hint->GetOverrideFlags() & 0x8000) != 0;
  mOverrideLookDir = (hint->GetOverrideFlags() & 0x10000) != 0;
  mNoElevationVelClamp = (hint->GetOverrideFlags() & 0x20000) != 0;
  mNoSpline = (hint->GetOverrideFlags() & 0x80000) != 0;
  x290_18_ = (hint->GetOverrideFlags() & 0x80000) != 0;

  if (hint->GetOverrideFlags() & 0x400000) {
    mTargetMinDistance = info.mMinDist;
  }
  if (hint->GetOverrideFlags() & 0x800000) {
    mMaxDistance = info.mMaxDist;
  }
  if (hint->GetOverrideFlags() & 0x1000000) {
    mBackwardsDistance = info.mBackwardsDist;
  }
  if (hint->GetOverrideFlags() & 0x80000000) {
    mElevation = info.mElevation;
  }
  if (hint->GetOverrideFlags() & 0x2000000) {
    SetLookAtOffset(info.mLookAtOffset);
  }
  if (hint->GetOverrideFlags() & 0x4000000) {
    mChaseLookAtOffset = info.mChaseLookAtOffset;
  }
  if (hint->GetOverrideFlags() & 0x10000000) {
    mClampAttitude = true;
    mAttitudeRange = info.mAttitudeRange;
  } else {
    mClampAttitude = false;
  }
  if (hint->GetOverrideFlags() & 0x20000000) {
    mClampAzimuth = true;
    mAzimuthRange = info.mAzimuthRange;
  } else {
    mClampAzimuth = false;
  }
  x290_21_ = info.x68_;
  if (hint->GetOverrideFlags() & 0x8000000) {
    InterpolateFOV(GetFov(), info.mFov, 1.f, 0.f);
  }
  if (hint->GetOverrideFlags() & 0x40000000) {
    mTargetAnglePerSecond = info.mAnglePerSecond;
  }
  if (hint->GetOverrideFlags() & 0x200) {
    logic.GetPlayer()->EnableControlInterpolation(info.mControlInterpDur);
  } else {
    logic.GetPlayer()->DisableControlInterpolation();
  }

  switch (hint->GetBehaviorType()) {
  case kBCB_Default:
    if (hint->GetOverrideFlags() & 0x20) {
      TeleportLookAtStuff(mgr);
      if (hint->GetOverrideFlags() & 0x40000) {
        const CVector3f playerPos = logic.GetPlayer()->GetTranslation();
        CVector3f direction =
            playerPos - logic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetTranslation();
        direction.SetY(0.f);
        if (direction.IsNormalizable()) {
          direction.Normalize();
        } else {
          direction = logic.GetPlayer()->GetMovementDirection();
        }
        TeleportCamera(FindDesiredTransform(direction, mgr), mgr);
      } else {
        TeleportCamera(CTransform4f::LookAt(hint->GetTranslation(), mLookPos, CVector3f::skUpVector, 1.9073486e-06f),
                       mgr);
      }
    }
    break;
  case kBCB_FreezeLookPosition:
  case kBCB_HintInitializePosition:
    if (hint->GetOverrideFlags() & 0x20) {
      TeleportLookAtStuff(mgr);
      float distance = mCurMinDistance;
      float elevation = mElevation;
      ConstrainUpOffsetAndDistance(elevation, distance, 0.f, mgr);
      const CVector3f pos =
          FindDesiredPosition(distance, elevation, logic.GetPlayer()->GetMovementDirection(), mgr, false);
      TeleportCamera(CTransform4f::LookAt(pos, mFixedLookPos, CVector3f::skUpVector, 1.9073486e-06f), mgr);
    }
    break;
  case kBCB_HintBallToCam: {
    const CVector3f ballToCam = info.mBallToCam;
    mOverrideBallToCam = ballToCam;
    TeleportLookAtStuff(mgr);
    CVector3f pos = ballToCam + logic.GetPlayer()->GetBallPosition();
    if (hint->GetOverrideFlags() & 1) {
      const float distance = CVector2f(ballToCam.GetX(), ballToCam.GetZ()).Magnitude();
      const CVector3f direction = -CVector3f(ballToCam.GetX(), 0.f, ballToCam.GetZ()).AsNormalizedOrZero();
      pos = FindDesiredPosition(distance, ballToCam.GetY(), direction, mgr, false);
    }
    TeleportCamera(CTransform4f::LookAt(pos, mLookPos, CVector3f::skUpVector, 1.9073486e-06f), mgr);
    break;
  }
  case kBCB_HintFixedPosition:
    TeleportLookAtStuff(mgr);
    TeleportCamera(CTransform4f::LookAt(hint->GetTranslation(), mLookPos, CVector3f::skUpVector, 1.9073486e-06f),
                   mgr);
    break;
  case kBCB_HintFixedTransform:
    TeleportLookAtStuff(mgr);
    TeleportCamera(hint->GetTransform(), mgr);
    break;
  default:
    break;
  }
  if (hint->GetOverrideFlags() & 0x20) {
    logic.GetCameraManager()->CancelInterpolation(mgr, GetUniqueId());
  }
}

void CBallCameraMP1::Render(const CStateManager& mgr) const {}

CVector3f CBallCameraMP1::GetContactPoint(const CCollisionInfoList& infos, const CCollisionContact& contact,
                                          const CVector3f& pos) {
  const CVector3f& point = contact.GetCollisionPoint(infos);
  if (contact.GetType() != CCollisionContact::kCT_Edge) {
    return point;
  }
  if (contact.GetPointCount() <= 1) {
    return contact.GetCollisionPoint(infos);
  }
  const CVector3f& first = contact.GetContactPoint(infos, 0);
  const CVector3f edge = contact.GetContactPoint(infos, 1) - first;
  if (edge.IsNormalizable()) {
    const CVector3f direction = edge.AsNormalized();
    return first + direction * CVector3f::Dot(direction, pos - first);
  }
  return first;
}

void CBallCameraMP1::SnapLookAtPositions(const CVector3f& pos) {
  mLookPos = pos;
  mLookPosAhead = pos;
  mFixedLookPos = pos;
}

bool CBallCameraMP1::ConstrainUpOffsetAndDistance(float& elevation, float& distance, float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = logic.GetPlayer();
  const CVector3f ballPos = player->GetBallPosition();
  const CVector3f ballToCam = GetTranslation() - ballPos;
  float ballToCamFlat = 0.f;
  if (ballToCam.IsNormalizable()) {
    ballToCamFlat = CVector2f(ballToCam.GetX(), ballToCam.GetZ()).Magnitude();
  }

  const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(mTooCloseActorId));
  const float wanted = distance;
  float newDistance = wanted;
  float stretch = 1.f;
  float baseElevation = elevation;
  float springSpeed = 1.f;
  bool doorClose = false;
  if (door != nullptr && !door->IsBallDoor()) {
    stretch = Limit(__builtin_fabsf(mTooCloseActorDistance / (wanted * 3.f)), 1.f);
    doorClose = mTooCloseActorDistance < wanted * 3.f;
    if (door->IsOpen()) {
      newDistance = mConservativeDoorCamDistance + stretch * (wanted - mConservativeDoorCamDistance);
    } else {
      newDistance = (wanted - 5.f) * stretch + 5.f;
    }
    if (mObtuseDirection) {
      newDistance *= mSpeedFactor + 1.f;
    }
    baseElevation = door->IsOpen() ? 0.75f : 1.5f;
    springSpeed = 4.f;
  }
  distance = mSpring.ApplyDistanceSpring(newDistance, ballToCamFlat, springSpeed * dt);
  elevation = baseElevation + stretch * (elevation - baseElevation);
  return doorClose;
}

CVector3f CBallCameraMP1::ConstrainYawAngle(const CPlayerMP1& player, float distance, float yawSpeed, float dt,
                                            CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f playerToCam = GetTranslation() - player.GetTranslation();
  playerToCam.SetY(0.f);

  CVector3f lookDir = player.GetTransform().GetColumn(2);
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    lookDir = player.GetMovementDirection();
    const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(mTooCloseActorId));
    if ((door == nullptr || !door->IsOpen()) && (mState == kBCS_Chase || mState == kBCS_Boost)) {
      lookDir = player.GetLeaveMorphDirection();
    }
  }
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    lookDir = player.GetLeaveMorphDirection();
  }
  lookDir.SetY(0.f);
  if (lookDir.IsNormalizable()) {
    lookDir.Normalize();
  } else {
    lookDir = -playerToCam;
  }
  if (!playerToCam.IsNormalizable()) {
    return -lookDir;
  }
  playerToCam.Normalize();

  const float cosine = Limit(CVector3f::Dot(playerToCam, -lookDir), 1.f);
  const float angle = acosf(cosine);
  if (cosine >= 0.99999f) {
    return -lookDir;
  }
  const float part = CMath::Clamp(0.f, angle / yawSpeed, 1.f);
  const CQuaternion turn = CQuaternion::LookAt(CUnitVector3f(playerToCam), CUnitVector3f(-lookDir),
                                               CRelAngle::FromRadians(distance * dt * part));
  return turn.Transform(playerToCam);
}

void CBallCameraMP1::UpdateTransform(const CVector3f& lookDir, const CVector3f& pos, float dt, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f newLookDir = lookDir;
  if (mOverrideLookDir && logic.GetCameraManager()->GetCameraHint(mgr) != nullptr) {
    newLookDir = logic.GetCameraManager()->GetCameraHint(mgr)->GetTransform().GetColumn(2);
  }
  CVector3f lookDirFlat = newLookDir;
  lookDirFlat.SetY(0.f);
  if (!lookDirFlat.IsNormalizable()) {
    SetTranslation(pos);
    return;
  }
  CVector3f oldLookDir = GetTransform().GetColumn(2);
  if (!oldLookDir.IsNormalizable()) {
    SetTransform(CTransform4f::LookAt(pos, pos + newLookDir, CVector3f::skUpVector, 1.9073486e-06f));
    return;
  }
  oldLookDir.Normalize();

  const float cosine = Limit(CVector3f::Dot(oldLookDir, newLookDir), 1.f);
  if (__builtin_fabsf(cosine) >= 0.9999999f) {
    SetTransform(CTransform4f::LookAt(pos, pos + newLookDir, CVector3f::skUpVector, 1.9073486e-06f));
  } else {
    const float part = CMath::Clamp(0.f, acosf(cosine) / (dt * 1.0471976f), 1.f);
    float angle = mCurAnglePerSecond * part * dt;
    const float upDown = __builtin_fabsf(Limit(CVector3f::Dot(newLookDir, CVector3f(0.f, 1.f, 0.f)), 1.f));
    float maxAngle = dt * 12.566371f * (1.f - upDown);
    if (mSplineState == kBSS_Nav) {
      maxAngle = dt * 4.1887903f;
      if (angle > maxAngle) {
        angle = maxAngle;
      }
    }
    if (angle > maxAngle && !logic.GetPlayer()->GetMorphBallTransitionState() && upDown > 0.999f) {
      angle = maxAngle;
    }
    if (mState == kBCS_Boost) {
      angle = part * mBoostAnglePerSecond * dt;
    } else if (mState == kBCS_Chase && mChaseAllowed) {
      angle = part * mChaseAnglePerSecond * dt;
    }

    CQuaternion turn;
    if (mLookAtBall || logic.GetCameraManager()->IsInInterpolationCamera()) {
      mLookAtBall = false;
      turn = CQuaternion::LookAt(CUnitVector3f(oldLookDir), CUnitVector3f(newLookDir),
                                 CRelAngle::FromRadians(2.f * CMath::skPi));
    } else {
      turn = CQuaternion::LookAt(CUnitVector3f(oldLookDir), CUnitVector3f(newLookDir), CRelAngle::FromRadians(angle));
    }
    SetTransform(turn.BuildTransform4f() * GetTransform().GetRotation());
  }
  SetTranslation(pos);
}

bool CBallCameraMP1::CheckAvoidanceConditions(CStateManager& mgr) const {
  if (mState == kBCS_ToBall) {
    return false;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetCameraManager()->IsInInterpolationCamera() ||
      logic.GetPlayer()->GetMorphBall()->GetSpiderBallState() == CMorphBallMP1::kSBS_Active ||
      mSplineState != kBSS_Invalid) {
    return false;
  }
  return mBehavior < kBCB_HintFixedPosition || mBehavior > kBCB_SpindleCamera;
}

CVector3f CBallCameraMP1::ConstrainFixedCamera(const CVector3f& direction, CStateManager& mgr) const {
  const CScriptCameraHintMP1* hint = GameLogicMP1(mgr).GetCameraManager()->GetCameraHint(mgr);
  if (hint == nullptr) {
    return direction;
  }
  CVector3f hintDir = hint->GetTransform().GetColumn(2);
  CVector3f hintDirFlat(hintDir.GetX(), 0.f, hintDir.GetZ());
  if (hintDir.IsNormalizable() && hintDirFlat.IsNormalizable()) {
    hintDir.Normalize();
    hintDirFlat.Normalize();
  } else {
    hintDir = CVector3f(-0.f, 0.f, 1.f);
    hintDirFlat = CVector3f(-0.f, 0.f, 1.f);
  }
  CVector3f directionFlat(direction.GetX(), 0.f, direction.GetZ());
  if (direction.IsNormalizable() && directionFlat.IsNormalizable()) {
    directionFlat.Normalize();
  } else {
    directionFlat = hintDirFlat;
  }

  float attitude = acosf(Limit(CVector3f::Dot(direction, directionFlat), 1.f));
  if (mClampAttitude) {
    const float hintAttitude = acosf(Limit(CVector3f::Dot(hintDir, hintDirFlat), 1.f));
    attitude = hintAttitude + Limit(attitude - hintAttitude, mAttitudeRange);
  }
  if (direction.GetY() >= 0.f) {
    attitude = -attitude;
  }
  float azimuth = acosf(Limit(CVector3f::Dot(directionFlat, hintDirFlat), 1.f));
  if (mClampAzimuth) {
    azimuth = Limit(azimuth, mAzimuthRange);
  }
  if (directionFlat.GetZ() * hintDirFlat.GetX() - directionFlat.GetX() * hintDirFlat.GetZ() >= 0.f) {
    azimuth = -azimuth;
  }

  const CQuaternion yaw = CQuaternion::YawRotation(CRelAngle::FromRadians(azimuth));
  const CVector3f turned = yaw.Transform(hintDirFlat);
  CVector3f axis(-turned.GetZ(), 0.f, turned.GetX());
  axis.Normalize();
  const CQuaternion pitch = CQuaternion::AxisAngle(CUnitVector3f(axis.GetX(), axis.GetY(), axis.GetZ()),
                                                   CRelAngle::FromRadians(-attitude));
  return pitch.Transform(turned);
}

void CBallCameraMP1::UpdateUsingFixedCamera(float dt, CStateManager& mgr) {
  const CScriptCameraHintMP1* hint = GameLogicMP1(mgr).GetCameraManager()->GetCameraHint(mgr);
  if (hint == nullptr) {
    return;
  }
  switch (mBehavior) {
  case kBCB_HintFixedPosition: {
    const CVector3f hintPos = hint->GetTranslation();
    CVector3f direction = mLookPos - hintPos;
    if (direction.IsNormalizable()) {
      direction = ConstrainFixedCamera(direction.AsNormalized(), mgr);
      if ((hint->GetOverrideFlags() & 0x40) != 0) {
        mLookAtBall = true;
      }
      UpdateTransform(direction, hintPos, dt, mgr);
    }
    break;
  }
  case kBCB_HintFixedTransform:
    SetTransform(hint->GetTransform());
    break;
  default:
    break;
  }
  ForceCollidersPosition(GetTranslation(), mgr);
}

void CBallCameraMP1::TakeDrasticAction(float dt, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  float distance = mCurMinDistance;
  float elevation = mElevation;
  ConstrainUpOffsetAndDistance(elevation, distance, dt, mgr);
  const CVector3f pos =
      FindDesiredPosition(distance, elevation, logic.GetPlayer()->GetMovementDirection(), mgr, true);
  SetTranslation(pos);
  mLookPos = GameLogicMP1(mgr).GetPlayer()->GetBallPosition();
  mLookPos.SetY(mLookPos.GetY() + mLookAtOffset.GetY());
  mLookPosAhead = mLookPos;
  mFixedLookPos = mLookPos;
  const CTransform4f xf = CTransform4f::LookAt(pos, mLookPos, CVector3f::skUpVector, 1.9073486e-06f);
  SetTransform(xf);
  ForceCollidersPosition(xf.GetTranslation(), mgr);
  logic.GetCameraManager()->CancelInterpolation(mgr, GetUniqueId());
  mPendingFailsafe = false;
  mObscuredTime = 0.f;
}

void CBallCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered: {
    mCollisionActorId = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
        true, mgr, GetTransform(), GetOwnerGOC()->EntityGOC()->GetAreaId(), GetUniqueId(), 0.3f, 1.f);
    if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mCollisionActorId)) {
      CCollisionActorMP1* actor = static_cast< CCollisionActorMP1* >(entity);
      actor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                      CMaterialListMP1(kMT_Player, kMT_CameraPassthrough)));
      actor->MaterialList() = CMaterialListMP1(kMT_ProjectilePassthrough, kMT_ScanPassthrough, kMT_SeeThrough,
                                               kMT_CameraPassthrough);
      actor->SetTranslation(GetTranslation());
      actor->SetPhysicsActive(mgr, false);
      actor->SetLastNonCollidingState(
          CMotionStateMP1(GetTranslation(), CNUQuaternion::BuildFromAxisAngle(CVector3f::skForwardVector, 0.f),
                          CVector3f::skZeroVector, CAxisAngle::ZeroRotation()));
    }
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                               CMaterialListMP1(), CMaterialListMP1(kMT_Solid, kMT_ProjectilePassthrough, kMT_Player,
                                                                    kMT_Character, kMT_CameraPassthrough)));
    RemoveMaterial(kMT_Solid, mgr);
    break;
  }
  case kSM_Deleted:
    GameLogicMP1(mgr).DeleteObjectRequest(mCollisionActorId);
    mCollisionActorId = kInvalidUniqueId;
    break;
  default:
    break;
  }
}

bool CBallCameraMP1::ProjectSphereBetweenPositions(const CVector3f& from, const CVector3f& to, float radius,
                                                   float& distance, const CStateManager& mgr) const {
  CVector3f delta = to - from;
  const float length = delta.NormalizeOrZeroWithMagnitude();
  if (close_enough(length, 0.f)) {
    return false;
  }
  const CIncludeCollisionFilter materialFilter(CCollisionFilterList(0x10));
  float met = length;
  if (NPhysicsCollision::GetSweptCollision_Boolean(
          *mgr.PhysicsWorld(), CSphere(from, radius), NBallCameraMP1::GetLineOfSightCollisionFilter(), materialFilter,
          CUnitVector3f(delta.GetX(), delta.GetY(), delta.GetZ()), met) &&
      met < length) {
    distance = met;
    return true;
  }
  return false;
}

bool CBallCameraMP1::SpecialProjectSphereBetweenPositions(const CVector3f& from, const CVector3f& to, float radius,
                                                          float& distance, const CStateManager& mgr) {
  CVector3f delta = to - from;
  const float length = delta.NormalizeOrZeroWithMagnitude();
  if (close_enough(length, 0.f)) {
    return false;
  }
  const CPassAllCollisionFilter materialFilter;
  float met = length;
  if (NPhysicsCollision::GetSweptCollision_Boolean(
          *mgr.PhysicsWorld(), CSphere(from, radius), kLineOfSightCollisionFilter, materialFilter,
          CUnitVector3f(delta.GetX(), delta.GetY(), delta.GetZ()), met) &&
      met < length) {
    distance = met;
    return true;
  }
  return false;
}

CVector3f CBallCameraMP1::GetBSplinePoint(const rstl::vector< CVector3f >& points, float time) {
  float at = float(points.size() - 3) * time;
  uint index = 0;
  while (at > 1.f) {
    at -= 1.f;
    ++index;
  }
  return CMath::GetBezierPoint(points[index], points[index + 1], points[index + 2], points[index + 3], at);
}

void CBallCameraMP1::UpdateColliders(const CTransform4f& xf, TColliders& colliders, int& index, int count,
                                     float tolerance, TNearList& nearList, float dt, CStateManager& mgr) {
  if (index >= colliders.size()) {
    return;
  }
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  mIdealLookVec = CVector3f(-0.f, gpTweakPlayer->GetPlayerBallHalfExtent(),
                            mSpeedFactor * gpTweakBall->GetBallCameraOffset().GetY());
  mPredictedLookPos = player->GetMovementDirection() * mIdealLookVec.GetZ();
  mPredictedLookPos.SetY(mIdealLookVec.GetY());
  mPredictedLookPos += player->GetTranslation();
  const CTransform4f lookXf =
      CTransform4f::LookAt(xf.GetTranslation(), mPredictedLookPos, CVector3f::skUpVector, 1.9073486e-06f);
  const CVector3f center = lookXf.GetTranslation();
  for (int i = 0; i < count; ++i) {
    CVector3f localPos = colliders[index].GetDesiredPosition();
    CVector3f worldPos = lookXf.Rotate(localPos) + lookXf.GetTranslation();
    if ((colliders[index].GetRealPosition() - worldPos).Magnitude() < 0.1f) {
      localPos = colliders[index].GetPosition();
      worldPos = colliders[index].GetRealPosition();
    }
    CVector3f centerToCollider = worldPos - center;
    const float length = centerToCollider.Magnitude();
    if (centerToCollider.IsNormalizable()) {
      centerToCollider.Normalize();
      const CIncludeExcludeCollisionFilter filter(CIncludeCollisionFilter(CCollisionFilterList(0x14000)),
                                                  CExcludeCollisionFilter(CCollisionFilterList(5)));
      const CFixedLengthRay ray(lookXf.GetTranslation(), CUnitVector3f(centerToCollider),
                                length + colliders[index].GetRadius());
      NPhysicsCollision::SRayResult result;
      if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, filter, result) != 0) {
        worldPos = lookXf.GetTranslation() +
                   centerToCollider * (result.mDistance - colliders[index].GetRadius());
        localPos = lookXf.GetRotation().GetInverse() * (worldPos - lookXf.GetTranslation());
      }
    }
    colliders[index].SetRealPosition(worldPos);
    colliders[index].SetPosition(localPos);
    const CVector3f lookAt = centerToCollider * length * (1.f / tolerance) * mSpeedFactor + mPredictedLookPos;
    colliders[index].SetLookAtPosition(lookAt);
    const CIncludeCollisionFilter filter(CCollisionFilterList(0x4000));
    const CFixedLengthRay lookRay(worldPos, lookAt);
    if (NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), lookRay, filter, kInvalidPhysicsObjectId) == 0) {
      colliders[index].SetOcclusionCount(0);
    } else {
      colliders[index].SetOcclusionCount(colliders[index].GetOcclusionCount() + 1);
    }
    ++index;
    if (index == colliders.size()) {
      index = 0;
    }
  }
}

CVector3f CBallCameraMP1::MoveCollisionActor(const CVector3f& pos, float dt, CStateManager& mgr,
                                             EUpdateUnableToMove update) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(mCollisionActorId));
  if (actor == nullptr) {
    return pos;
  }
  const CVector3f delta = pos - actor->GetTranslation();
  if (!delta.IsNormalizable() || delta.Magnitude() < 0.01f) {
    actor->Stop(mgr);
    return actor->GetTranslation();
  }

  const CVector3f oldVelocity = actor->GetVelocityWR(mgr);
  const CVector3f oldPos = actor->GetTranslation();
  CVector3f velocity = delta / dt;
  velocity = LimitVelocity(oldVelocity, velocity, dt);
  actor->SetVelocityWR(mgr, velocity);
  actor->SetPhysicsActive(mgr, true);
  actor->AddMaterial(kMT_Solid, mgr);
  CCollisionActorMP1* collisionActor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(mCollisionActorId));
  MovePhysicsObjectForCameraCollisionTest(
      mgr, *collisionActor, actor->GetTranslation() + collisionActor->GetVelocityWR(mgr) * dt, dt, update);

  CVector3f missed = actor->GetTranslation() - pos;
  if (missed.IsNormalizable() && missed.Magnitude() > 0.1f) {
    actor->SetTranslation(oldPos);
    actor->SetVelocityWR(mgr, TweenVelocity(oldVelocity, velocity, 50.f, dt));
    MovePhysicsObjectForCameraCollisionTest(
        mgr, *collisionActor, actor->GetTranslation() + collisionActor->GetVelocityWR(mgr) * dt, dt, kUU_No);
    missed = actor->GetTranslation() - pos;
    if (missed.Magnitude() > 0.1f) {
      ++mShortMoveCount;
    } else {
      mShortMoveCount = 0;
    }
  } else {
    actor->Stop(mgr);
    mShortMoveCount = 0;
  }
  actor->SetPhysicsActive(mgr, false);
  actor->RemoveMaterial(kMT_Solid, mgr);
  return actor->GetTranslation();
}

void CBallCameraMP1::CheckFailSafe(float dt, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  mPrevClearLOS = mClearLOS;
  CVector3f toBall = ballPos - GetTranslation();
  const float length = toBall.Magnitude();
  toBall.Normalize();

  TEntityList nearList;
  logic.BuildNearList(nearList, GetTranslation(), toBall, length, kLineOfSightFilter, nullptr);
  const CRayCastResultMP1 result = logic.RayWorldIntersection(mObscuringObjectId, GetTranslation(), toBall, length,
                                                              kLineOfSightCollisionFilter, nearList);
  if (result.IsValid()) {
    mObscuringMaterial = result.GetMaterial();
    CVector3f ballTop = ballPos;
    ballTop.SetY(ballTop.GetY() + gpTweakPlayer->GetPlayerBallHalfExtent());
    const CVector3f playerPos = logic.GetPlayer()->GetTranslation();
    const bool clearAbove = logic.LineOfSightTest(GetTranslation(), ballTop, nearList, kLineOfSightCollisionFilter,
                                                  logic.GetPlayerActor());
    const bool clearBelow = logic.LineOfSightTest(GetTranslation(), playerPos, nearList,
                                                  kLineOfSightCollisionFilter, logic.GetPlayerActor());
    if (!clearAbove && !clearBelow) {
      mClearLOS = false;
      if (mPrevClearLOS) {
        mSplineIntermediatePos = ballPos;
        if (CheckAvoidanceConditions(mgr) && !mNoSpline && mObscuringMaterial.HasMaterial(kMT_Floor) &&
            logic.LineOfSightTest(ballPos, ballPos + CVector3f(-0.f, -2.5f, 0.f), nearList,
                                  kLineOfSightCollisionFilter, nullptr)) {
          SetupAvoidLedgeStuff(mgr);
        }
      }
    }
  } else {
    mClearLOS = true;
    mObscuringMaterial = CMaterialListMP1(kMT_NoStepLogic);
  }

  if (!mClearLOS) {
    mObscuredTime += dt;
    if (CheckAvoidanceConditions(mgr) && !mNoSpline && mObscuringMaterial.HasMaterial(kMT_Pillar)) {
      SetupAvoidPillarsStuff(mgr);
    }
  } else {
    mObscuredTime = 0.f;
  }
  mUnobscureMag = CMath::Clamp(0.f, mObscuredTime / 2.f, 1.f);
  if (mObscureAvoidance &&
      (mObscuredTime > 2.f || (mObscuredTime > 1.f && mTooCloseActorId != kInvalidUniqueId)) && !mClearLOS &&
      mSplineState == kBSS_Invalid) {
    mPendingFailsafe = true;
  } else {
    mPendingFailsafe = false;
  }

  bool act = mPendingFailsafe;
  if ((GetTranslation() - ballPos).Magnitude() < gpTweakPlayer->GetPlayerBallHalfExtent() + 0.3f) {
    act = true;
  }
  if (mNearbyDoorClosed) {
    mNearbyDoorClosed = false;
    if (result.IsValid()) {
      act = true;
    }
  }
  if (mNearbyDoorClosing) {
    mNearbyDoorClosing = false;
    if (CheckDoorProximity(GetTranslation(), mgr)) {
      act = true;
    }
  }
  if (act) {
    TakeDrasticAction(dt, mgr);
  }
}

// Whether the camera can fly along the spline; if not, what is in the way.
bool CBallCameraMP1::ValidateAvoidanceSpline(CMaterialListMP1& material, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId id = kInvalidUniqueId;
  TEntityList nearList;
  rstl::reserved_vector< CRayCastResultMP1, 12 > there;
  rstl::reserved_vector< CRayCastResultMP1, 12 > back;
  for (float time = 0.f; time < 12.f;) {
    const CVector3f from = mSpline.GetInterpolatedSplinePointByTime(time, 12.f);
    time += 1.f;
    const CVector3f to = mSpline.GetInterpolatedSplinePointByTime(time, 12.f);
    const CVector3f delta = to - from;
    if (delta.Magnitude() > 0.1f) {
      there.push_back(logic.RayWorldIntersection(id, from, delta.AsNormalized(), delta.Magnitude(),
                                                 kSplineCollisionFilter, nearList));
      back.push_back(logic.RayWorldIntersection(id, to, -delta.AsNormalized(), delta.Magnitude(),
                                                kSplineCollisionFilter, nearList));
    } else {
      there.push_back(CRayCastResultMP1());
      back.push_back(CRayCastResultMP1());
    }
  }
  for (int i = 0; i < there.size(); ++i) {
    if (there[i].IsValid()) {
      CVector3f delta = there[i].GetPoint() - back[i].GetPoint();
      if (close_enough(delta.Magnitude(), 0.f)) {
        delta = mSpline.GetInterpolatedSplinePointByTime(float(i) + 1.f, 12.f) - there[i].GetPoint();
      }
      if (delta.Magnitude() > 0.3f) {
        material = there[i].GetMaterial();
        return false;
      }
    }
  }
  return true;
}

// Around a pillar, on the side it moves to.
void CBallCameraMP1::SetupAvoidPillarsStuff(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  mSplineState = kBSS_Arc;
  mReevalSplineEnd = false;
  mSpline.ClearKnots(4);
  mSpline.AddKnot(GetTranslation(), CVector3f(-0.f, 0.f, 1.f));
  float distance = mCurMinDistance;
  float elevation = mElevation;
  ConstrainUpOffsetAndDistance(elevation, distance, 0.f, mgr);

  CVector3f halfway = GetTranslation() + (ballPos - GetTranslation()) * 0.5f;
  halfway.SetY(GetTranslation().GetY());
  CVector3f delta = GetTranslation() - halfway;
  CQuaternion turn = CQuaternion::YawRotation(CRelAngle::FromRadians(0.7853982f));
  if (CVector3f::Cross(logic.GetPlayer()->GetMovementDirection(), GetTransform().GetColumn(2)).GetY() >= 0.f) {
    turn = CQuaternion::YawRotation(CRelAngle::FromRadians(-0.7853982f));
  }

  delta = turn.Transform(delta);
  CVector3f knot1 = halfway + delta;
  knot1.SetY(GetTranslation().GetY());
  TUniqueId id = kInvalidUniqueId;
  TEntityList nearList;
  CRayCastResultMP1 result = logic.RayWorldIntersection(id, knot1, -delta.AsNormalized(), delta.Magnitude(),
                                                        kLineOfSightCollisionFilter, nearList);
  if (result.IsValid()) {
    knot1 = result.GetPoint() + delta.AsNormalized() * 1.5f;
  } else {
    knot1 = halfway + delta;
  }
  mSpline.AddKnot(knot1, CVector3f(-0.f, 0.f, 1.f));

  delta = turn.Transform(delta);
  CVector3f knot2 = halfway + delta;
  knot2.SetY(GetTranslation().GetY());
  result = logic.RayWorldIntersection(id, knot2, -delta.AsNormalized(), delta.Magnitude(),
                                      kLineOfSightCollisionFilter, nearList);
  if (result.IsValid()) {
    knot2 = result.GetPoint() + delta.AsNormalized() * 2.f;
  } else {
    knot2 = halfway + delta;
  }
  mSpline.AddKnot(knot2, CVector3f(-0.f, 0.f, 1.f));

  delta = turn.Transform(delta);
  CVector3f knot3 = halfway + delta;
  knot3.SetY(GetTranslation().GetY());
  result = logic.RayWorldIntersection(id, knot3, -delta.AsNormalized(), delta.Magnitude(),
                                      kLineOfSightCollisionFilter, nearList);
  if (result.IsValid()) {
    knot3 = result.GetPoint() + delta.AsNormalized() * 2.f;
  } else {
    knot3 = halfway + delta;
  }
  mSpline.AddKnot(knot3, CVector3f(-0.f, 0.f, 1.f));

  CMaterialListMP1 material;
  if (!ValidateAvoidanceSpline(material, mgr) && material.HasMaterial(kMT_Wall)) {
    delta = knot1 - halfway;
    result = logic.RayWorldIntersection(id, knot1, -delta.AsNormalized(), delta.Magnitude(),
                                        kLineOfSightCollisionFilter, nearList);
    if (result.IsValid() && !result.GetMaterial().HasMaterial(kMT_Pillar)) {
      mSpline.SetKnotPosition(1, result.GetPoint() - delta.AsNormalized() * 0.3f * 1.25f);
    }
    delta = knot2 - halfway;
    result = logic.RayWorldIntersection(id, knot2, -delta.AsNormalized(), delta.Magnitude(),
                                        kLineOfSightCollisionFilter, nearList);
    if (result.IsValid() && !result.GetMaterial().HasMaterial(kMT_Pillar)) {
      mSpline.SetKnotPosition(2, result.GetPoint() - delta.AsNormalized() * 0.3f * 1.25f);
    }
    mSpline.UpdateLength();
    if (!ValidateAvoidanceSpline(material, mgr)) {
      mSplineState = kBSS_Invalid;
      return;
    }
  }
  mSplineCtrl = 0.5f;
  mSplineCtrlRange = 0.5f;
  mSpline.UpdateLength();
  mCollisionExcludeList = CMaterialListMP1();
}

// Over a ledge, down to the ball.
void CBallCameraMP1::SetupAvoidLedgeStuff(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  TUniqueId id = kInvalidUniqueId;
  TEntityList nearList;
  const CRayCastResultMP1 result = logic.RayWorldIntersection(id, ballPos, CVector3f(-0.f, -1.f, 0.f), 20.f,
                                                              kLineOfSightCollisionFilter, nearList);
  const float down = result.IsValid() ? CMath::Clamp(0.f, result.GetTime() / 20.f, 1.f) : 1.f;

  mSplineState = kBSS_Nav;
  mReevalSplineEnd = true;
  mBehindFloorOrWall = false;
  mSpline.ClearKnots(4);
  mSpline.AddKnot(GetTranslation(), CVector3f(-0.f, 0.f, 1.f));
  float distance = mCurMinDistance;
  float elevation = mElevation;
  ConstrainUpOffsetAndDistance(elevation, distance, 0.f, mgr);

  CVector3f knot1 = mSplineIntermediatePos;
  knot1.SetY(GetTranslation().GetY());
  mSpline.AddKnot(knot1, CVector3f(-0.f, 0.f, 1.f));
  const CVector3f knot2 = knot1 + (mSplineIntermediatePos - GetTranslation()) * (down + 0.5f);
  mSpline.AddKnot(knot2, CVector3f(-0.f, 0.f, 1.f));

  CVector3f toBall = ballPos - knot2;
  toBall.SetY(0.f);
  if (toBall.IsNormalizable()) {
    toBall.Normalize();
  } else {
    toBall = logic.GetPlayer()->GetMovementDirection();
  }
  mSpline.AddKnot(FindDesiredPosition(distance, elevation, toBall, mgr, false), CVector3f(-0.f, 0.f, 1.f));
  mSpline.UpdateLength();

  CMaterialListMP1 material;
  mBehindFloorOrWall = false;
  mCollisionExcludeList = CMaterialListMP1(kMT_Floor, kMT_Ceiling);
  if (!ValidateAvoidanceSpline(material, mgr) &&
      (material.HasMaterial(kMT_Floor) || material.HasMaterial(kMT_Wall))) {
    mSpline.SetKnotPosition(2, CVector3f(knot1.GetX(), knot2.GetY(), knot1.GetZ()));
    mSpline.UpdateLength();
    if (!ValidateAvoidanceSpline(material, mgr) && material.HasMaterial(kMT_Floor)) {
      mBehindFloorOrWall = true;
      mCollisionExcludeList = CMaterialListMP1();
    }
  }
  mSplineCtrl = down * 0.5f + 2.f;
  mSplineCtrlRange = 2.5f;
}

void CBallCameraMP1::UpdateUsingAvoidance(float dt, CStateManager& mgr) {
  if (mState == kBCS_ToBall || mState == kBCS_FromBall) {
    mSplineState = kBSS_Invalid;
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mSplineState == kBSS_Nav) {
    switch (mBehavior) {
    case kBCB_HintFixedPosition:
    case kBCB_HintFixedTransform:
    case kBCB_PathCameraDesiredPos:
    case kBCB_PathCamera:
    case kBCB_SpindleCamera:
      mSplineState = kBSS_Invalid;
      return;
    default:
      break;
    }
  }

  float distance = mCurMinDistance;
  float elevation = mElevation;
  ConstrainUpOffsetAndDistance(elevation, distance, 0.f, mgr);
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  CVector3f toBall = ballPos - mSpline.GetKnotPosition(2);
  toBall.SetY(0.f);
  if (toBall.IsNormalizable()) {
    toBall.Normalize();
  } else {
    toBall = logic.GetPlayer()->GetMovementDirection();
  }
  const CVector3f end = mSpline.GetKnotPosition(3);
  CVector3f pos = FindDesiredPosition(distance, elevation, toBall, mgr, false);
  if (mReevalSplineEnd) {
    mSpline.SetKnotPosition(3, pos);
  }
  mSplineCtrl -= dt;
  float time = 1.f - CMath::Clamp(0.f, mSplineCtrl / mSplineCtrlRange, 1.f);

  if (mSplineState == kBSS_Nav) {
    CMaterialListMP1 material;
    if (!ValidateAvoidanceSpline(material, mgr)) {
      mSpline.SetKnotPosition(3, end);
      if (material.HasMaterial(kMT_Floor)) {
        mSplineState = kBSS_Invalid;
        return;
      }
    }
  }
  if (mSplineCtrl <= 0.f || (time > 0.75f && mClearLOS)) {
    if (mSplineState == kBSS_Arc && !mClearLOS) {
      CMaterialListMP1 material;
      if (!ValidateAvoidanceSpline(material, mgr)) {
        mSplineState = kBSS_Invalid;
      } else {
        const CVector3f knot2 = mSpline.GetKnotPosition(2);
        const CVector3f knot1 = mSpline.GetKnotPosition(1);
        SetupAvoidPillarsStuff(mgr);
        mSpline.SetKnotPosition(3, mSpline.GetKnotPosition(1));
        mSpline.SetKnotPosition(2, mSpline.GetKnotPosition(0));
        mSpline.SetKnotPosition(1, knot2);
        mSpline.SetKnotPosition(0, knot1);
        mSpline.UpdateLength();
        mSplineCtrl = mSplineCtrlRange - mSplineCtrlRange * (mSpline.GetKnotLength(2) / mSpline.GetLength());
        mSplineCtrl -= dt;
        time = 1.f - CMath::Clamp(0.f, mSplineCtrl / mSplineCtrlRange, 1.f);
      }
    } else {
      mSplineState = kBSS_Invalid;
    }
  }

  mSpline.UpdateLength();
  const CVector3f wanted = mSpline.GetInterpolatedSplinePointByLength(time * mSpline.GetLength()).GetTranslation();
  if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(mCollisionActorId))) {
    const CMaterialFilterMP1 filter = actor->GetMaterialFilter();
    CMaterialListMP1 include = filter.GetIncludeList();
    include.Add(kMT_Wall);
    CMaterialListMP1 exclude = filter.GetExcludeList();
    exclude.Add(mCollisionExcludeList);
    actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    pos = MoveCollisionActor(wanted, dt, mgr, kUU_Yes);
    actor->SetMaterialFilter(mgr, filter);
  }

  CVector3f lookDir = mLookPos - pos;
  if (mLookAtBall) {
    lookDir = ballPos - pos;
  }
  if (lookDir.IsNormalizable()) {
    lookDir.Normalize();
    UpdateTransform(lookDir, pos, dt, mgr);
  }
  ForceCollidersPosition(pos, mgr);
  if (mBehindFloorOrWall && mSplineCtrl / mSplineCtrlRange < 0.5f) {
    mSplineState = kBSS_Invalid;
  }
}

// Behind the ball, or as near to that as nothing is in the way.
CVector3f CBallCameraMP1::FindDesiredPosition(float distance, float elevation, CVector3f direction,
                                              CStateManager& mgr, bool full) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(GetWatchedObject()));
  if (player == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  CVector3f useDirection = direction;
  if (!direction.IsNormalizable()) {
    useDirection = CVector3f(-0.f, 0.f, 1.f);
  }
  const CTransform4f lookXf =
      CTransform4f::LookAt(CVector3f::skZeroVector, useDirection, CVector3f::skUpVector, 1.9073486e-06f);
  const CVector3f ballPos = player->GetBallPosition();
  float dist = distance;
  float elev = elevation;
  ConstrainUpOffsetAndDistance(elev, dist, 0.f, mgr);

  CVector3f eyePos = logic.GetPlayer()->GetEyePosition();
  if (!logic.LineOfSightTest(ballPos, eyePos, kLineOfSightFilter, nullptr)) {
    eyePos = ballPos;
  }
  CVector3f ideal(-0.f, elev, -dist);
  ideal.SetY(ideal.GetY() - (eyePos.GetY() - ballPos.GetY()));
  ideal = lookXf.GetRotation() * ideal;
  CVector3f look(-0.f, elev, distance);
  look.SetY(look.GetY() - (eyePos.GetY() - ballPos.GetY()));
  const float minDistance = dist;
  float lookDistance = ideal.Magnitude();
  const CRelAngle step = CRelAngle::FromRadians(0.5235988f);
  const bool clear = !SpecialProjectSphereBetweenPositions(eyePos, eyePos + ideal, 0.3f, lookDistance, mgr);
  bool found = false;

  if (!clear && lookDistance <= 0.f) {
    const CAABox bounds(
        CVector3f(ballPos.GetX() - distance, ballPos.GetY(), ballPos.GetZ() - distance),
        CVector3f(ballPos.GetX() + distance, elev + ballPos.GetY(), ballPos.GetZ() + distance));
    TEntityList nearList;
    logic.BuildNearList(nearList, bounds, kLineOfSightFilter,
                        TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mCollisionActorId)));
    const CTransform4f left =
        CQuaternion::YawRotation(CRelAngle::FromRadians(-step.AsRadians())).BuildTransform4f();
    const CTransform4f right = CQuaternion::YawRotation(step).BuildTransform4f();
    while (!found && lookDistance > minDistance) {
      ideal = ideal.AsNormalized() * lookDistance;
      CVector3f toLeft = left.Rotate(ideal);
      CVector3f toRight = right.Rotate(ideal);
      for (int i = 0; float(i) < 180.f / step.AsDegrees(); ++i) {
        if (logic.LineOfSightTest(eyePos, eyePos + toLeft, nearList, kLineOfSightCollisionFilter, nullptr)) {
          found = true;
          look = toLeft;
          break;
        }
        if (logic.LineOfSightTest(eyePos, eyePos + toRight, nearList, kLineOfSightCollisionFilter, nullptr)) {
          found = true;
          look = toRight;
          break;
        }
        toLeft = left * toLeft;
        toRight = right * toRight;
      }
      lookDistance -= 0.3f;
    }
  } else {
    if (lookDistance < 2.f) {
      ideal = ideal.AsNormalized() * 2.f;
      lookDistance = 2.f;
    }
    const CTransform4f left =
        CQuaternion::YawRotation(CRelAngle::FromRadians(-step.AsRadians())).BuildTransform4f();
    CVector3f toLeft = left.Rotate(ideal);
    const CTransform4f right = CQuaternion::YawRotation(step).BuildTransform4f();
    CVector3f toRight = right.Rotate(ideal);
    if (clear || (!full && (lookDistance > 2.f || mBallVelFlat > 1.25f))) {
      look = ideal.AsNormalized() * lookDistance;
      found = true;
    } else {
      for (int i = 0; float(i) < 180.f / step.AsDegrees(); ++i) {
        lookDistance = toLeft.Magnitude();
        const bool leftClear =
            !SpecialProjectSphereBetweenPositions(eyePos, eyePos + toLeft, 0.3f, lookDistance, mgr);
        if (leftClear || lookDistance > 2.f) {
          look = toLeft.AsNormalized() * lookDistance;
          found = true;
          break;
        }
        lookDistance = toRight.Magnitude();
        const bool rightClear =
            !SpecialProjectSphereBetweenPositions(eyePos, eyePos + toRight, 0.3f, lookDistance, mgr);
        if (rightClear || lookDistance > 2.f) {
          look = toRight.AsNormalized() * lookDistance;
          found = true;
          break;
        }
        toLeft = left * toLeft;
        toRight = right * toRight;
      }
      if (!found) {
        const CAABox bounds(
            CVector3f(ballPos.GetX() - distance, ballPos.GetY(), ballPos.GetZ() - distance),
            CVector3f(ballPos.GetX() + distance, elev + ballPos.GetY(), ballPos.GetZ() + distance));
        TEntityList nearList;
        logic.BuildNearList(nearList, bounds, kLineOfSightFilter,
                            TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mCollisionActorId)));
        const CTransform4f left2 =
            CQuaternion::YawRotation(CRelAngle::FromRadians(-step.AsRadians())).BuildTransform4f();
        const CTransform4f right2 = CQuaternion::YawRotation(step).BuildTransform4f();
        while (!found && lookDistance > minDistance) {
          ideal = ideal.AsNormalized() * lookDistance;
          CVector3f toLeft2 = left2.Rotate(ideal);
          CVector3f toRight2 = right2.Rotate(ideal);
          for (int i = 0; float(i) < 180.f / step.AsDegrees(); ++i) {
            if (logic.LineOfSightTest(eyePos, eyePos + toLeft2, nearList, kLineOfSightCollisionFilter, nullptr)) {
              found = true;
              look = toLeft2;
              break;
            }
            if (logic.LineOfSightTest(eyePos, eyePos + toRight2, nearList, kLineOfSightCollisionFilter, nullptr)) {
              found = true;
              look = toRight2;
              break;
            }
            toLeft2 = left2 * toLeft2;
            toRight2 = right2 * toRight2;
          }
          lookDistance -= 0.3f;
        }
      }
    }
  }
  if (!found) {
    return GetTranslation();
  }
  return eyePos + look;
}

void CBallCameraMP1::UpdateUsingTransitions(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1* player = logic.GetPlayer();
  if (mState == kBCS_FromBall) {
    if (UpdateBallToFirstTransition(dt, mgr)) {
      player->EarlyOutTransition();
    }
    return;
  }

  mLookAtBall = false;
  CVector3f ballPos = player->GetBallPosition();
  const CVector3f eyePos = player->GetEyePosition();
  ballPos.SetY(ballPos.GetY() + mLookAtOffset.GetY());
  const CVector3f oldLookDir = GetTransform().GetColumn(2);
  const CTransform4f oldXf = GetTransform();

  switch (mState) {
  case kBCS_ToBall: {
    float distance = mTargetMinDistance;
    float elevation = mElevation;
    ConstrainUpOffsetAndDistance(elevation, distance, dt, mgr);
    distance = mTargetMinDistance;
    bool full = false;
    if (CheckDoorProximity(GetTranslation(), mgr) || mShortMoveCount > 2) {
      full = true;
    }
    const CVector3f toDesired =
        FindDesiredPosition(distance, elevation, logic.GetPlayer()->GetMovementDirection(), mgr, full) - eyePos;
    CVector3f pos = eyePos + toDesired * player->GetMorphFactor();
    if (CPhysicsActorMP1* actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(mCollisionActorId))) {
      actor->SetTranslation(GetTranslation());
      pos = CheckAgainstWaterPlane(pos, mgr);
      pos = MoveCollisionActor(pos, dt, mgr, kUU_No);
      CVector3f lookDir = player->GetTransform().GetColumn(2);
      lookDir = mLookPos - pos;
      if (lookDir.IsNormalizable()) {
        lookDir.Normalize();
        const float cosine = __builtin_fabsf(Limit(CVector3f::Dot(oldLookDir, lookDir), 1.f));
        const float part = Limit(player->GetMorphFactor() * 0.5f, 1.f);
        const CRelAngle angle = CRelAngle::FromRadians(acosf(cosine) * part);
        if (cosine < 0.99999f) {
          const CQuaternion turn =
              CQuaternion::LookAt(CUnitVector3f(oldXf.GetColumn(2)), CUnitVector3f(lookDir), angle);
          SetTransform(turn.BuildTransform4f() * oldXf.GetRotation());
        } else {
          SetTransform(
              CTransform4f::LookAt(CVector3f::skZeroVector, lookDir, CVector3f::skUpVector, 1.9073486e-06f));
        }
      }
    }
    SetTransform(ValidateCameraTransform(GetTransform(), oldXf));
    SetTranslation(pos);
    ForceCollidersPosition(pos, mgr);
    break;
  }
  case kBCS_FromBall: {
    if (close_enough(player->GetMorphFactor(), 1.f)) {
      SetTransform(player->GetTransform());
      SetTranslation(player->GetEyePosition());
      return;
    }
    const float part = Limit(player->GetMorphFactor() / 0.9f, 1.f);
    CVector3f pos = GetTranslation();
    CVector3f eyeToCam = GetTranslation() - eyePos;
    eyeToCam.SetY(0.f);
    if (eyeToCam.IsNormalizable()) {
      float distance = eyeToCam.Magnitude();
      const float maxDistance = (1.f - player->GetMorphFactor()) * mCurMinDistance;
      if (distance > maxDistance) {
        distance = maxDistance;
      }
      CVector3f playerToCam = GetTranslation() - player->GetTranslation();
      playerToCam.SetY(0.f);
      CVector3f moveDir = player->GetMovementDirection();
      if (playerToCam.IsNormalizable()) {
        playerToCam.Normalize();
      } else {
        playerToCam = -moveDir;
      }
      float yawSpeed = 3.1415927f;
      if (moveDir.IsNormalizable()) {
        moveDir.Normalize();
        const float angle = __builtin_fabsf(acosf(Limit(CVector3f::Dot(playerToCam, -moveDir), 1.f)));
        yawSpeed = angle * part / dt;
      }
      CVector3f lookDir = ConstrainYawAngle(*player, yawSpeed, 0.17453292f, dt, mgr);
      lookDir.SetY(0.f);
      lookDir.Normalize();
      const float height = GetTranslation().GetY() - eyePos.GetY();
      pos = eyePos + lookDir * distance;
      pos.SetY(eyePos.GetY() + height * part);
      pos = CheckAgainstWaterPlane(pos, mgr);
      pos = MoveCollisionActor(pos, dt, mgr, kUU_No);
      CVector3f lookPos = ballPos;
      lookPos.SetY(ballPos.GetY() + (eyePos.GetY() - ballPos.GetY()) * part);
      CVector3f toLook = lookPos - pos;
      toLook.SetY(0.f);
      if (toLook.IsNormalizable()) {
        SetTransform(CTransform4f::LookAt(pos, lookPos, CVector3f::skUpVector, 1.9073486e-06f));
      } else {
        SetTransform(logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform());
      }
    } else {
      SetTransform(logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform());
    }
    SetTranslation(pos);
    break;
  }
  default:
    break;
  }
  logic.GetCameraManager()->GetFirstPersonCamera()->Reset(GetTransform(), mgr);
}

bool CBallCameraMP1::ValidateBallToFirstTransition(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId id = kInvalidUniqueId;
  TEntityList nearList;
  rstl::reserved_vector< CRayCastResultMP1, 6 > there;
  rstl::reserved_vector< CRayCastResultMP1, 6 > back;
  for (float time = 0.f; time < 6.f;) {
    const CVector3f from = GetBSplinePoint(mBallToFirst->mSplinePoints, time / 6.f);
    time += 1.f;
    const CVector3f to = GetBSplinePoint(mBallToFirst->mSplinePoints, time / 6.f);
    const CVector3f delta = to - from;
    if (delta.Magnitude() > 0.1f) {
      there.push_back(logic.RayWorldIntersection(id, from, delta.AsNormalized(), delta.Magnitude(),
                                                 kLineOfSightCollisionFilter, nearList));
      back.push_back(logic.RayWorldIntersection(id, to, -delta.AsNormalized(), delta.Magnitude(),
                                                kLineOfSightCollisionFilter, nearList));
    } else {
      there.push_back(CRayCastResultMP1());
      back.push_back(CRayCastResultMP1());
    }
  }
  for (int i = 0; i < there.size(); ++i) {
    if (there[i].IsValid()) {
      CVector3f delta = there[i].GetPoint() - back[i].GetPoint();
      if (close_enough(delta.Magnitude(), 0.f)) {
        delta = GetBSplinePoint(mBallToFirst->mSplinePoints, (float(i) + 1.f) / 6.f) - there[i].GetPoint();
      }
      if (delta.Magnitude() > 0.3f) {
        return false;
      }
    }
  }
  return true;
}

bool CBallCameraMP1::PrecalculateBallToFirstTransition(CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  mBallToFirst->mPlayerXf = player->GetTransform();
  mBallToFirst->mCamXf = GetTransform();
  mBallToFirst->mLookPos = mLookPos;
  mBallToFirst->mPlayerPos = mBallToFirst->mPlayerXf.GetTranslation();
  const CVector3f camPos = mBallToFirst->mCamXf.GetTranslation();
  const CVector3f eyePos = player->GetEyePosition();
  const float distance = (mBallToFirst->mLookPos - camPos).Magnitude();
  const CVector3f behind = eyePos + mBallToFirst->mPlayerXf.GetColumn(2) * (distance * -0.6f);
  float met;
  if (ProjectSphereBetweenPositions(eyePos, behind, 0.6f, met, mgr)) {
    mBallToFirst->mBehindPos = eyePos - mBallToFirst->mPlayerXf.GetColumn(2) * met;
  } else {
    mBallToFirst->mBehindPos = behind;
    met = distance;
  }
  mBallToFirst->mSplinePoints.clear();
  mBallToFirst->mSplinePoints.reserve(4);
  mBallToFirst->mSplinePoints.push_back(camPos);
  mBallToFirst->mSplinePoints.push_back(mBallToFirst->mBehindPos);
  mBallToFirst->mSplinePoints.push_back(mBallToFirst->mBehindPos);
  mBallToFirst->mSplinePoints.push_back(eyePos);
  return ValidateBallToFirstTransition(mgr);
}

bool CBallCameraMP1::UpdateBallToFirstTransition(float dt, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = logic.GetPlayer();
  const CVector3f oldPos = GetTranslation();
  const float part = player->GetMorphFactor();
  const CVector3f eyePos = player->GetEyePosition();
  const CVector3f playerPos = player->GetTranslation();
  const CVector3f moved = playerPos - mBallToFirst->mPlayerPos;
  mBallToFirst->mSplinePoints[1] += moved;
  mBallToFirst->mSplinePoints[2] += moved;
  mBallToFirst->mSplinePoints[3] += moved;

  CVector3f pos = GetBSplinePoint(mBallToFirst->mSplinePoints, part);
  CVector3f toEye = eyePos - pos;
  toEye.SetY(0.f);
  pos.SetY(eyePos.GetY() + CMath::Clamp(0.f, 1.f - part * 1.5f, 1.f) * (pos.GetY() - eyePos.GetY()));
  if (toEye.Magnitude() > 0.0011920929f) {
    CTransform4f xf = CTransform4f::LookAt(pos, eyePos, CVector3f::skUpVector, 1.9073486e-06f);
    if (part < 0.5f) {
      const float angle =
          acos(Limit(CVector3f::Dot(mBallToFirst->mCamXf.GetColumn(2), xf.GetColumn(2)), 1.f));
      const CRelAngle turn =
          CRelAngle::FromRadians(NBlendUtils::FastStartSlowFinishFilter(0.f, part, 0.5f) * angle);
      const CVector3f direction =
          CVector3f::Slerp(mBallToFirst->mCamXf.GetColumn(2), xf.GetColumn(2), turn).AsNormalizedOrZero();
      const CVector3f right = CVector3f::Cross(xf.GetColumn(1), direction).AsNormalizedOrZero();
      const CVector3f up = CVector3f::Cross(direction, right).AsNormalizedOrZero();
      xf = CTransform4f::FromColumns(right, up, direction, xf.GetTranslation());
    }
    SetTransform(xf);
  } else {
    SetTransform(logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform());
    SetTranslation(pos);
  }
  logic.GetCameraManager()->GetFirstPersonCamera()->Reset(GetTransform(), mgr);
  mBallToFirst->mPlayerPos = playerPos;

  if ((eyePos - GetTranslation()).Magnitude() > 0.5f) {
    CVector3f delta = GetTranslation() - oldPos;
    float length = 0.5f;
    if (delta.IsNormalizable()) {
      length = delta.NormalizeWithMagnitude() + 0.5f;
    } else {
      delta = GetTransform().GetColumn(2);
    }
    const CRayCastResultMP1 result = logic.RayStaticIntersection(
        oldPos, delta, length,
        static_cast< const CIncludeExcludeCollisionFilterMP1& >(NBallCameraMP1::GetLineOfSightCollisionFilter()));
    if (result.IsValid()) {
      return true;
    }
  }
  return false;
}

// Moves the sphere to the place: past what is in the way, along up to two walls.
void CBallCameraMP1::MovePhysicsObjectForCameraCollisionTest(CStateManager& mgr, CCollisionActorMP1& actor,
                                                             const CVector3f& wanted, float dt,
                                                             EUpdateUnableToMove update) {
  if (actor.GetCollisionPrimitveType() != CCollisionActorMP1::kPT_Sphere) {
    return;
  }
  CIncludeExcludeCollisionFilterMP1 filter(actor.GetMaterialFilter());
  filter.Include().Positive().Filters().Add(0x4000);
  const CVector3f start = actor.GetTranslation();
  if (close_enough(start, wanted, 0.0001f)) {
    if (update == kUU_Yes) {
      x5bc_ = 0.f;
    }
    return;
  }

  float distance = (wanted - start).Magnitude();
  CVector3f pos = start;
  CVector3f target = wanted;
  CVector3f motion = target - start;
  const float towardBall = CVector3f::Dot(GameLogicMP1(mgr).GetPlayer()->GetBallPosition() - start, motion);
  const float minMotion = CMath::NeonMax(distance / 5.f, 0.0005f);
  float left = dt;
  float time = dt;
  float nextTime = dt;
  bool blocked = false;
  int insideCount = 0;
  bool again;
  uint tries = 0;
  do {
    const CSphere sphere(pos, actor.GetSphereRadius());
    CVector3f direction = target - pos;
    if (!direction.IsNormalizable()) {
      break;
    }
    distance = direction.NormalizeWithMagnitude();
    CCollisionInfoList list;
    const NCollisionRayCast::ERayResult result = NPhysicsCollision::GetSweptCollision(
        *mgr.PhysicsWorld(), sphere, filter, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
        distance, list);
    if (result == NCollisionRayCast::kRR_Hit) {
      if (!(motion.Magnitude() < minMotion)) {
        while ((actor.GetVelocityWR(mgr) * time).Magnitude() >= minMotion) {
          nextTime *= 0.5f;
          time *= 0.5f;
        }
      } else {
        CVector3f touching = pos;
        if (distance > 0.05f) {
          touching = pos + direction * CMath::FastMax(distance - 0.05f, 0.f);
          pos = touching;
          actor.SetTranslation(pos);
        }
        int walls = 0;
        CVector3f first(0.f, 0.f, 0.f);
        CVector3f second(0.f, 0.f, 0.f);
        for (const CCollisionImpact& impact : list.GetImpacts()) {
          const CCollisionContact& contact = impact.GetOtherContact(kInvalidUniqueId);
          const CVector3f normal =
              contact.GetType() == CCollisionContact::kCT_Face
                  ? CVector3f(contact.GetNormal())
                  : (touching - GetContactPoint(list, contact, touching)).AsNormalizedOrZero();
          if (walls == 0) {
            first = normal;
            walls = 1;
          } else if (walls == 1) {
            const float dot = CVector3f::Dot(first, normal);
            if (close_enough(-1.f, dot)) {
              break;
            }
            if (!close_enough(1.f, dot)) {
              second = normal;
              walls = 2;
            }
          } else {
            break;
          }
        }
        if (walls == 2) {
          if (!(CVector3f::Dot(second, first) <= 0.f)) {
            const CVector3f& velocity = actor.GetVelocityWR(mgr);
            if (!close_enough(dt, 0.f)) {
              const float into = CVector3f::Dot(first, velocity);
              if (into < 0.f) {
                actor.SetVelocityWR(mgr, actor.GetVelocityWR(mgr) - first * into);
              }
            }
            const CVector3f& velocity2 = actor.GetVelocityWR(mgr);
            if (!close_enough(dt, 0.f)) {
              const float into = CVector3f::Dot(second, velocity2);
              if (into < 0.f) {
                actor.SetVelocityWR(mgr, actor.GetVelocityWR(mgr) - second * into);
              }
            }
          } else {
            const CVector3f edge = CVector3f::Cross(first, second).AsNormalizedOrZero();
            if (!close_enough(dt, 0.f)) {
              const CVector3f& velocity = actor.GetVelocityWR(mgr);
              const float lengthSquared = edge.MagSquared();
              actor.SetVelocityWR(mgr, __builtin_fabsf(lengthSquared) == 0.f
                                           ? CVector3f(0.f, 0.f, 0.f)
                                           : edge * (CVector3f::Dot(edge, velocity) / lengthSquared));
            }
          }
        } else if (walls == 1) {
          const CVector3f& velocity = actor.GetVelocityWR(mgr);
          if (!close_enough(dt, 0.f)) {
            const float into = CVector3f::Dot(first, velocity);
            actor.SetVelocityWR(mgr, actor.GetVelocityWR(mgr) - first * into);
          }
        }
        left -= time;
        time = left < dt ? left : dt;
        nextTime = time;
        blocked = true;
      }
      insideCount = 0;
    } else if (result == NCollisionRayCast::kRR_Inside) {
      CVector3f out(0.f, 0.f, 0.f);
      int count = 0;
      for (const CCollisionImpact& impact : list.GetImpacts()) {
        const CCollisionContact& contact = impact.GetOtherContact(kInvalidUniqueId);
        out += contact.GetType() == CCollisionContact::kCT_Face
                   ? CVector3f(contact.GetNormal())
                   : (pos - GetContactPoint(list, contact, pos)).AsNormalizedOrZero();
        ++count;
      }
      if (count != 0 && out.IsNormalizable()) {
        const CVector3f outDirection = out.AsNormalized();
        const float scale = insideCount < 5 ? skPushOut[insideCount] : float(insideCount - 5) + 1.f;
        pos += outDirection * (scale * 2.f * actor.GetSphereRadius());
      }
      ++insideCount;
    } else {
      pos += direction * CMath::FastMax(distance - 0.005f, 0.f);
      actor.SetTranslation(pos);
      left -= time;
      time = nextTime;
      insideCount = 0;
    }

    again = false;
    if (left > 0.f) {
      const float length = motion.Magnitude();
      if (tries < 19 && (length > 0.001f || !blocked)) {
        motion = actor.GetVelocityWR(mgr) * time;
        target = pos + motion;
        again = true;
      }
    }
    ++tries;
  } while (again);

  if (update == kUU_Yes) {
    if (towardBall > 0.f && (target - wanted).Magnitude() > 0.05f) {
      x5bc_ += dt;
    } else {
      x5bc_ = 0.f;
    }
  }
}

// The usual way: behind the ball, kept off the walls by the colliders, and slowly after both.
void CBallCameraMP1::UpdateUsingColliders(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayer()->GetBombJumpCount() == 1) {
    return;
  }
  const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
  const CPlayerMP1* player = logic.GetPlayer();
  if (player->GetBombJumpCount() == 2) {
    CVector3f lookDir = mLookPos - GetTranslation();
    if (mLookAtBall) {
      lookDir = ballPos - GetTranslation();
    }
    if (lookDir.IsNormalizable()) {
      lookDir.Normalize();
      UpdateTransform(lookDir, GetTranslation(), dt, mgr);
    }
    return;
  }
  if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed && !mAvoidGeometryFull) {
    return;
  }

  const CVector3f oldPos = GetTranslation();
  mSmallObscuredCount = CountObscuredColliders(mSmallColliders);
  mMediumObscuredCount = CountObscuredColliders(mMediumColliders);
  mLargeObscuredCount = CountObscuredColliders(mLargeColliders);

  CVector3f ballToCamFlat = GetTranslation() - ballPos;
  const CVector3f height(-0.f, ballToCamFlat.GetY(), 0.f);
  ballToCamFlat.SetY(0.f);
  float ballToCamLength = 0.f;
  if (ballToCamFlat.IsNormalizable()) {
    ballToCamLength = ballToCamFlat.Magnitude();
  } else {
    ballToCamFlat = -player->GetMovementDirection();
  }
  const CVector3f posAtBallLevel = GetTranslation() - height;
  CTransform4f ballToCamXf = CTransform4f::skIdentity;
  if ((posAtBallLevel - ballPos).IsNormalizable()) {
    ballToCamXf = CTransform4f::LookAt(ballPos, posAtBallLevel, CVector3f::skUpVector, 1.9073486e-06f);
  }

  float distance = mSpring.ApplyDistanceSpring(mCurMinDistance, ballToCamLength, (mSpeedFactor + 3.f) * dt);
  CVector3f camToBall = ballPos - GetTranslation();
  camToBall.SetY(0.f);
  if (camToBall.IsNormalizable()) {
    camToBall.Normalize();
    const float angle = acosf(Limit(CVector3f::Dot(camToBall, player->GetMovementDirection()), 1.f));
    if (__builtin_fabsf(angle) > 2.6179938f) {
      const CVector3f velocity = player->GetVelocityWR(mgr);
      if (velocity.IsNormalizable()) {
        distance = mSpring.ApplyDistanceSpring(
            mCurMinDistance + (mBackwardsDistance - mCurMinDistance) * mSpeedFactor, ballToCamLength, dt * 3.f);
      }
    }
  }

  mCollidersBox = CalculateCollidersBoundingBox(mLargeColliders, mgr);
  TEntityList nearList;
  logic.BuildNearList(nearList, mCollidersBox, kLineOfSightFilter,
                      TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mCollisionActorId)));
  if (!mClearLOS && mObscuringObjectId == kInvalidUniqueId) {
    if (mObscuredTime > 0.f || mObscuringMaterial.HasMaterial(kMT_Floor) ||
        mObscuringMaterial.HasMaterial(kMT_Wall)) {
      mColliderMag = CMath::NeonMin(CMath::NeonMax(dt * 2.f + mColliderMag, 2.f), 2.f);
      UpdateCollidersDistances(mSmallColliders, mColliderMag * (7.f * 0.33f), mColliderMag * (7.f * 0.33f) * 0.5f,
                               -1.5707964f);
      UpdateCollidersDistances(mMediumColliders, mColliderMag * (7.f * 0.66f), mColliderMag * (7.f * 0.66f) * 0.5f,
                               -1.5707964f);
      UpdateCollidersDistances(mLargeColliders, mColliderMag * 7.f, mColliderMag * 7.f * 0.5f, -1.5707964f);
    }
  } else {
    float wanted = 1.f;
    if (mPrevClearLOS && player->GetMoveSpeed() < 1.f) {
      wanted = 0.25f;
    }
    mColliderMag += (wanted - mColliderMag) * dt * 2.f;
    UpdateCollidersDistances(mSmallColliders, mColliderMag * (7.f * 0.33f), mColliderMag * (7.f * 0.33f),
                             -1.5707964f);
    UpdateCollidersDistances(mMediumColliders, mColliderMag * (7.f * 0.66f), mColliderMag * (7.f * 0.66f),
                             -1.5707964f);
    UpdateCollidersDistances(mLargeColliders, mColliderMag * 7.f, mColliderMag * 7.f, -1.5707964f);
  }

  float elevation = mElevation;
  bool avoidGround = !ConstrainUpOffsetAndDistance(elevation, distance, dt, mgr);
  CVector3f ballToWanted = ballToCamXf.Rotate(CVector3f(-0.f, elevation, distance));
  const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(mTooCloseActorId));
  if (door == nullptr || !door->IsOpen()) {
    if (mState == kBCS_Boost) {
      CVector3f ballToCam = GetTranslation() - ballPos;
      if (ballToCam.IsNormalizable()) {
        ballToCam.Normalize();
      } else {
        ballToCam = GetTransform().GetColumn(2);
      }
      if (__builtin_fabsf(ballToCamLength - mBoostElevation) < 1.f) {
        ballToCam = ConstrainYawAngle(*player, gpTweakBall->GetBallCameraBoostDistance(),
                                      gpTweakBall->GetBallCameraBoostYawSpeed(), dt, mgr);
      }
      ballToCam.SetY(0.f);
      ballToCam.Normalize();
      ballToCam *= distance;
      ballToCam.SetY(1.f);
      ballToWanted = ballToCam;
      avoidGround = false;
    }
    if (mChaseAllowed && (mState == kBCS_Chase || mBehavior == kBCB_FreezeLookPosition)) {
      CVector3f ballToCam = GetTranslation() - ballPos;
      if (ballToCam.IsNormalizable()) {
        ballToCam.Normalize();
      } else {
        ballToCam = GetTransform().GetColumn(2);
      }
      if (__builtin_fabsf(ballToCamLength - mChaseElevation) < 3.f) {
        ballToCam = ConstrainYawAngle(*player, gpTweakBall->GetBallCameraChaseDistance(),
                                      gpTweakBall->GetBallCameraChaseYawSpeed(), dt, mgr);
      }
      ballToCam.SetY(0.f);
      ballToCam.Normalize();
      ballToCam *= distance;
      ballToCam.SetY(skElevation);
      ballToWanted = ballToCam;
      avoidGround = false;
    }
  }
  if (mBehavior == kBCB_HintBallToCam) {
    ballToWanted = mOverrideBallToCam;
    if (mObscureAvoidance) {
      CVector3f direction = ballToWanted;
      if (direction.IsNormalizable()) {
        direction.Normalize();
      } else {
        direction = -player->GetMovementDirection();
      }
      TUniqueId id = kInvalidUniqueId;
      const CRayCastResultMP1 result =
          logic.RayWorldIntersection(id, ballPos, direction, distance, kLineOfSightCollisionFilter, nearList);
      if (result.IsValid()) {
        ballToWanted = direction * result.GetTime() * 0.9f;
      }
    }
    avoidGround = false;
  }

  distance = ballToWanted.Magnitude();
  CVector3f wantedPos = ballPos + ballToWanted;
  float met = 0.f;
  if (SpecialProjectSphereBetweenPositions(ballPos, wantedPos, 0.3f, met, mgr)) {
    if (met >= 1.f) {
      ballToWanted = ballToWanted.AsNormalized() * met;
      wantedPos = ballToWanted + ballPos;
    } else {
      ballToWanted = GetTranslation() - ballPos;
      wantedPos = GetTranslation();
    }
  }

  const CTransform4f nextXf =
      CTransform4f::LookAt(wantedPos, mLookPos, CVector3f::skUpVector, 1.9073486e-06f);
  const CTransform4f lookXf =
      CTransform4f::LookAt(GetTranslation(), mLookPos, CVector3f::skUpVector, 1.9073486e-06f);
  mNextLookXf = nextXf;
  CVector3f offset(0.f, 0.f, 0.f);
  if (mAvoidGeometryFull || !mClearLOS) {
    offset = AvoidGeometryFull(lookXf, nearList, dt, mgr);
  } else {
    offset = AvoidGeometry(lookXf, nearList, dt, mgr);
  }
  CVector3f oldBallToCamFlat = GetTranslation() - ballPos;
  oldBallToCamFlat.SetY(0.f);
  if (oldBallToCamFlat.Magnitude() < 2.f) {
    if (mClearLOS && mShortMoveCount > 2) {
      offset *= 1.f / float(mShortMoveCount);
    }
    if (met < 3.f) {
      offset *= 0.25f;
      if (mClearLOS && mShortMoveCount > 0) {
        offset *= mSpeedFactor;
      }
    }
    if (met < 1.f) {
      offset = CVector3f(0.f, 0.f, 0.f);
    }
  }

  CVector3f direction = lookXf.Rotate(offset) + wantedPos - ballPos;
  if (direction.IsNormalizable()) {
    direction.Normalize();
  }
  CVector3f desiredPos = direction * distance + ballPos;
  if (mBehavior == kBCB_PathCameraDesiredPos) {
    if (const CPathCameraMP1* path = TCastToConstPtr< CPathCameraMP1 >(
            logic.GetObjectById(logic.GetCameraManager()->GetPathCameraId()))) {
      desiredPos = path->GetTranslation();
    }
  }

  direction = mDampedPos - desiredPos;
  const float dampLength = direction.Magnitude();
  if (direction.IsNormalizable()) {
    direction.Normalize();
  }
  mDampedPos = desiredPos + direction * mCentroidSpring.ApplyDistanceSpring(0.f, dampLength, dt);
  CVector3f toOld = oldPos - mDampedPos;
  const float toOldLength = toOld.Magnitude();
  if (toOld.IsNormalizable()) {
    toOld.Normalize();
  }
  float springSpeed = 1.f;
  if (mObtuseDirection) {
    springSpeed = 3.f;
  }
  float spring = mCentroidDistanceSpring.ApplyDistanceSpring(0.f, toOldLength, springSpeed * dt);
  if (mState == kBCS_Boost) {
    spring = mBoostSpring.ApplyDistanceSpring(0.f, toOldLength, dt);
  } else if (mChaseAllowed && (mState == kBCS_Chase || mBehavior == kBCB_FreezeLookPosition)) {
    spring = mChaseSpring.ApplyDistanceSpring(0.f, toOldLength, dt);
  }
  CVector3f pos = toOld * spring + mDampedPos;
  if (player->GetMorphBall()->GetSpiderBallState() != CMorphBallMP1::kSBS_Active && !mNoElevationVelClamp &&
      player->GetVelocityWR(mgr).GetY() > 8.f) {
    CVector3f delta = pos - oldPos;
    delta.SetY(Limit(delta.GetY(), dt * 0.1f));
    pos = oldPos + delta;
  }
  if (avoidGround && mState != kBCS_ToBall) {
    pos = AvoidGround(pos, dt);
  }
  if (mNoElevationInterp) {
    pos.SetY(ballPos.GetY() + elevation);
  }
  if (oldBallToCamFlat.Magnitude() < 2.f) {
    if (pos.GetY() < ballPos.GetY() + 2.f) {
      pos.SetY(ballPos.GetY() + 2.f);
    }
    mSpring.Reset();
  }
  pos = CheckAgainstWaterPlane(pos, mgr);
  if (oldBallToCamFlat.Magnitude() < 2.f && mTooCloseActorId != kInvalidUniqueId && mTooCloseActorDistance < 5.f) {
    door = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(mTooCloseActorId));
    if (door != nullptr && !door->IsOpen()) {
      pos.SetX(GetTranslation().GetX());
      pos.SetY(GetTranslation().GetY());
      pos.SetZ(GetTranslation().GetZ());
    }
  }

  const float wantedY = pos.GetY();
  pos = MoveCollisionActor(pos, dt, mgr, kUU_Yes);
  if (mClearLOS && mShortMoveCount > 0) {
    pos.SetY(wantedY);
    pos = MoveCollisionActor(pos, dt, mgr, kUU_No);
  }
  CVector3f lookDir = mLookPos - pos;
  if (mLookAtBall) {
    lookDir = ballPos - pos;
  }
  if (lookDir.IsNormalizable()) {
    lookDir.Normalize();
    UpdateTransform(lookDir, pos, dt, mgr);
  }
  if (mClampVelTimer > 0.f) {
    mClampVelTimer -= dt;
  }
}

void CBallCameraMP1::UpdateFirstToBallTransition(float dt, CStateManager& mgr) {}
