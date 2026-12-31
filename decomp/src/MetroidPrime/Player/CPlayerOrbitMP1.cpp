#include "MetroidPrime/Player/CPlayerMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "GuiSys/CGuiOccludedSpriteSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGunTurretMP1.hpp"
#include "MetroidPrime/Enemies/CThardusRockProjectileMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CGrappleArmMP1.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

// Both off for good.
extern const bool gkAutoAim;
extern const bool gkAutoAimAtOrbitedObject;

static const CMaterialListMP1 kLineOfSightIncludeList(kMT_Solid);
static const CMaterialListMP1 kLineOfSightExcludeList(kMT_ProjectilePassthrough, kMT_ScanPassthrough, kMT_Player);
static const CMaterialListMP1 kOccluderIncludeList(kMT_Solid, kMT_Occluder);
static const CMaterialListMP1 kOccluderExcludeList(kMT_ProjectilePassthrough, kMT_ScanPassthrough, kMT_Player);
static const CMaterialListMP1 kGrappleExcludeList(kMT_ScanPassthrough, kMT_Player);
static const CMaterialFilterMP1 kLineOfSightFilter =
    CMaterialFilterMP1::MakeIncludeExclude(kLineOfSightIncludeList, kLineOfSightExcludeList);
static const CMaterialFilterMP1 kOccluderFilter =
    CMaterialFilterMP1::MakeIncludeExclude(kOccluderIncludeList, kOccluderExcludeList);
static const CMaterialFilterMP1 kGrappleOccluderFilter =
    CMaterialFilterMP1::MakeIncludeExclude(kOccluderIncludeList, kGrappleExcludeList);
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 kLineOfSightCollisionFilter(kLineOfSightFilter);
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 kGrappleCollisionFilter(kOccluderFilter);

static inline float GetAnalogInput(const CStateManager& mgr, const CFinalInput& input,
                                   NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command),
                                              input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalHeldInput(const CStateManager& mgr, const CFinalInput& input,
                                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalPressedInput(const CStateManager& mgr, const CFinalInput& input,
                                          NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

// Room for so many, as the containers' own insertions make it. The name is a guess.
static inline void ReserveByDoubling(rstl::vector< TUniqueId >& list, ulong needed) {
  if (ulong(list.capacity()) < needed) {
    ulong capacity = ulong(long(list.capacity() == 0 ? 1 : list.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    list.reserve(capacity);
  }
}

// The GameCube game has these lines wherever it builds a list. Here an entity without an area goes, too.
static void RemoveOccludedObjects(const CStateManagerGameLogicMP1& logic, TEntityList& list) {
  for (TEntityList::iterator it = list.begin(); it != list.end();) {
    if (const CEntityMP1* entity = logic.GetObjectById(*it)) {
      const TAreaId area = entity->GetAreaId();
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = logic.AreaGameLogic(area);
      if (area == kInvalidAreaUniqueId ||
          (area != logic.GetCurrentAreaId() && entity->GetArea()->GetRoomType() != NGameArea::kRT_Zone &&
           areaLogic->GetOcclusionState() == NGameAreaMP1::kOS_Occluded)) {
        it = list.erase(it, it + 1);
        continue;
      }
    }
    ++it;
  }
}

bool CPlayerMP1::ValidateOrbitTargetIdAndPointer(TUniqueId id, CStateManager& mgr) const {
  if (id == kInvalidUniqueId) {
    return false;
  }
  return TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(id)) != nullptr;
}

CPlayerMP1::EOrbitValidationResult CPlayerMP1::ValidateCurrentOrbitTargetId(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOrbitTargetId));
  if (!act || !act->GetTargetable() || !act->GetActive()) {
    return kOVR_InvalidTarget;
  }
  if (!act->GetMaterialList().HasMaterial(kMT_Orbit)) {
    if (!act->IsScannable()) {
      return kOVR_NonTargetableTarget;
    }
    if (logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
      return kOVR_NonTargetableTarget;
    }
  }
  const EOrbitValidationResult result = ValidateOrbitTargetId(mOrbitTargetId, mgr);
  if (result != kOVR_OK) {
    return result;
  }
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan && act->GetAreaId() != GetAreaId() &&
      act->GetArea()->GetRoomType() != NGameArea::kRT_Zone) {
    return kOVR_TargetingThroughDoor;
  }
  const CScriptGrapplePointMP1* const point =
      TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId));
  if ((logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan &&
       gpTweakPlayer->GetOrbitWhileScanning()) ||
      point || act->GetAreaId() != GetAreaId()) {
    const CVector3f eyePosition = GetEyePosition();
    TEntityList nearList;
    TUniqueId bestId = kInvalidUniqueId;
    const CVector3f eyeToOrbit = act->GetOrbitPosition(mgr) - eyePosition;
    if (eyeToOrbit.IsNormalizable()) {
      logic.BuildNearList(nearList, eyePosition, eyeToOrbit.AsNormalized(), eyeToOrbit.Magnitude(), kOccluderFilter,
                          act);
      RemoveOccludedObjects(logic, nearList);
      const CRayCastResultMP1 ray =
          logic.RayWorldIntersection(bestId, eyePosition, eyeToOrbit.AsNormalized(), eyeToOrbit.Magnitude(),
                                     kLineOfSightCollisionFilter, nearList);
      if (ray.IsValid()) {
        if (TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(bestId)) || point) {
          return kOVR_TargetingThroughDoor;
        }
      }
    }
  }
  const CVector3f orbitPosition = act->GetOrbitPosition(mgr);
  CVector3f eyeToOrbitFlat = orbitPosition - GetEyePosition();
  eyeToOrbitFlat.SetY(0.f);
  if (!eyeToOrbitFlat.IsNormalizable()) {
    return kOVR_BrokenLookAngle;
  }
  const float angle = acosf(
      CMath::Clamp(-1.f, CVector3f::Dot(eyeToOrbitFlat.AsNormalized(), GetTransform().GetColumn(2)), 1.f));
  if (mOrbitLockEstablished) {
    if (angle >= gpTweakPlayer->GetOrbitHorizAngle()) {
      return kOVR_BrokenLookAngle;
    }
  } else if (angle <= 0.017453292f) {
    mOrbitLockEstablished = true;
  }
  return kOVR_OK;
}

CPlayerMP1::EOrbitValidationResult CPlayerMP1::ValidateOrbitTargetId(TUniqueId id, CStateManager& mgr) const {
  if (id == kInvalidUniqueId) {
    return kOVR_InvalidTarget;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
  if (!act || !act->GetTargetable() || !act->GetActive()) {
    return kOVR_InvalidTarget;
  }
  if (mStaticTimer != 0.f) {
    return kOVR_PlayerNotReadyToTarget;
  }
  const CVector3f orbitPosition = act->GetOrbitPosition(mgr);
  const CVector3f eyeToOrbit = orbitPosition - GetEyePosition();
  CVector3f eyeToOrbitFlat = eyeToOrbit;
  eyeToOrbitFlat.SetY(0.f);
  if (!eyeToOrbitFlat.IsNormalizable() || !(eyeToOrbitFlat.Magnitude() > 1.f)) {
    return kOVR_ExtremeHorizonAngle;
  }
  const float angle = asinf(CMath::Clamp(-1.f, __builtin_fabsf(eyeToOrbit.GetY()) / eyeToOrbit.Magnitude(), 1.f));
  if ((eyeToOrbit.GetY() >= 0.f && angle >= gpTweakPlayer->GetOrbitUpperAngle()) ||
      (eyeToOrbit.GetY() < 0.f && angle >= gpTweakPlayer->GetOrbitLowerAngle())) {
    return kOVR_ExtremeHorizonAngle;
  }
  const uchar flags = act->GetTargetableVisorFlags();
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Combat && (flags & 1) == 0) {
    return kOVR_PlayerNotReadyToTarget;
  }
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan && (flags & 2) == 0) {
    return kOVR_PlayerNotReadyToTarget;
  }
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal && (flags & 4) == 0) {
    return kOVR_PlayerNotReadyToTarget;
  }
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay && (flags & 8) == 0) {
    return kOVR_PlayerNotReadyToTarget;
  }
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan && act->GetAreaId() != GetAreaId() &&
      act->GetArea()->GetRoomType() != NGameArea::kRT_Zone) {
    return kOVR_TargetingThroughDoor;
  }
  return kOVR_OK;
}

float CPlayerMP1::GetOrbitMaxTargetDistance(const CStateManager& mgr) const {
  float distance = gpTweakPlayer->GetOrbitMaxTargetDistance();
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    distance = gpTweakPlayer->GetScanMaxTargetDistance();
  }
  return distance;
}

float CPlayerMP1::GetOrbitMaxLockDistance(const CStateManager& mgr) const {
  float distance = gpTweakPlayer->GetOrbitMaxLockDistance();
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    distance = gpTweakPlayer->GetScanMaxLockDistance();
  }
  return distance;
}

void CPlayerMP1::UpdateOrbitTarget(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!ValidateOrbitTargetIdAndPointer(mOrbitTargetId, mgr)) {
    SetOrbitTargetId(kInvalidUniqueId, mgr);
  }
  if (!ValidateOrbitTargetIdAndPointer(mOrbitNextTargetId, mgr)) {
    mOrbitNextTargetId = kInvalidUniqueId;
  }
  CVector3f playerToPoint = mOrbitPoint - GetTranslation();
  playerToPoint.SetY(0.f);
  const float distance = playerToPoint.Magnitude();
  switch (mOrbitState) {
  case kOS_OrbitObject: {
    const CActorMP1* const act = static_cast< const CActorMP1* >(logic.GetObjectById(mOrbitTargetId));
    if (act && act->GetDoTargetDistanceTest() && (distance >= GetOrbitMaxLockDistance(mgr) || distance < 0.5f)) {
      if (distance < 0.5f) {
        BreakOrbit(kOB_BadVerticalAngle, mgr);
      } else {
        ChooseCarcassOption(mgr);
      }
    } else {
      UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
    }
    break;
  }
  case kOS_OrbitPoint: {
    if (distance < GetOrbitMinDistance(mOrbitType)) {
      UpdateOrbitPosition(GetOrbitMinDistance(mOrbitType), mgr);
    }
    const float maxDistance = gpTweakPlayer->GetOrbitMaxDistance(mOrbitType);
    if (distance > maxDistance) {
      UpdateOrbitPosition(maxDistance, mgr);
    }
    const CVector3f eyeToPoint = mOrbitPoint - GetEyePosition();
    const float angle = asinf(CMath::Clamp(-1.f, __builtin_fabsf(eyeToPoint.GetY()) / eyeToPoint.Magnitude(), 1.f));
    if ((eyeToPoint.GetY() >= 0.f && angle >= gpTweakPlayer->GetOrbitUpperAngle()) ||
        (eyeToPoint.GetY() < 0.f && angle >= gpTweakPlayer->GetOrbitLowerAngle())) {
      BreakOrbit(kOB_BadVerticalAngle, mgr);
    }
    break;
  }
  case kOS_OrbitCarcass: {
    if (distance < GetOrbitMinDistance(mOrbitType)) {
      UpdateOrbitPosition(GetOrbitMinDistance(mOrbitType), mgr);
      x51c_ = GetOrbitMinDistance(mOrbitType);
    }
    const float maxDistance = gpTweakPlayer->GetOrbitMaxDistance(mOrbitType);
    if (distance > maxDistance) {
      UpdateOrbitPosition(maxDistance, mgr);
      x51c_ = gpTweakPlayer->GetOrbitMaxDistance(mOrbitType);
    }
    break;
  }
  case kOS_NoOrbit:
    SetOrbitTargetId(kInvalidUniqueId, mgr);
    break;
  default:
    break;
  }
  UpdateOrbitZPosition();
}

void CPlayerMP1::SetOrbitTargetId(TUniqueId id, CStateManager& mgr) {
  if (id != kInvalidUniqueId) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const CPatternedMP1* const patterned = TCastToConstPtr< CPatternedMP1 >(logic.GetObjectById(id));
    const CWallCrawlerSwarmMP1* const swarm = TCastToConstPtr< CWallCrawlerSwarmMP1 >(logic.GetObjectById(id));
    const CThardusRockProjectileMP1* const rock =
        TCastToConstPtr< CThardusRockProjectileMP1 >(logic.GetObjectById(id));
    const CScriptGunTurretMP1* const turret = TCastToConstPtr< CScriptGunTurretMP1 >(logic.GetObjectById(id));
    mOrbitingEnemy = patterned || swarm || rock || turret;
  }
  mOrbitTargetId = id;
  if (mOrbitTargetId == kInvalidUniqueId) {
    mOrbitLockEstablished = false;
  }
  SetAimTargetId(kInvalidUniqueId);
}

void CPlayerMP1::BreakOrbit(EOrbitBrokenType type, CStateManager& mgr) {
  mOrbitBrokenType = type;
  SetOrbitState(kOS_NoOrbit, mgr);
}

void CPlayerMP1::ChooseCarcassOption(CStateManager& mgr) { BreakOrbit(kOB_InvalidateTarget, mgr); }

void CPlayerMP1::UpdateOrbitPosition(float distance, CStateManager& mgr) {
  switch (mOrbitState) {
  case kOS_NoOrbit:
    break;
  case kOS_OrbitPoint:
  case kOS_OrbitCarcass:
    SetOrbitPosition(distance, mgr);
    break;
  case kOS_OrbitObject:
  case kOS_ForcedOrbitObject:
  case kOS_Grapple:
    if (const CActorMP1* act = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mOrbitTargetId))) {
      if (mOrbitTargetId != kInvalidUniqueId) {
        mOrbitPoint = act->GetOrbitPosition(mgr);
      }
    }
    break;
  }
}

void CPlayerMP1::UpdateOrbitFixedPosition() {
  const CVector3f eyePosition = GetEyePosition();
  mOrbitPoint = eyePosition + GetTransform().Rotate(mOrbitVector);
}

// Farther when the point is far above or below. The GameCube game's CalculateOrbitZBasedDistance.
float CPlayerMP1::GetOrbitMinDistance(int type) const {
  return gpTweakPlayer->GetOrbitMinDistance(type) *
         CMath::Clamp(1.f, __builtin_fabsf(mOrbitPoint.GetY() - GetTranslation().GetY()) / 20.f, 4.f);
}

void CPlayerMP1::UpdateOrbitZPosition() {
  if (mOrbitState == kOS_OrbitPoint && __builtin_fabsf(mOrbitVector.GetY()) < gpTweakPlayer->GetOrbitZRange()) {
    mOrbitPoint.SetY(GetTranslation().GetY() + GetEyeHeight() + mOrbitVector.GetY());
  }
}

void CPlayerMP1::UpdateOrbitOrientation(float dt, CStateManager& mgr) {
  if (mMorphBallState != kMS_Unmorphed) {
    return;
  }
  switch (mOrbitState) {
  case kOS_OrbitObject:
  case kOS_OrbitPoint:
  case kOS_OrbitCarcass:
  case kOS_ForcedOrbitObject: {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    CVector3f direction = mOrbitPoint - GetTranslation();
    if (!mOrbitLockEstablished) {
      direction = logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform().GetColumn(2);
    }
    direction.SetY(0.f);
    if (direction.IsNormalizable()) {
      CTransform4f xf =
          CTransform4f::LookAt(CVector3f::skZeroVector, direction, CVector3f::skUpVector, 1.9073486e-06f);
      xf.SetTranslation(GetTranslation());
      SetTransform(xf);
    }
    break;
  }
  case kOS_NoOrbit:
    // The free aim draws Samus along, the more the longer it stays on something.
    if (x1610_1_) {
      CVector3f direction = mAimingCursor.GetCursorOrbitPosition(mgr) - GetTranslation();
      direction.SetY(0.f);
      if (direction.IsNormalizable()) {
        direction.Normalize();
        const float held = CMath::Clamp(0.f, float(mAimingCursor.GetCursorObjectCount()) / 60.f, 1.f);
        const CRelAngle angle =
            CRelAngle::FromRadians(dt * 1.0471976f * CMath::EaseInOut(held, CMath::kET_Sine, 0.25f, 0.75f, 0.f, 1.f, 2.f));
        const CQuaternion rotation =
            CQuaternion::ShortestRotationArcClamped(GetTransform().GetColumn(2), direction, angle);
        CTransform4f xf = rotation.BuildTransform4f() * GetTransform();
        xf.SetTranslation(GetTranslation());
        SetTransform(xf);
      }
    }
    break;
  default:
    break;
  }
}

void CPlayerMP1::UpdateOrbitSelection(const CFinalInput& input, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mOrbitNextTargetId = FindOrbitTargetId(mgr);
  const CScriptGrapplePointMP1* const point =
      TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId));
  const CScriptGrapplePointMP1* const nextPoint =
      TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitNextTargetId));
  if (point || (mOrbitState == kOS_Grapple && !nextPoint)) {
    mOrbitNextTargetId = kInvalidUniqueId;
    return;
  }
  if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_OrbitObject) &&
      mOrbitNextTargetId != kInvalidUniqueId) {
    SetOrbitTargetId(mOrbitNextTargetId, mgr);
    if (ValidateAimTargetId(mOrbitTargetId, mgr)) {
      SetAimTargetId(mOrbitTargetId);
    }
    SetOrbitState(kOS_OrbitObject, mgr);
    UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
  }
}

TUniqueId CPlayerMP1::FindOrbitTargetId(CStateManager& mgr) const {
  TUniqueId id = FindBestOrbitableObject(mOnScreenOrbitObjects, rstl::vector< TUniqueId >(), mOrbitZoneMode, mgr,
                                         kInvalidUniqueId);
  if (id == kInvalidUniqueId) {
    id = FindBestOrbitableObject(mOffScreenOrbitObjects, mOnScreenOrbitObjects, mOrbitZoneMode, mgr,
                                 kInvalidUniqueId);
  }
  return id;
}

bool CPlayerMP1::ValidateAimTargetId(TUniqueId id, CStateManager& mgr) {
  if (id == kInvalidUniqueId) {
    mAimTargetAverage.clear();
    mAimTargetTimer = 0.f;
    return false;
  }
  const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
  if (!act || !act->GetMaterialList().HasMaterial(kMT_Target) || !act->GetTargetable()) {
    return false;
  }
  if (mOrbitState == kOS_OrbitObject || mOrbitState == kOS_ForcedOrbitObject) {
    if (ValidateOrbitTargetId(mOrbitTargetId, mgr) == kOVR_OK) {
      return true;
    }
  } else if (id != kInvalidUniqueId && ValidateObjectForMode(id, mgr)) {
    return true;
  }
  SetAimTargetId(kInvalidUniqueId);
  mAimTargetTimer = 0.f;
  return false;
}

void CPlayerMP1::SetOrbitState(EPlayerOrbitState state, CStateManager& mgr) {
  mOrbitState = state;
  CFirstPersonCameraMP1* const camera = GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera();
  switch (state) {
  case kOS_OrbitObject:
    camera->SetLockCamera(false);
    break;
  case kOS_OrbitCarcass: {
    camera->SetLockCamera(true);
    CVector3f playerToPoint = mOrbitPoint - GetTranslation();
    playerToPoint.SetY(0.f);
    if (playerToPoint.IsNormalizable()) {
      x51c_ = playerToPoint.Magnitude();
    } else {
      x51c_ = 0.f;
    }
    SetOrbitTargetId(kInvalidUniqueId, mgr);
    mOrbitNextTargetId = kInvalidUniqueId;
    break;
  }
  case kOS_NoOrbit:
    mOrbitModeTimer = 0.28f;
    SetOrbitTargetId(kInvalidUniqueId, mgr);
    mOrbitNextTargetId = kInvalidUniqueId;
    break;
  case kOS_OrbitPoint:
    SetOrbitTargetId(kInvalidUniqueId, mgr);
    mOrbitNextTargetId = kInvalidUniqueId;
    break;
  default:
    break;
  }
}

void CPlayerMP1::UpdateOrbitInput(const CFinalInput& input, CStateManager& mgr) {
  if (mMorphBallState != kMS_Unmorphed) {
    return;
  }
  if (mOrbitPreventionTimer > 0.f) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  UpdateOrbitableObjects(mgr);
  if (mOrbitState == kOS_NoOrbit) {
    if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
      mOrbitNextTargetId = FindOrbitTargetIdScanVisor(mgr);
    } else {
      mOrbitNextTargetId = FindOrbitTargetId(mgr);
    }
  }
  if (GetDigitalHeldInput(mgr, input, NControlCommands::kC_OrbitObject)) {
    switch (mOrbitState) {
    case kOS_NoOrbit:
      if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_OrbitObject)) {
        SetOrbitTargetId(mOrbitNextTargetId, mgr);
        if (mOrbitTargetId != kInvalidUniqueId) {
          if (ValidateAimTargetId(mOrbitTargetId, mgr)) {
            SetAimTargetId(mOrbitTargetId);
          }
          SetOrbitState(kOS_OrbitObject, mgr);
          UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
        }
      }
      break;
    case kOS_Grapple:
      if (mOrbitTargetId == kInvalidUniqueId) {
        BreakGrapple(kOB_StopOrbit, mgr);
      }
      break;
    case kOS_OrbitObject:
      if (TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId))) {
        if (ValidateCurrentOrbitTargetId(mgr) == kOVR_OK) {
          UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
        } else {
          BreakGrapple(kOB_InvalidateTarget, mgr);
        }
      } else {
        const EOrbitValidationResult result = ValidateCurrentOrbitTargetId(mgr);
        if (result == kOVR_OK) {
          UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
        } else if (result == kOVR_BrokenLookAngle) {
          OrbitPoint(kOT_Far, mgr);
        } else if (result == kOVR_ExtremeHorizonAngle) {
          BreakOrbit(kOB_BadVerticalAngle, mgr);
        } else {
          ChooseCarcassOption(mgr);
        }
      }
      UpdateOrbitSelection(input, mgr);
      break;
    case kOS_OrbitPoint:
      if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_OrbitObject)) {
        SetOrbitTargetId(FindOrbitTargetId(mgr), mgr);
        if (mOrbitTargetId != kInvalidUniqueId) {
          if (ValidateAimTargetId(mOrbitTargetId, mgr)) {
            SetAimTargetId(mOrbitTargetId);
          }
          SetOrbitState(kOS_OrbitObject, mgr);
          UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
        }
      }
      UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
      break;
    case kOS_OrbitCarcass:
      if (GetDigitalPressedInput(mgr, input, NControlCommands::kC_OrbitObject)) {
        SetOrbitTargetId(FindOrbitTargetId(mgr), mgr);
        if (mOrbitTargetId != kInvalidUniqueId) {
          if (ValidateAimTargetId(mOrbitTargetId, mgr)) {
            SetAimTargetId(mOrbitTargetId);
          }
          SetOrbitState(kOS_OrbitObject, mgr);
          UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
        }
      }
      UpdateOrbitSelection(input, mgr);
      break;
    case kOS_ForcedOrbitObject:
      UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
      UpdateOrbitSelection(input, mgr);
      break;
    }
    if (mOrbitState == kOS_Grapple) {
      mOrbitNextTargetId = FindOrbitTargetId(mgr);
      if (mOrbitNextTargetId == mOrbitTargetId) {
        mOrbitNextTargetId = kInvalidUniqueId;
      }
    }
  } else {
    switch (mOrbitState) {
    case kOS_NoOrbit:
      break;
    case kOS_OrbitObject:
      if (TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId))) {
        BreakGrapple(kOB_Default, mgr);
      } else {
        BreakOrbit(kOB_StopOrbit, mgr);
      }
      break;
    case kOS_Grapple:
      if (!gpTweakPlayer->GetOrbitReleaseBreaksGrapple()) {
        mOrbitNextTargetId = FindOrbitTargetId(mgr);
        if (mOrbitNextTargetId == mOrbitTargetId) {
          mOrbitNextTargetId = kInvalidUniqueId;
        }
      } else {
        BreakGrapple(kOB_StopOrbit, mgr);
      }
      break;
    case kOS_ForcedOrbitObject:
      UpdateOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
      UpdateOrbitSelection(input, mgr);
      break;
    default:
      BreakOrbit(kOB_StopOrbit, mgr);
      break;
    }
  }
}

void CPlayerMP1::UpdateOrbitableObjects(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mNearbyOrbitObjects.clear();
  mOnScreenOrbitObjects.clear();
  mOffScreenOrbitObjects.clear();
  if (CheckOrbitDisableSourceList(mgr)) {
    return;
  }
  const CTransform4f& cameraXf = GetFirstPersonCameraTransform(mgr);
  float distance = GetOrbitMaxTargetDistance(mgr);
  if (mExtendTargetDistance) {
    distance *= 5.f;
  }
  const float x = gpTweakPlayer->GetOrbitNearX();
  const float y = gpTweakPlayer->GetOrbitNearZ();
  const CAABox box = CAABox(CVector3f(-x, -y, 0.f), CVector3f(x, y, distance)).GetTransformedAABox(cameraXf);
  CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Orbit));
  if (logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Scannable));
  }
  TEntityList nearList;
  logic.BuildNearList(nearList, box, filter, nullptr);
  FindOrbitableObjects(nearList, mNearbyOrbitObjects, mOrbitZoneMode, kZT_Always, CVector3f::skOneVector, mgr, true);

  // The objects to be tested by the graphics chip: these and all grapple points on the screen.
  {
    TMP1ObjectIterator< TGrapplePointMP1List > points(logic.GetGameObjectSmallList(kGOL_GrapplePoint));
    rstl::vector< TUniqueId > objects;
    objects.reserve(ulong(mNearbyOrbitObjects.capacity()));
    objects.insert_into(objects.end(), ulong(mNearbyOrbitObjects.size()), mNearbyOrbitObjects.begin());
    while (IMP1EntityBaseGOC* component = points.Next()) {
      const CActorMP1* const point = static_cast< const CActorMP1* >(component->GetEntityMP1());
      if (!point->GetActive()) {
        continue;
      }
      const CVector3f position = point->GetOrbitPosition(mgr);
      const CVector3f screen = CVector3f::ByElementMultiply(
          mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, position), CVector3f(1.f, 1.f, 1.f));
      if (mgr.DisplayManager()->IsNormalizedScreenSpacePositionValid(screen) &&
          rstl::find(objects.begin(), objects.end(), point->GetUniqueId()) == objects.end()) {
        ReserveByDoubling(objects, ulong(objects.size()) + 1);
        objects.push_back(point->GetUniqueId());
      }
    }
    UpdateScanAndGrappleQueries(objects, mgr);
  }

  FindOrbitableObjects(nearList, mOnScreenOrbitObjects, mOrbitZoneMode, mOrbitZoneType, CVector3f::skOneVector, mgr,
                       true);
  if (mOrbitZoneMode != kZI_Scan &&
      gpGameState->GetGameOptions().GetCurrentControllerScheme() != CGameOptionsMP1::kCS_Pointer) {
    FindOrbitableObjects(nearList, mOffScreenOrbitObjects, mOrbitZoneMode, mOrbitZoneType,
                         CVector3f(0.4f, 1.f, 1.f), mgr, true);
  }
}

TUniqueId CPlayerMP1::FindOrbitTargetIdScanVisor(CStateManager& mgr) const {
  TUniqueId id = FindBestOrbitableObject(mOnScreenOrbitObjects, rstl::vector< TUniqueId >(), mOrbitZoneMode, mgr,
                                         mOrbitNextTargetId);
  if (id == kInvalidUniqueId) {
    id = FindBestOrbitableObject(mOffScreenOrbitObjects, mOnScreenOrbitObjects, mOrbitZoneMode, mgr,
                                 mOrbitNextTargetId);
  }
  return id;
}

void CPlayerMP1::BreakGrapple(EOrbitBrokenType type, CStateManager& mgr) {
  mJumpCameraTimer = 0.f;
  mFallCameraTimer = 0.f;
  if (mGrappleState == kGS_Swinging) {
    ApplyGrappleJump(mgr);
    PreventFallingCameraPitch();
    mGrappleJumpTimeout = gpTweakPlayer->GetGrappleReleaseTime();
  }
  BreakOrbit(type, mgr);
  mGrappleState = kGS_None;
  mGun->GrappleArm().SetAnimState(CGrappleArmMP1::kAS_OutOfGrapple);
  if (type == kOB_Respawn) {
    mGun->GrappleArm().SetAnimState(CGrappleArmMP1::kAS_Done);
  }
  if (!CheckPostGrapple()) {
    DrawGun(mgr);
  }
}

void CPlayerMP1::OrbitPoint(EPlayerOrbitType type, CStateManager& mgr) {
  mOrbitType = type;
  SetOrbitState(kOS_OrbitPoint, mgr);
  SetOrbitPosition(gpTweakPlayer->GetOrbitNormalDistance(mOrbitType), mgr);
}

void CPlayerMP1::UpdateOrbitZone(CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
    mOrbitZoneType = kZT_Ellipse;
    x514_ = 1;
    mOrbitZoneMode = kZI_Targeting;
  } else {
    mOrbitZoneType = kZT_Ellipse;
    x514_ = 2;
    mOrbitZoneMode = kZI_Scan;
  }
}

void CPlayerMP1::UpdateOrbitModeTimer(float dt) {
  if (mOrbitState == kOS_NoOrbit) {
    if (mOrbitModeTimer > 0.f) {
      mOrbitModeTimer -= dt;
    } else {
      mOrbitModeTimer = 0.f;
    }
  } else {
    mOrbitModeTimer += dt;
    if (mOrbitModeTimer > gpTweakPlayer->GetOrbitModeTimer()) {
      mOrbitModeTimer = gpTweakPlayer->GetOrbitModeTimer();
    }
  }
  x1638_ = CMath::Clamp(0.f, mOrbitModeTimer / gpTweakPlayer->GetOrbitModeTimer(), 1.f);
}

void CPlayerMP1::UpdateOrbitPreventionTimer(float dt) {
  if (mOrbitPreventionTimer > 0.f) {
    mOrbitPreventionTimer -= dt;
  }
}

void CPlayerMP1::AddOrbitDisableSource(CStateManager& mgr, TUniqueId id) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mOrbitDisableList.size() >= mOrbitDisableList.capacity()) {
    return;
  }
  for (const TUniqueId& source : mOrbitDisableList) {
    if (source == id) {
      return;
    }
  }
  mOrbitDisableList.push_back(id);
  SetAimTargetId(kInvalidUniqueId);
  if (!TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId))) {
    SetOrbitTargetId(kInvalidUniqueId, mgr);
  }
}

void CPlayerMP1::RemoveOrbitDisableSource(TUniqueId id) {
  for (rstl::reserved_vector< TUniqueId, 5 >::iterator it = mOrbitDisableList.begin(); it != mOrbitDisableList.end();
       ++it) {
    if (*it == id) {
      mOrbitDisableList.erase(it, it + 1);
      return;
    }
  }
}

bool CPlayerMP1::CheckOrbitDisableSourceList() const { return !mOrbitDisableList.empty(); }

bool CPlayerMP1::CheckOrbitDisableSourceList(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (rstl::reserved_vector< TUniqueId, 5 >::iterator it = mOrbitDisableList.begin();
       it != mOrbitDisableList.end();) {
    if (!logic.GetObjectById(*it)) {
      mOrbitDisableList.erase(it, it + 1);
      it = mOrbitDisableList.begin();
    } else {
      ++it;
    }
  }
  return !mOrbitDisableList.empty();
}

// From the middle of the zone, in pixels.
static inline int ZoneDistanceX(const CVector3f& screenCoords, int halfWidth, CPlayerMP1::EPlayerZoneInfo zone,
                                const CStateManager& mgr) {
  const int x = int(screenCoords.GetX() * float(halfWidth) + float(halfWidth)) -
                gpTweakPlayer->GetOrbitZoneCentreX(zone, mgr);
  return x < 0 ? -x : x;
}

static inline int ZoneDistanceY(const CVector3f& screenCoords, int halfHeight, CPlayerMP1::EPlayerZoneInfo zone,
                                const CStateManager& mgr) {
  const int y = int(screenCoords.GetY() * float(halfHeight) + float(halfHeight)) -
                gpTweakPlayer->GetOrbitZoneCentreY(zone, mgr);
  return y < 0 ? -y : y;
}

bool CPlayerMP1::WithinOrbitScreenEllipse(const CVector3f& screenCoords, EPlayerZoneInfo zone,
                                          const CStateManager& mgr) const {
  if (!mgr.DisplayManager()->IsNormalizedScreenSpacePositionValid(screenCoords)) {
    return false;
  }
  const int halfWidth = CTweakPlayerMP1::GetViewportOrbitWidth() / 2;
  const int halfHeight = CTweakPlayerMP1::GetViewportOrbitHeight() / 2;
  const float x = float(ZoneDistanceX(screenCoords, halfWidth, zone, mgr));
  const float y = float(ZoneDistanceY(screenCoords, halfHeight, zone, mgr));
  const float widthSq =
      float(gpTweakPlayer->GetOrbitZoneWidth(mgr, zone) * gpTweakPlayer->GetOrbitZoneWidth(mgr, zone));
  const float heightSq = float(gpTweakPlayer->GetOrbitZoneHeight(zone) * gpTweakPlayer->GetOrbitZoneHeight(zone));
  return x * x <= (1.f - y * y / heightSq) * widthSq;
}

bool CPlayerMP1::WithinOrbitScreenBox(const CVector3f& screenCoords, EPlayerZoneInfo zone, EPlayerZoneType type,
                                      const CStateManager& mgr) const {
  switch (type) {
  case kZT_Box: {
    if (!mgr.DisplayManager()->IsNormalizedScreenSpacePositionValid(screenCoords)) {
      return false;
    }
    const int halfWidth = CTweakPlayerMP1::GetViewportOrbitWidth() / 2;
    const int halfHeight = CTweakPlayerMP1::GetViewportOrbitHeight() / 2;
    return ZoneDistanceX(screenCoords, halfWidth, zone, mgr) <= gpTweakPlayer->GetOrbitZoneWidth(mgr, zone) &&
           ZoneDistanceY(screenCoords, halfHeight, zone, mgr) <= gpTweakPlayer->GetOrbitZoneHeight(zone);
  }
  case kZT_Ellipse:
    return WithinOrbitScreenEllipse(screenCoords, zone, mgr);
  default:
    return mgr.DisplayManager()->IsNormalizedScreenSpacePositionValid(screenCoords);
  }
}

void CPlayerMP1::FindOrbitableObjects(const rstl::reserved_vector< TUniqueId, 1024 >& nearObjects,
                                      rstl::vector< TUniqueId >& listOut, EPlayerZoneInfo zone, EPlayerZoneType type,
                                      const CVector3f& scale, CStateManager& mgr, bool onScreenTest) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f eyePosition = GetEyePosition();
  for (const TUniqueId& id : nearObjects) {
    const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
    if (!act || act->GetUniqueId() == GetUniqueId() || ValidateOrbitTargetId(act->GetUniqueId(), mgr) != kOVR_OK) {
      continue;
    }
    const CVector3f orbitPosition = act->GetOrbitPosition(mgr);
    const CVector3f screen =
        CVector3f::ByElementMultiply(mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, orbitPosition), scale);
    if (WithinOrbitScreenBox(screen, zone, type, mgr) != onScreenTest) {
      continue;
    }
    const float distance = (orbitPosition - eyePosition).Magnitude();
    if (act->GetDoTargetDistanceTest() && !(distance <= GetOrbitMaxTargetDistance(mgr))) {
      continue;
    }
    if (listOut.size() != listOut.capacity()) {
      listOut.push_back(act->GetUniqueId());
    }
  }
}

// How far it is from the zone's middle, in pixels; both are given in the screen's normalized coordinates.
static inline float ScreenDistance(const CVector3f& screen, float centerX, float centerY) {
  const float x = (screen.GetX() - centerX) * float(CTweakPlayerMP1::GetViewportOrbitWidth());
  const float y = (screen.GetY() - centerY) * float(CTweakPlayerMP1::GetViewportOrbitHeight());
  return CVector2f(x, y).Magnitude();
}

TUniqueId CPlayerMP1::FindBestOrbitableObject(const rstl::vector< TUniqueId >& ids,
                                              const rstl::vector< TUniqueId >& excluded, EPlayerZoneInfo zone,
                                              const CStateManager& mgr, TUniqueId preferred) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f eyePosition = GetEyePosition();
  TUniqueId bestId = kInvalidUniqueId;
  const bool scanning = logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan;
  const float halfWidth = float(CTweakPlayerMP1::GetViewportOrbitWidth()) * 0.5f;
  const float halfHeight = float(CTweakPlayerMP1::GetViewportOrbitHeight()) * 0.5f;
  const float centerX = (float(gpTweakPlayer->GetOrbitZoneCentreX(zone, mgr)) - halfWidth) / halfWidth;
  const float centerY = (float(gpTweakPlayer->GetOrbitZoneCentreY(zone, mgr)) - halfHeight) / halfHeight;
  float bestDistance = 10000.f;
  float bestScreenDistance = 10000.f;
  for (const TUniqueId& id : ids) {
    if (rstl::find(excluded.begin(), excluded.end(), id) != excluded.end()) {
      continue;
    }
    const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
    if (!act || (scanning && !act->IsScannable())) {
      continue;
    }
    const CVector3f orbitPosition = act->GetOrbitPosition(mgr);
    const CVector3f eyeToOrbit = orbitPosition - eyePosition;
    const float distance = eyeToOrbit.Magnitude();
    const CVector3f screen = mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, orbitPosition);
    if (!mgr.DisplayManager()->IsNormalizedScreenSpacePositionValid(screen) || id == mOrbitTargetId) {
      continue;
    }
    const CScriptGrapplePointMP1* const point = TCastToConstPtr< CScriptGrapplePointMP1 >(act);
    if (point && !scanning && point->GetUniqueId() != mOrbitTargetId) {
      const bool hasGrapple = logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam);
      if (distance < bestDistance && hasGrapple && distance < gpTweakPlayer->GetOrbitDistanceMax() &&
          IsScanOrGrapplePointVisible(id)) {
        if (point->GetGrappleParameters().GetLockSwingTurn()) {
          CVector3f pointToPlayer = GetTranslation() - point->GetTranslation();
          if (pointToPlayer.IsNormalizable()) {
            const CVector3f forward = point->GetTransform().GetColumn(2).AsNormalized();
            pointToPlayer.SetY(0.f);
            if (__builtin_fabsf(CVector3f::Dot(forward, pointToPlayer.AsNormalized())) <= 0.70710677f) {
              continue;
            }
          }
        }
        bestId = act->GetUniqueId();
        bestScreenDistance = ScreenDistance(screen, centerX, centerY);
        bestDistance = distance;
      }
    } else if (!scanning && bestDistance - distance > gpTweakPlayer->GetOrbitDistanceThreshold()) {
      TEntityList nearList;
      logic.BuildNearList(nearList, eyePosition, eyeToOrbit.AsNormalized(), distance, kOccluderFilter, act);
      RemoveOccludedObjects(logic, nearList);
      if (logic.LineOfSightTest(eyePosition, orbitPosition, nearList, kLineOfSightCollisionFilter, nullptr)) {
        bestId = act->GetUniqueId();
        bestScreenDistance = ScreenDistance(screen, centerX, centerY);
        bestDistance = distance;
      }
    } else if (scanning || __builtin_fabsf(distance - bestDistance) < gpTweakPlayer->GetOrbitDistanceThreshold()) {
      float screenDistance = ScreenDistance(screen, centerX, centerY);
      if (scanning && act->GetUniqueId() == preferred) {
        // Not to change at every step.
        screenDistance = CMath::FastMax(0.f, screenDistance - 20.f);
      }
      if (screenDistance < bestScreenDistance) {
        if (scanning && act->IsScannable()) {
          if (!IsScanOrGrapplePointVisible(id)) {
            continue;
          }
        } else {
          TEntityList nearList;
          logic.BuildNearList(nearList, eyePosition, eyeToOrbit.AsNormalized(), distance, kOccluderFilter, act);
          RemoveOccludedObjects(logic, nearList);
          if (!logic.LineOfSightTest(eyePosition, orbitPosition, nearList, kLineOfSightCollisionFilter, nullptr)) {
            continue;
          }
        }
        bestId = act->GetUniqueId();
        bestDistance = distance;
        bestScreenDistance = screenDistance;
      }
    }
  }
  return bestId;
}

bool CPlayerMP1::IsScanOrGrapplePointVisible(TUniqueId id) const {
  return mScanAndGrappleQueries.get() != nullptr && mScanAndGrappleQueries->IsObjectVisible(id);
}

void CPlayerMP1::UpdateScanAndGrappleQueries(const rstl::vector< TUniqueId >& ids, const CStateManager& mgr) const {
  static const CMaterialListMP1 passthroughList(kMT_ProjectilePassthrough, kMT_ScanPassthrough);
  static const CMaterialListMP1 noList;
  static const CMaterialFilterMP1 passthroughFilter =
      CMaterialFilterMP1::MakeIncludeExclude(passthroughList, noList);
  [[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 passthroughCollisionFilter(passthroughFilter);
  static const CMaterialFilterMP1 behindFilter = CMaterialFilterMP1::MakeIncludeExclude(
      kOccluderIncludeList,
      CMaterialListMP1(kMT_ProjectilePassthrough, kMT_ScanPassthrough, kMT_Player, kMT_Character));
  [[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 behindCollisionFilter(behindFilter);

  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const bool scanning = logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan;
  const bool hasGrapple = logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam);
  if (!scanning && !hasGrapple) {
    return;
  }
  const CVector3f cameraPosition = logic.GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
  for (const TUniqueId& id : ids) {
    const CActorMP1* const act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
    if (!act) {
      continue;
    }
    const CScriptGrapplePointMP1* const point =
        hasGrapple ? TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(id)) : nullptr;
    const bool scannable = scanning && act->IsScannable();
    if (!point && !scannable) {
      continue;
    }
    const float maxDistance = scannable ? gpTweakPlayer->GetScanMaxTargetDistance() : 3.4028235e+38f;
    const CVector3f orbitPosition = act->GetOrbitPosition(mgr);
    const CVector3f collisionPosition = act->GetScanObjectCollisionPosition(mgr);
    const CVector3f* position = &collisionPosition;
    bool inReach = false;
    bool visible = false;
    const CVector3f cameraToCollision = collisionPosition - cameraPosition;
    const float distance = cameraToCollision.Magnitude();
    if (cameraToCollision.IsNormalizable() && distance < maxDistance) {
      TEntityList nearList;
      const CIncludeExcludeCollisionFilterMP1& collisionFilter =
          scannable ? kLineOfSightCollisionFilter : kGrappleCollisionFilter;
      const CMaterialFilterMP1& filter = scannable ? kOccluderFilter : kGrappleOccluderFilter;
      TUniqueId hitId = kInvalidUniqueId;
      const CVector3f direction = cameraToCollision.AsNormalized();
      logic.BuildNearList(nearList, cameraPosition, cameraToCollision.AsNormalized(), distance, filter, act);
      RemoveOccludedObjects(logic, nearList);
      const CRayCastResultMP1 ray =
          logic.RayWorldIntersection(hitId, cameraPosition, direction, distance, collisionFilter, nearList);
      if (!ray.IsValid()) {
        inReach = true;
        const CVector3f cameraToOrbit = orbitPosition - cameraPosition;
        const float orbitDistance = cameraToOrbit.Magnitude();
        if (cameraToOrbit.IsNormalizable() && orbitDistance < maxDistance) {
          visible = NCollisionMP1::RayStaticLineOfSightTest(mgr, cameraPosition, cameraToOrbit.AsNormalized(),
                                                            orbitDistance, passthroughCollisionFilter);
        }
        if (scannable) {
          // From the point where the rays end to the one that is shown.
          const CVector3f collisionToOrbit = orbitPosition - collisionPosition;
          float behind = collisionToOrbit.Magnitude();
          bool clear = false;
          if (collisionToOrbit.IsNormalizable()) {
            behind += 0.2f;
            if (behind < maxDistance) {
              TEntityList behindList;
              const CStateManagerGameLogicMP1& behindLogic = GameLogicMP1(mgr);
              behindLogic.BuildNearList(behindList, collisionPosition, collisionToOrbit.AsNormalized(), behind,
                                        behindFilter, act);
              RemoveOccludedObjects(behindLogic, behindList);
              clear = NCollisionMP1::RayDynamicLineOfSightTest(mgr, collisionPosition,
                                                               collisionToOrbit.AsNormalized(), behind,
                                                               behindCollisionFilter, behindList, act);
            }
          }
          if (!clear) {
            visible = false;
            position = &orbitPosition;
          }
        }
      }
    }
    mScanAndGrappleQueries->UpdateVisible(id, inReach, visible);
    mScanAndGrappleQueries->AddOcclusionInstance(id, *position, CVector2f(0.2f, 0.2f), visible);
  }
}

bool CPlayerMP1::IsScanOrGrapplePointVisibleToRender(TUniqueId id) const {
  return mScanAndGrappleQueries.get() != nullptr && mScanAndGrappleQueries->IsObjectVisibleToRender(id);
}

TUniqueId CPlayerMP1::CheckEnemiesAgainstOrbitZone(const rstl::reserved_vector< TUniqueId, 1024 >& ids,
                                                   EPlayerZoneInfo zone, EPlayerZoneType type,
                                                   CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f eyePosition = GetEyePosition();
  TUniqueId bestId = kInvalidUniqueId;
  const float halfWidth = float(CTweakPlayerMP1::GetViewportOrbitWidth()) * 0.5f;
  const float halfHeight = float(CTweakPlayerMP1::GetViewportOrbitHeight()) * 0.5f;
  const float centerX = (float(gpTweakPlayer->GetOrbitZoneCentreX(zone, mgr)) - halfWidth) / halfWidth;
  const float centerY = (float(gpTweakPlayer->GetOrbitZoneCentreY(zone, mgr)) - halfHeight) / halfHeight;
  float bestDistance = 10000.f;
  float bestScreenDistance = 10000.f;
  for (const TUniqueId& id : ids) {
    const CActorMP1* const act = static_cast< const CActorMP1* >(logic.GetObjectById(id));
    if (!act || act->GetUniqueId() == GetUniqueId() || !ValidateObjectForMode(act->GetUniqueId(), mgr)) {
      continue;
    }
    const CVector3f aimPosition = act->GetAimPosition(mgr, 0.f);
    const CVector3f screen = mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, aimPosition);
    if (!WithinOrbitScreenBox(screen, zone, type, mgr)) {
      continue;
    }
    const CVector3f eyeToAim = aimPosition - eyePosition;
    const float distance = eyeToAim.Magnitude();
    if (!(distance <= gpTweakPlayer->GetAimMaxDistance())) {
      continue;
    }
    if (bestDistance - distance > gpTweakPlayer->GetAimThresholdDistance()) {
      TEntityList nearList;
      TUniqueId hitId = kInvalidUniqueId;
      logic.BuildNearList(nearList, eyePosition, eyeToAim.AsNormalized(), distance, kOccluderFilter, act);
      const CRayCastResultMP1 ray = logic.RayWorldIntersection(
          hitId, eyePosition, eyeToAim.AsNormalized(), distance, kLineOfSightCollisionFilter, nearList);
      if (!ray.IsValid()) {
        bestId = act->GetUniqueId();
        bestScreenDistance = ScreenDistance(screen, centerX, centerY);
        bestDistance = distance;
      }
    } else if (__builtin_fabsf(distance - bestDistance) < gpTweakPlayer->GetAimThresholdDistance()) {
      const float screenDistance = ScreenDistance(screen, centerX, centerY);
      if (screenDistance < bestScreenDistance) {
        TEntityList nearList;
        TUniqueId hitId = kInvalidUniqueId;
        logic.BuildNearList(nearList, eyePosition, eyeToAim.AsNormalized(), distance, kOccluderFilter, act);
        const CRayCastResultMP1 ray = logic.RayWorldIntersection(
            hitId, eyePosition, eyeToAim.AsNormalized(), distance, kLineOfSightCollisionFilter, nearList);
        if (!ray.IsValid()) {
          bestId = act->GetUniqueId();
          bestScreenDistance = screenDistance;
          bestDistance = distance;
        }
      }
    }
  }
  return bestId;
}

bool CPlayerMP1::ValidateObjectForMode(TUniqueId id, CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CActorMP1* const act = const_cast< CActorMP1* >(TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id)));
  if (!act || id == kInvalidUniqueId) {
    return false;
  }
  if (TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(id))) {
    return true;
  }
  if (GetCombatMode()) {
    if (act->HealthInfo(mgr) == nullptr) {
      if (act->GetMaterialList().HasMaterial(kMT_Projectile) || act->IsScannable()) {
        return true;
      }
      if (const CScriptGrapplePointMP1* point =
              TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(id))) {
        const CVector3f playerToPoint = point->GetTranslation() - GetTranslation();
        if (playerToPoint.IsNormalizable() && playerToPoint.Magnitude() < gpTweakPlayer->GetOrbitDistanceMax()) {
          return true;
        }
      }
    } else if (act->HealthInfo(mgr)->GetHP() > 0.f) {
      return true;
    }
  }
  if (GetExplorationMode()) {
    if (act->HealthInfo(mgr) != nullptr) {
      return true;
    }
    if (const CScriptGrapplePointMP1* point = TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(id))) {
      const CVector3f playerToPoint = point->GetTranslation() - GetTranslation();
      return playerToPoint.IsNormalizable() && playerToPoint.Magnitude() < gpTweakPlayer->GetOrbitDistanceMax();
    }
    return true;
  }
  return false;
}

TUniqueId CPlayerMP1::FindAimTargetId(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CTransform4f& cameraXf = GetFirstPersonCameraTransform(mgr);
  float distance = gpTweakPlayer->GetAimMaxDistance();
  if (mExtendTargetDistance) {
    distance *= 5.f;
  }
  const float x = gpTweakPlayer->GetAimBoxWidth();
  const float y = gpTweakPlayer->GetAimBoxHeight();
  const CAABox box = CAABox(CVector3f(-x, -y, 0.f), CVector3f(x, y, distance)).GetTransformedAABox(cameraXf);
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Target));
  TEntityList nearList;
  logic.BuildNearList(nearList, box, filter, this);
  return CheckEnemiesAgainstOrbitZone(nearList, kZI_Targeting, kZT_Ellipse, mgr);
}

void CPlayerMP1::UpdateAimTargetTimer(float dt) {
  if (mAimTarget != kInvalidUniqueId && mAimTargetTimer > 0.f) {
    mAimTargetTimer -= dt;
  }
}

void CPlayerMP1::UpdateAimTarget(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!ValidateAimTargetId(mAimTarget, mgr)) {
    SetAimTargetId(kInvalidUniqueId);
  }
  if (!GetCombatMode()) {
    SetAimTargetId(kInvalidUniqueId);
    mAimTargetTimer = 0.f;
    return;
  }
  if (!gkAutoAim && gkAutoAimAtOrbitedObject) {
    SetAimTargetId(kInvalidUniqueId);
    mAimTargetTimer = 0.f;
    if ((mOrbitState == kOS_OrbitObject || mOrbitState == kOS_ForcedOrbitObject) &&
        ValidateOrbitTargetId(mOrbitTargetId, mgr) == kOVR_OK) {
      SetAimTargetId(mOrbitTargetId);
    }
    return;
  }
  const CActorMP1* act = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mAimTarget));
  if (act && !act->GetMaterialList().HasMaterial(kMT_Target)) {
    act = nullptr;
  }
  if (mGun->GetPrimaryWeaponId() == CPlayerStateMP1::kBI_Wave && mGun->GetAuxWeapon().IsComboFxFiring(mgr)) {
    if ((mOrbitState == kOS_OrbitObject || mOrbitState == kOS_ForcedOrbitObject) &&
        ValidateOrbitTargetId(mOrbitTargetId, mgr) == kOVR_OK) {
      SetAimTargetId(mOrbitTargetId);
      return;
    }
  } else if (mOrbitState != kOS_NoOrbit) {
    return;
  }
  if (!ValidateAimTargetId(mAimTarget, mgr)) {
    if (act && ValidateObjectForMode(mAimTarget, mgr)) {
      SetAimTargetId(kInvalidUniqueId);
    } else {
      SetAimTargetId(FindAimTargetId(mgr));
    }
  }
}

void CPlayerMP1::SetOrbitPosition(float distance, CStateManager& mgr) {
  CTransform4f cameraXf = GetFirstPersonCameraTransform(mgr);
  if (mOrbitState == kOS_OrbitPoint && mOrbitBrokenType == kOB_BadVerticalAngle) {
    cameraXf = GetTransform();
  }
  CVector3f flatForward = cameraXf.GetColumn(2);
  flatForward.SetY(0.f);
  const float dot =
      CMath::Clamp(-1.f, CVector3f::Dot(flatForward.AsNormalized(), cameraXf.GetColumn(2)), 1.f);
  const CVector3f orbitVector(0.f, 0.f, distance / dot);
  mOrbitPoint = cameraXf.GetTranslation() + cameraXf.Rotate(orbitVector);
  mOrbitVector = CVector3f(0.f, mOrbitPoint.GetY() - cameraXf.GetTranslation().GetY(), distance);
}

CVector3f CPlayerMP1::GetHUDOrbitTargetPosition() const {
  return mCameraBob->GetCameraBobTransformation().GetTranslation() + mOrbitPoint;
}

void CPlayerMP1::OrbitCarcass(CStateManager& mgr) {
  if (mOrbitState == kOS_OrbitObject) {
    mOrbitType = kOT_Default;
    SetOrbitState(kOS_OrbitCarcass, mgr);
  }
}

void CPlayerMP1::PreventFallingCameraPitch() {
  mJumpCameraTimer = 0.f;
  mFallCameraTimer = 0.01f;
  mCancelCameraPitch = true;
}

bool CPlayerMP1::CheckPostGrapple() const {
  return mMovementState != NPlayer::kMS_OnGround && mGrappleJumpTimeout > 0.f;
}

void CPlayerMP1::TryToBreakOrbit(TUniqueId id, EOrbitBrokenType type, CStateManager& mgr) {
  switch (mOrbitState) {
  case kOS_OrbitObject:
  case kOS_ForcedOrbitObject:
  case kOS_Grapple:
    if (id == mOrbitTargetId) {
      BreakOrbit(type, mgr);
    }
    break;
  default:
    break;
  }
}

void CPlayerMP1::ApplyGrappleJump(CStateManager& mgr) {
  const CScriptGrapplePointMP1* const point =
      TCastToConstPtr< CScriptGrapplePointMP1 >(GameLogicMP1(mgr).GetObjectById(mOrbitTargetId));
  if (!point) {
    return;
  }
  CVector3f swingAxis = mGrappleSwingAxis;
  if (mGrappleSwingTimer < 0.5f * gpTweakPlayer->GetGrappleSwingPeriod()) {
    swingAxis = -swingAxis;
  }
  const CVector3f pointToPlayer = GetTranslation() - point->GetTranslation();
  const CVector3f cross = CVector3f::Cross(pointToPlayer.AsNormalized(), swingAxis);
  CVector3f pointToPlayerFlat = pointToPlayer;
  pointToPlayerFlat.SetY(0.f);
  float dot = 1.f;
  if (pointToPlayerFlat.IsNormalizable() && cross.IsNormalizable()) {
    dot = CMath::Clamp(-1.f, __builtin_fabsf(CVector3f::Dot(cross.AsNormalized(), pointToPlayerFlat.AsNormalized())), 1.f);
  }
  ApplyForceWR(mgr, dot * (gpTweakPlayer->GetGrappleJumpForce() * cross * 10000.f), CAxisAngle::ZeroRotation());
}

void CPlayerMP1::BeginGrapple(CVector3f& direction, CStateManager& mgr) {
  direction.SetY(0.f);
  if (!direction.IsNormalizable()) {
    return;
  }
  mGrappleSwingAxis.SetX(-direction.GetZ());
  mGrappleSwingAxis.SetZ(direction.GetX());
  mGrappleSwingAxis.Normalize();
  SetOrbitState(kOS_Grapple, mgr);
  mGrappleState = kGS_Pull;
  mGrappleSwingTimer = 0.f;
  RemoveMaterial(kMT_GroundCollider, mgr);
}

void CPlayerMP1::UpdateGrappleState(CStateManager& mgr, float dt) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam)) {
    return;
  }
  mGrappleJumpTimeout = CMath::FastMax(0.f, mGrappleJumpTimeout - dt);
  if (mMorphBallState == kMS_Morphed || logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan ||
      logic.GetPlayerState()->GetTransitioningVisor() == CPlayerStateMP1::kPV_Scan) {
    return;
  }
  if (mOrbitTargetId == kInvalidUniqueId) {
    if (mGrappleState != kGS_None) {
      BreakGrapple(kOB_Default, mgr);
    }
    return;
  }
  const CScriptGrapplePointMP1* const point =
      TCastToConstPtr< CScriptGrapplePointMP1 >(logic.GetObjectById(mOrbitTargetId));
  if (point) {
    const CVector3f eyePosition = GetEyePosition();
    CVector3f playerToPoint = point->GetTranslation() - eyePosition;
    CVector3f playerToPointFlat = playerToPoint;
    playerToPointFlat.SetY(0.f);
    if (playerToPoint.IsNormalizable() && playerToPointFlat.IsNormalizable() && playerToPointFlat.Magnitude() > 2.f &&
        mOrbitState == kOS_OrbitObject && playerToPoint.IsNormalizable()) {
      const CRayCastResultMP1 ray = logic.RayStaticIntersection(
          eyePosition, playerToPoint.AsNormalized(), playerToPoint.Magnitude(), kLineOfSightCollisionFilter);
      if (!ray.IsValid()) {
        HolsterGun(mgr);
        switch (mGrappleState) {
        case kGS_None:
          mGrappleState = kGS_Firing;
          mGun->GrappleArm().Activate(true);
          break;
        case kGS_Firing:
        case kGS_Swinging:
          switch (mGun->GrappleArm().GetAnimState()) {
          case CGrappleArmMP1::kAS_IntoGrappleIdle:
            mGun->GrappleArm().SetAnimState(CGrappleArmMP1::kAS_FireGrapple);
            break;
          case CGrappleArmMP1::kAS_Connected:
            BeginGrapple(playerToPoint, mgr);
            break;
          default:
            break;
          }
          break;
        default:
          break;
        }
      }
    }
  }
  if (mOrbitState == kOS_Grapple) {
    if (!point) {
      BreakGrapple(kOB_Default, mgr);
      return;
    }
    const CVector3f eyePosition = GetEyePosition();
    const CVector3f playerToPoint = point->GetTranslation() - eyePosition;
    if (playerToPoint.IsNormalizable()) {
      const CRayCastResultMP1 ray = logic.RayStaticIntersection(
          eyePosition, playerToPoint.AsNormalized(), playerToPoint.Magnitude(), kLineOfSightCollisionFilter);
      if (ray.IsValid()) {
        BreakGrapple(kOB_LostGrappleLineOfSight, mgr);
      }
    }
  }
}

bool CPlayerMP1::ValidateFPPosition(CVector3f position, CStateManager& mgr) {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CVector3f margin(1.f, 1.f, 1.f);
  const CAABox box(position + (mFpBounds.GetMinPoint() - margin), position + (mFpBounds.GetMaxPoint() + margin));
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x8000));
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(world, box, GetPhysicsObjectId(), nearList);
  const CAABox& baseBounds = GetBaseBoundingBox();
  const CCollidableAABox collisionBounds(
      kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(),
      CAABox(position + baseBounds.GetMinPoint(), position + baseBounds.GetMaxPoint()));
  return !NPhysicsCollision::GetCollision_Boolean(world, collisionBounds, CTransform4f::skIdentity, nearList, filter);
}

void CPlayerMP1::ApplyGrappleForces(const CFinalInput& input, CStateManager& mgr, float dt) {
  const CVector3f playerPosition = GetTranslation();
  if (const CScriptGrapplePointMP1* point =
          TCastToConstPtr< CScriptGrapplePointMP1 >(GameLogicMP1(mgr).GetObjectById(mOrbitTargetId))) {
    const CVector3f pointPosition = point->GetTranslation();
    switch (mGrappleState) {
    case kGS_Pull: {
      const CVector3f swingLow = pointPosition + CVector3f(0.f, -gpTweakPlayer->GetGrappleSwingLength(), 0.f);
      const CVector3f playerToPoint = pointPosition - GetTranslation();
      if (playerToPoint.IsNormalizable()) {
        CVector3f playerToSwingLow = swingLow - playerPosition;
        if (playerToSwingLow.IsNormalizable()) {
          const float distanceToLow = playerToSwingLow.Magnitude();
          playerToSwingLow.Normalize();
          const float timeToLow =
              CMath::Clamp(-1.f, distanceToLow / gpTweakPlayer->GetGrapplePullSpeedProportion(), 1.f);
          const float pullSpeed =
              gpTweakPlayer->GetGrapplePullSpeedMin() +
              (gpTweakPlayer->GetGrapplePullSpeedMax() - gpTweakPlayer->GetGrapplePullSpeedMin()) * timeToLow;
          SetVelocityWR(mgr, playerToSwingLow * pullSpeed);
          if (distanceToLow < gpTweakPlayer->GetMaxGrappleLockedTurnAlignDistance()) {
            mGrappleState = kGS_Swinging;
            mGrappleSwingTimer = 0.25f * gpTweakPlayer->GetGrappleSwingPeriod();
            mGrappleJumpTimeout = 0.f;
            mAligningGrappleSwingTurn = point->GetGrappleParameters().GetLockSwingTurn();
          } else {
            const CMotionStateMP1 motion = PredictMotion(mgr, dt);
            CVector3f lookDirectionFlat = GetTransform().GetColumn(2);
            CVector3f newPlayerToPoint = pointPosition - (GetTranslation() + motion.GetTranslation());
            lookDirectionFlat.SetY(0.f);
            if (lookDirectionFlat.IsNormalizable()) {
              lookDirectionFlat.Normalize();
            }
            newPlayerToPoint.SetY(0.f);
            if (newPlayerToPoint.IsNormalizable()) {
              newPlayerToPoint.Normalize();
              const float cosAngle =
                  CMath::Clamp(-1.f, CVector3f::Dot(lookDirectionFlat, newPlayerToPoint), 1.f);
              const double lookToPointAngle = acos(double(cosAngle));
              if (lookToPointAngle > double(0.001f)) {
                float deltaAngle = gpTweakPlayer->GetGrappleLookCenterSpeed() * dt;
                if (lookToPointAngle >= double(deltaAngle)) {
                  CVector3f sideDirection(-lookDirectionFlat.GetZ(), 0.f, lookDirectionFlat.GetX());
                  if (sideDirection.IsNormalizable()) {
                    sideDirection.Normalize();
                  }
                  if (CVector3f::Dot(newPlayerToPoint, sideDirection) >= 0.f) {
                    deltaAngle = -deltaAngle;
                  }
                  RotateToOR(mgr,
                             CQuaternion::AxisAngle(CUnitVector3f(0.f, 1.f, 0.f), CRelAngle::FromRadians(deltaAngle)),
                             dt);
                } else if (__builtin_fabs(lookToPointAngle - 3.141592653589793) > double(0.001f)) {
                  RotateToOR(mgr, CQuaternion::ShortestRotationArc(lookDirectionFlat, newPlayerToPoint), dt);
                }
              } else {
                SetAngularVelocityWR(mgr, CAxisAngle::ZeroRotation());
                SetTorqueWR(mgr, CAxisAngle::ZeroRotation());
              }
            }
          }
        } else {
          mGrappleState = kGS_Swinging;
          mGrappleSwingTimer = 0.25f * gpTweakPlayer->GetGrappleSwingPeriod();
          mGrappleJumpTimeout = 0.f;
        }
      }
      break;
    }
    case kGS_Swinging: {
      float turnAngleSpeed = gpTweakPlayer->GetMaxGrappleTurnSpeed() *
                             (gpTweakPlayer->GetInvertGrappleTurn() ? -0.017453292f : 0.017453292f);
      const CVector3f pointToPlayer = playerPosition - pointPosition;
      const float heightFactor = CMath::Clamp(-1.f, __builtin_fabsf(pointToPlayer.GetY() / pointToPlayer.Magnitude()), 1.f);
      bool enableTurn = false;
      if (!point->GetGrappleParameters().GetLockSwingTurn()) {
        if (GetAnalogInput(mgr, input, NControlCommands::kC_GrappleTurnLeft) > 0.05f) {
          enableTurn = true;
          turnAngleSpeed *= -GetAnalogInput(mgr, input, NControlCommands::kC_GrappleTurnLeft);
        }
        if (GetAnalogInput(mgr, input, NControlCommands::kC_GrappleTurnRight) > 0.05f) {
          enableTurn = true;
          turnAngleSpeed *= GetAnalogInput(mgr, input, NControlCommands::kC_GrappleTurnRight);
        }
      } else if (mAligningGrappleSwingTurn) {
        enableTurn = true;
      }
      mGrappleSwingTimer += dt;
      if (mGrappleSwingTimer > gpTweakPlayer->GetGrappleSwingPeriod()) {
        mGrappleSwingTimer -= gpTweakPlayer->GetGrappleSwingPeriod();
      }
      CVector3f swingAxis = mGrappleSwingAxis;
      if (mGrappleSwingTimer < 0.5f * gpTweakPlayer->GetGrappleSwingPeriod()) {
        swingAxis = -swingAxis;
      }
      const float swingCos = CMath::Clamp(
          -1.f, cosf(mGrappleSwingTimer / gpTweakPlayer->GetGrappleSwingPeriod() * 6.2831855f + 1.5707964f), 1.f);
      const float pullSpeed = gpTweakPlayer->GetGrapplePullSpeedMin() * __builtin_fabsf(swingCos);
      CVector3f pullVector = CVector3f::Cross(pointToPlayer.AsNormalized(), swingAxis) * pullSpeed;
      const float lengthError = pointToPlayer.Magnitude() - gpTweakPlayer->GetGrappleSwingLength();
      const float lengthScale = CMath::Clamp(-1.f, lengthError / gpTweakPlayer->GetGrappleSwingLength(), 1.f);
      pullVector = pullVector - pointToPlayer * lengthScale * 32.f * heightFactor;
      const CVector3f backupVelocity = GetVelocityWR(mgr);
      SetVelocityWR(mgr, pullVector);
      const CTransform4f backupTransform = GetTransform();
      const CMotionStateMP1 motion = PredictMotion(mgr, dt);
      if (ValidateFPPosition(GetTranslation() + motion.GetTranslation(), mgr)) {
        if (enableTurn) {
          CQuaternion turnRotation = CQuaternion::YawRotation(CRelAngle::FromRadians(turnAngleSpeed * dt));
          if (point->GetGrappleParameters().GetLockSwingTurn() && mAligningGrappleSwingTurn) {
            CVector3f playerDirection = GetTransform().GetColumn(2);
            CVector3f pointDirection = point->GetTransform().GetColumn(2).AsNormalized();
            float projection =
                CMath::Clamp(-1.f, CVector3f::Dot(playerDirection.AsNormalized(), pointDirection), 1.f);
            if (__builtin_fabsf(projection) == 1.f) {
              mAligningGrappleSwingTurn = false;
            }
            if (projection < 0.f) {
              projection = -projection;
              pointDirection = -pointDirection;
            }
            const float turnAngle = float(acos(double(projection)));
            playerDirection.SetY(0.f);
            turnRotation =
                CQuaternion::LookAt(CUnitVector3f(playerDirection.AsNormalized()), CUnitVector3f(pointDirection),
                                    CRelAngle::FromRadians(turnAngle * dt));
          }
          if (pointToPlayer.MagSquared() > 0.2f * 0.2f) {
            const CVector3f pointAtPlayerHeight(pointPosition.GetX(), playerPosition.GetY(), pointPosition.GetZ());
            const CVector3f pointToPlayerFlat = playerPosition - pointAtPlayerHeight;
            const CVector3f playerToGrapplePlane =
                pointAtPlayerHeight + turnRotation.Transform(pointToPlayerFlat) - playerPosition;
            if (playerToGrapplePlane.IsNormalizable()) {
              pullVector = playerToGrapplePlane * (1.f / dt) + pullVector;
            }
          }
          const CVector3f backupSwingAxis = mGrappleSwingAxis;
          mGrappleSwingAxis = turnRotation.Transform(mGrappleSwingAxis);
          mGrappleSwingAxis.Normalize();
          const CVector3f swingForward(mGrappleSwingAxis.GetZ(), 0.f, -mGrappleSwingAxis.GetX());
          SetTransform(CTransform4f::FromColumns(-mGrappleSwingAxis, CVector3f::skUpVector, swingForward,
                                                 GetTranslation()));
          SetVelocityWR(mgr, pullVector);
          if (!ValidateFPPosition(GetTranslation(), mgr)) {
            mGrappleSwingAxis = backupSwingAxis;
            SetTransform(backupTransform);
            SetVelocityWR(mgr, backupVelocity);
          }
        }
      } else {
        BreakGrapple(kOB_InvalidateTarget, mgr);
      }
      break;
    }
    default:
      break;
    }
  }
  SetAngularVelocityOR(mgr, CAxisAngle(CVector3f(0.f, GetAngularVelocityOR(mgr).GetY() * 0.9f, 0.f)));
}

void CPlayerMP1::UpdateGrappleArmTransform(const CVector3f& offset, CStateManager& mgr, float dt) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CTransform4f armXf = GetTransform();
  const CVector3f armPosition = GetTransform().Rotate(offset) + GetTranslation();
  armXf.SetTranslation(armPosition);
  if (mMorphBallState != kMS_Unmorphed) {
    mGun->GrappleArm().SetTransform(armXf);
  } else if (!mGun->GrappleArm().IsArmMoving()) {
    CVector3f lookDirection = GetTransform().GetColumn(2);
    CVector3f armToTarget = mGun->GrappleArm().GetTransform().GetColumn(2);
    if (lookDirection.IsNormalizable()) {
      lookDirection.Normalize();
      if (mGrappleState != kGS_None) {
        if (const CActorMP1* target = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOrbitTargetId))) {
          armToTarget = target->GetTranslation() - armPosition;
          CVector3f armToTargetFlat = armToTarget;
          armToTargetFlat.SetY(0.f);
          if (armToTarget.IsNormalizable()) {
            armToTarget.Normalize();
          }
          if (armToTargetFlat.IsNormalizable() && mGrappleState != kGS_Firing) {
            const CQuaternion adjustment =
                CQuaternion::LookAt(CUnitVector3f(armToTargetFlat.AsNormalized()), CUnitVector3f(lookDirection),
                                    CRelAngle::FromRadians(6.2831855f));
            armToTarget = adjustment.Transform(armToTarget);
            if (mGrappleSwingTimer >= 0.25f * gpTweakPlayer->GetGrappleSwingPeriod() &&
                mGrappleSwingTimer < 0.75f * gpTweakPlayer->GetGrappleSwingPeriod()) {
              armToTarget = mGun->GrappleArm().GetTransform().GetColumn(2);
            }
          }
        }
      }
      CTransform4f xf =
          CTransform4f::LookAt(CVector3f::skZeroVector, armToTarget, CVector3f::skUpVector, 1.9073486e-06f);
      xf.SetTranslation(armPosition);
      mGun->GrappleArm().SetTransform(xf);
    }
  }
}
