#include "MetroidPrime/Player/CAimingCursorMP1.hpp"

#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"
#include "Reprimed.hpp"


static const float kPlaneDistance = 1.25f;
static const float kMaxDistance = 100.f;
static const float kEpsilon = 1.1920929e-7f;

static const CMaterialFilterMP1 skNearFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Character, kMT_NonSolidDamageable), CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player));
static const CIncludeExcludeCollisionFilterMP1 skRayFilter(skNearFilter);

static inline bool GetHeld(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                   CCommandFrame::kFM_Unfiltered);
}

// How much of the way to go in this step, if `keep` stays after a sixtieth of a second.
static inline float GetStep(float keep, float dt) { return dt > kEpsilon ? 1.f - powf(keep, PORT_TIME_STEP / dt) : 1.f; }

CAimingCursorMP1::CAimingCursorMP1(bool b, uint controller)
: mCursor2D(0.f, 0.f)
, mInternalPosNormalizedOffset(0.f, 0.f)
, mCursorOnPlane(CVector3f::skZeroVector)
, mCursorOnPlaneScreenBounded(CVector3f::skZeroVector)
, mDistance(kMaxDistance)
, mGunDistance(kMaxDistance)
, mPlanePoint(CVector3f::skZeroVector)
, mOrbitPosition(CVector3f::skZeroVector)
, mVelocity(0.f, 0.f, 0.f)
, mVelocityMagnitude(0.f)
, mVelocity2D(0.f, 0.f)
, mVelocity2DMagnitude(0.f)
, mCursorInWorld(CVector3f::skZeroVector)
, mCursorInWorldForGun(CVector3f::skZeroVector)
, mGunAngle(1.5707964f)
, mObjectId(kInvalidUniqueId)
, mObjectCount(0)
, mLockTimer(0.f)
, mAlpha(1.f)
, mValid(false)
, xc0_1_(b)
, xc4_(0.f)
, mHiddenFraction(0.f)
, mHideCount(0)
, mController(controller) {}

CVector3f CAimingCursorMP1::GetCursorOrbitPosition(const CStateManager& mgr) const {
  if (const CEntityMP1* const entity = GameLogicMP1(mgr).GetObjectById(mObjectId)) {
    if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(entity)) {
      return actor->GetAimPosition(mgr, 0.f);
    }
  }
  return mOrbitPosition;
}

float CAimingCursorMP1::GetCursorLockTimer() const { return mLockTimer; }

void CAimingCursorMP1::SetCursorLockTimer(float time) { mLockTimer = time; }

void CAimingCursorMP1::UpdateAlpha(const CFinalInput& input, float dt, const CStateManager& mgr) {
  float alpha = 1.f;
  if (GameLogicMP1(mgr).GetDesiredPauseScreen() != CStateManagerGameLogicMP1::kPS_InGame) {
    mHiddenFraction = 1.f;
    alpha = 0.f;
  }
  mAlpha = alpha * (1.f - CMath::Clamp(0.f, mHiddenFraction, 1.f));
}

void CAimingCursorMP1::UpdateValidity(const CFinalInput& input, float dt, const CStateManager& mgr) { mValid = true; }

bool CAimingCursorMP1::CheckZeroCursorPosition(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  return player.GetOrbitState() == CPlayerMP1::kOS_OrbitObject &&
         (player.GetOrbitLockGun(mgr) || logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan);
}

void CAimingCursorMP1::Update(const CFinalInput& input, float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  const bool orbiting = player.GetOrbitState() != CPlayerMP1::kOS_NoOrbit;
  CSharedAimingCursor::ECursorState state = CSharedAimingCursor::kCS_Free;
  if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed || logic.GetPlayerState()->IsFusionEnabled() ||
      !logic.GetCameraManager()->IsInFPCamera() || logic.GetCameraManager()->IsInCinematicCamera()) {
    state = CSharedAimingCursor::kCS_Disabled;
  } else if (player.GetOrbitState() == CPlayerMP1::kOS_OrbitObject &&
             logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    state = CSharedAimingCursor::kCS_OrbitScan;
  }
  const bool aimInOrbit = GetHeld(mgr, input, NControlCommands::kC_AimWithStick);
  const bool aimFree = GetHeld(mgr, input, NControlCommands::kC_AimWithStick2);
  const bool followsTarget = orbiting && aimFree && player.GetAimTarget() != kInvalidUniqueId && !aimInOrbit;

  bool showMessage = false;
  mShared.Update(mgr, input, orbiting ? CSharedAimingCursor::kPO_Orbiting : CSharedAimingCursor::kPO_NotOrbiting, state,
                 showMessage);
  if (showMessage) {
    logic.EnterMessageScreen(0x5a9d0217, 1.f, false, CObjectId::Invalid());
  }

  const CVector3f oldPosition = mOrbitPosition;
  const CVector2f oldCursor = mCursor2D;
  CVector3f planePoint(-mShared.GetCursor().GetX(), -mShared.GetCursor().GetY(), kPlaneDistance);
  CVector3f boundedPoint(-mShared.GetBounded().GetX(), -mShared.GetBounded().GetY(), kPlaneDistance);
  mPlanePoint = planePoint;
  const CTransform4f cameraXf = logic.GetCameraManager()->GetCurrentCameraTransform(mgr);
  boundedPoint.SetY(CTweakPlayerMP1::GetAspectRatioScalarForAimAndOrbit(mgr) * boundedPoint.GetY());
  mCursorOnPlaneScreenBounded = cameraXf * boundedPoint;
  mInternalPosNormalizedOffset =
      CVector2f(-mShared.GetNormalizedOffset().GetX(), -mShared.GetNormalizedOffset().GetY());

  if (player.GetFrozenState()) {
    planePoint.SetX(-oldCursor.GetX());
    planePoint.SetY(oldCursor.GetY());
    mCursorOnPlane = cameraXf * planePoint;
    CVector3f dir = mCursorOnPlane - cameraXf.GetTranslation();
    dir.Normalize();
    mCursorInWorld = cameraXf.GetTranslation() + dir * mDistance;
    mOrbitPosition = mCursorInWorld;
    mCursorInWorldForGun = cameraXf.GetTranslation() + dir * mGunDistance;
    return;
  }

  planePoint.SetY(CTweakPlayerMP1::GetAspectRatioScalarForAimAndOrbit(mgr) * planePoint.GetY());
  if (followsTarget && (player.GetOrbitState() == CPlayerMP1::kOS_NoOrbit ||
                        (player.IsOrbitLockEstablished() && player.GetX1638() >= 1.f))) {
    CTransform4f xf;
    const CVector3f target = player.GetTargetAimPosition();
    const rstl::optional_object< CVector3f > point = CGameCamera::ClipWorldSpacePointToHUDSpacePlane(mgr, target, xf);
    if (point.valid()) {
      const float x = CMath::Clamp(-1.f, point->GetX() * 0.15f, 1.f);
      const float y = CMath::Clamp(-0.5625f, point->GetY() * 0.15f, 0.5625f);
      planePoint.SetX(-(mCursor2D.GetX() + (x - mCursor2D.GetX()) * 0.1f));
      planePoint.SetY(mCursor2D.GetY() + (y - mCursor2D.GetY()) * 0.1f);
    }
  }

  // Goes to the middle, waits and comes back.
  if (mLockTimer > 0.f) {
    mLockTimer += dt;
    if (mLockTimer < 0.5f) {
      const float scale = CMath::Clamp(0.f, (0.2f - mLockTimer) / 0.2f, 1.f);
      planePoint.SetX(scale * planePoint.GetX());
      planePoint.SetY(scale * planePoint.GetY());
    } else if (mLockTimer < 0.6f) {
      const float scale = CMath::Clamp(0.f, (mLockTimer - 0.5f) / (0.6f - 0.5f), 1.f);
      planePoint.SetX(scale * planePoint.GetX());
      planePoint.SetY(scale * planePoint.GetY());
    } else {
      mLockTimer = 0.f;
    }
  }
  if (mObjectCount > 0 && mObjectCount < 60) {
    planePoint = planePoint * (1.f - CMath::Clamp(0.f, float(mObjectCount) / 60.f, 1.f));
  }

  mCursor2D = CVector2f(-planePoint.GetX(), planePoint.GetY());
  mCursorOnPlane = cameraXf * planePoint;
  CVector3f dir = mCursorOnPlane - cameraXf.GetTranslation();
  dir.Normalize();
  TUniqueId id = kInvalidUniqueId;
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  logic.BuildNearList(nearList, cameraXf.GetTranslation(), dir, kMaxDistance, skNearFilter, nullptr);
  const CRayCastResultMP1 result = NCollisionMP1::RayWorldIntersectionFixed(
      mgr, id, cameraXf.GetTranslation(), dir, kMaxDistance, skRayFilter, nearList);
  float distance = kMaxDistance;
  if (result.IsValid()) {
    distance = CMath::Clamp(1.75f, result.GetTime(), kMaxDistance);
  }
  if (!(mDistance <= 3.f)) {
    distance = __builtin_fmaxf(distance, 3.f);
  } else if (mDistance < distance) {
    distance = CMath::FastMin(mDistance + dt * 25.f, distance);
  } else {
    distance = CMath::FastMax(distance, mDistance - dt * 25.f);
  }
  mDistance = distance;
  mRaycastResult = result;
  mObjectId = id;
  mCursorInWorld = followsTarget ? player.GetTargetAimPosition() : cameraXf.GetTranslation() + dir * mDistance;
  mOrbitPosition = mCursorInWorld;

  // The gun turns to the point more slowly.
  const CTransform4f& gunXf = player.GetPlayerGun()->GetTransform();
  const float toGun = CVector3f(cameraXf.GetTranslation().GetX() - gunXf.GetTranslation().GetX(), 0.f,
                                cameraXf.GetTranslation().GetZ() - gunXf.GetTranslation().GetZ())
                          .Magnitude();
  const float aimDistance = CMath::FastMax(2.5f, mDistance);
  float angle = 1.5707964f;
  if (!logic.GetCameraManager()->IsInCinematicCamera() && player.GetGunHolsterState() == CPlayerMP1::kGH_Drawn) {
    angle = float(atan2(double(aimDistance), double(toGun)));
  }
  const float oldAngle = float(atan2(double(mGunDistance), double(toGun)));
  mGunAngle = mGunAngle + GetStep(0.95f, dt) * (angle - mGunAngle);
  const float maxTurn = dt * 0.34906584f;
  const float turn = GetStep(0.9f, dt) * (mGunAngle - oldAngle) + oldAngle - oldAngle;
  mGunDistance = CMath::FastMax(2.5f, toGun * tanf(CMath::Clamp(-maxTurn, turn, maxTurn) + oldAngle));
  mCursorInWorldForGun = cameraXf.GetTranslation() + dir * mGunDistance;

  if (!(__builtin_fabsf(dt) < 0.00001f)) {
    const CVector3f moved = mCursorInWorld - oldPosition;
    if (moved.IsNormalizable()) {
      mVelocity = moved * (1.f / dt);
      mVelocityMagnitude = mVelocity.Magnitude();
    } else {
      mVelocity = CVector3f::skZeroVector;
      mVelocityMagnitude = 0.f;
    }
    const CVector2f moved2D(mCursor2D.GetX() - oldCursor.GetX(), mCursor2D.GetY() - oldCursor.GetY());
    if (moved2D.IsNormalizable()) {
      mVelocity2D = moved2D / dt;
      mVelocity2DMagnitude = mVelocity2D.Magnitude();
    } else {
      mVelocity2D = CVector2f(0.f, 0.f);
      mVelocity2DMagnitude = 0.f;
    }
  }

  if (mHideCount > 0) {
    mHiddenFraction += dt;
  } else if (logic.GetDesiredPauseScreen() == CStateManagerGameLogicMP1::kPS_InGame) {
    mHiddenFraction -= dt;
  }
  mHiddenFraction = CMath::Clamp(0.f, mHiddenFraction, 1.f);
  UpdateAlpha(input, dt, mgr);
  UpdateValidity(input, dt, mgr);
}

const CVector2f& CAimingCursorMP1::GetCursor2D() const { return mCursor2D; }

const CVector2f& CAimingCursorMP1::GetCursor2DInternalPosNormalizedOffset() const {
  return mInternalPosNormalizedOffset;
}

const CVector3f& CAimingCursorMP1::GetCursorOnPlane() const { return mCursorOnPlane; }

const CVector3f& CAimingCursorMP1::GetCursorOnPlaneScreenBounded() const { return mCursorOnPlaneScreenBounded; }

const CVector3f& CAimingCursorMP1::GetCursorInWorld() const { return mCursorInWorld; }

const CVector3f& CAimingCursorMP1::GetCursorInWorldForGun() const { return mCursorInWorldForGun; }

TUniqueId CAimingCursorMP1::GetCursorObjectId() const { return mObjectId; }

int CAimingCursorMP1::GetCursorObjectCount() const { return mObjectCount; }

bool CAimingCursorMP1::GetCursorValid() const { return mValid; }

float CAimingCursorMP1::GetCursorAlpha() const { return mAlpha; }

CVector3f CAimingCursorMP1::GetCursorVelocity() const { return mVelocity; }

float CAimingCursorMP1::GetCursorVelocityMagnitude() const { return mVelocityMagnitude; }

CVector2f CAimingCursorMP1::GetCursorVelocity2D() const { return mVelocity2D; }

float CAimingCursorMP1::GetCursorVelocity2DMagnitude() const { return mVelocity2DMagnitude; }

const CRayCastResultMP1& CAimingCursorMP1::GetRaycastResult() const { return mRaycastResult; }

void CAimingCursorMP1::ShowCursorAfterCSI() {
  if (mHideCount > 0) {
    --mHideCount;
  }
}

void CAimingCursorMP1::HideCursorForCSI() { ++mHideCount; }

bool CAimingCursorMP1::IsHiddenForCSI() const { return mHideCount > 0; }

float CAimingCursorMP1::GetCursorPlaneDistance() { return kPlaneDistance; }

bool CAimingCursorMP1::ShowOffScreen(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  return mShared.GetOffScreen() && !logic.GetCameraManager()->IsInCinematicCamera() &&
         !player.GetMorphBallTransitionState() && mHideCount < 1 &&
         (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed ||
          player.GetMorphBall()->GetBoostChargeTimer() > 0.f);
}
