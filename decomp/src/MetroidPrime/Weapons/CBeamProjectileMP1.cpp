#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

CBeamProjectileMP1::CBeamProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                                       const TToken< CWeaponDescription >& desc, CGameArea& area,
                                       const rstl::string& name, EWeaponType type,
                                       const CTransform4f& xf, int maxLength, float beamRadius,
                                       float travelSpeed, EMaterialTypesMP1 excludeMaterial,
                                       const CDamageInfoMP1& damage, TUniqueId owner, uint attribs,
                                       bool growingBeam)
: CGameProjectileMP1(mgr, info, desc, area, name, type, xf, excludeMaterial, damage, owner,
                     kInvalidUniqueId, attribs, false, CVector3f(1.f, 1.f, 1.f),
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                     CObjectId::Invalid(), false, 1.f, false)
, mIntMaxLength(maxLength < 0 ? -maxLength : maxLength)
, mMaxLength(mIntMaxLength)
, mInvMaxLength(1.f / mMaxLength)
, mBeamRadius(beamRadius)
, mDamageType(kDT_None)
, mCollisionActorId(kInvalidUniqueId)
, mIntBeamLength(growingBeam ? 0.f : mMaxLength)
, mBeamLength(mMaxLength)
, mTravelSpeed(travelSpeed)
, mCollisionNormal(CVector3f::skUpVector)
, mCollisionPoint(CVector3f::skZeroVector)
, mXf(CTransform4f::skIdentity)
, mBeamBounds(CAABox::skInvertedBox)
, mBeamWorldBounds(CAABox::skInvertedBox)
, x498_(10, CVector3f::skZeroVector)
, mPointCache(8, CVector3f::skZeroVector)
, mGrowingBeam(growingBeam)
, mEnableTouchDamage(false) {}

void* CBeamProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CBeamProjectileMP1) {
    return const_cast< CBeamProjectileMP1* >(this);
  }
  return CGameProjectileMP1::TypesMatch(type);
}

rstl::optional_object< CAABox > CBeamProjectileMP1::GetTouchBounds() const {
  if (!GetActive() || !mEnableTouchDamage) {
    return rstl::optional_object< CAABox >();
  }
  const CVector3f pos = GetTranslation();
  return CAABox(pos - CVector3f(0.1f, 0.1f, 0.1f), pos + CVector3f(0.1f, 0.1f, 0.1f));
}

void CBeamProjectileMP1::CalculateRenderBounds() {
  SetRenderBounds(mBeamBounds.GetTransformedAABox(mXf));
}

void CBeamProjectileMP1::Touch(CActorMP1&, CStateManager&) {}

void CBeamProjectileMP1::ResetBeam(CStateManager&, bool) {
  if (mGrowingBeam) {
    mIntBeamLength = 0.f;
  }
}

void CBeamProjectileMP1::SetCollisionResultData(EDamageType type, const CRayCastResultMP1& result,
                                                TUniqueId id) {
  mDamageType = type;
  mBeamLength = result.GetTime();
  mCollisionPoint = result.GetPoint();
  mCollisionNormal = result.GetPlane().GetNormal();
  mCollisionActorId = type == kDT_Actor ? id : kInvalidUniqueId;
  SetTranslation(result.GetPoint());
}

CActorMP1* CBeamProjectileMP1::SweepSphereForNewActor(CStateManager& mgr, const CVector3f& start,
                                                      const CVector3f& end, const TUniqueId& hitId,
                                                      const SSphereCastData& data) {
  float distance = mIntBeamLength;
  CCollisionInfoList list;
  if (NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), CSphere(start, data.mRadius),
                                           data.mFilter, CUnitVector3f(end - start), distance,
                                           list)) {
    const CCollisionImpact& impact = list.GetImpact(0);
    const TUniqueId id = impact.GetFirst().GetScriptObjectId() != kInvalidUniqueId
                             ? impact.GetFirst().GetScriptObjectId()
                             : impact.GetSecond().GetScriptObjectId();
    if (hitId != id) {
      return TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(id));
    }
  }
  return nullptr;
}

void CBeamProjectileMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  SetTransform(xf.GetRotation());
  if (mGrowingBeam) {
    mIntBeamLength += mTravelSpeed * dt;
    if (mIntBeamLength > mMaxLength) {
      mIntBeamLength = mMaxLength;
    }
  }
  mBeamLength = mIntBeamLength;
  mDamageType = kDT_None;
  const CVector3f origin = xf.GetTranslation();
  const CVector3f beamEnd = origin + mIntBeamLength * xf.GetColumn(2).AsNormalized();
  mPreviousPos = origin;
  SetTranslation(beamEnd);

  mBeamBounds = CAABox(CVector3f(-mBeamRadius, -mBeamRadius, 0.f),
                       CVector3f(mBeamRadius, mBeamRadius, mBeamLength));
  mBeamWorldBounds = CAABox(CVector3f(-mBeamRadius, -mBeamRadius, 0.f),
                            CVector3f(mBeamRadius, mBeamRadius, mIntBeamLength))
                         .GetTransformedAABox(xf);

  TUniqueId collideId = kInvalidUniqueId;
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  TEntityList nearList;
  gameLogic.BuildNearList(
      nearList, mBeamWorldBounds,
      CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough)), this);

  const CRayCastResultMP1 result =
      RayCollisionCheckWithWorld(collideId, origin, beamEnd, mIntBeamLength, nearList, mgr);
  CActorMP1* actor = TCastToPtr< CActorMP1 >(gameLogic.ObjectById(collideId));
  if (mEnableTouchDamage && mSphereCastData.valid()) {
    if (CActorMP1* newActor =
            SweepSphereForNewActor(mgr, origin, beamEnd, collideId, *mSphereCastData)) {
      collideId = newActor->GetUniqueId();
      mPendingDamagee = collideId;
      actor = newActor;
    }
    mSphereCastData.clear();
  }

  if (actor) {
    SetCollisionResultData(kDT_Actor, result, collideId);
    if (mEnableTouchDamage) {
      ApplyDamageToActors(mgr, GetCurrentDamageInfo().MakeScaledForTime(dt));
    }
  } else if (result.IsValid()) {
    SetCollisionResultData(kDT_World, result, kInvalidUniqueId);
    if (mEnableTouchDamage) {
      gameLogic.ApplyDamageToWorld(mgr, GetOwnerId(), *this, result.GetPoint(),
                                   GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter());
    }
  } else {
    mCollisionPoint = xf * CVector3f(mBeamRadius, mBeamRadius, mBeamLength);
    SetTranslation(mCollisionPoint);
  }
  mXf = xf;
}

CVector3f CBeamProjectileMP1::RS14_GetClosestPositionToTarget(const CVector3f& target) const {
  const CVector3f origin = mXf.GetTranslation();
  const CVector3f direction = mXf.GetColumn(2);
  const float along = CVector3f::Dot(direction, target - origin);
  return origin + direction * CMath::FastMax(0.f, CMath::FastMin(along, mBeamLength));
}

CVector3f CBeamProjectileMP1::RS14_GetClosestPositionToCamera(const CStateManager& mgr) const {
  return RS14_GetClosestPositionToTarget(
      GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTranslation());
}

CVector3f CBeamProjectileMP1::RS14_GetPercentagePositionFromOrigin(float percentage) const {
  return CVector3f::Lerp(mXf.GetTranslation(), mCollisionPoint, CMath::Clamp(0.f, percentage, 1.f));
}
