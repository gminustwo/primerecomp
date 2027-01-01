#include "MetroidPrime/Weapons/CWaveBusterMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

const CColor4f CWaveBusterMP1::skESInnerColor(1.f, 121 * (1.f / 255.f), 168 * (1.f / 255.f), 1.f);
const CColor4f CWaveBusterMP1::skESOuterColor(1.f, 63 * (1.f / 255.f), 1.f, 127 * (1.f / 255.f));
static const CDataEnumValue skRumble(0x24ca719d);
static const CColor4f skSwooshColors[] = {
    CColor4f(1.f, 1.f, 1.f, 1.f), CColor4f(1.f, 0.f, 1.f, 1.f), CColor4f(0.f, 0.f, 1.f, 1.f),
    CColor4f(0.f, 1.f, 0.f, 1.f)};
static rstl::reserved_vector< CVector3f, 216 > sSpiral;

static const CGuid skSwoosh1LengthVariable("44874012-58ff-4f3e-b6d3-99b34c1c0ba4");
static const CGuid skSwoosh2LengthVariable("bd478bca-850e-4813-8d44-44499a014c13");

CWaveBusterMP1::CWaveBusterMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                               const TToken< CWeaponDescription >& desc, CGameArea& area, EWeaponType type,
                               const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                               const CDamageInfoMP1& damage, TUniqueId owner, TUniqueId homingTarget,
                               uint attribs)
: CGameProjectileMP1(mgr, info, desc, area, rstl::string_l("WaveBuster"), type, xf, excludeMaterial, damage,
                     owner, homingTarget, attribs, false, CVector3f(1.f, 1.f, 1.f),
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                     CObjectId::Invalid(), false, 1.f, false)
, mOriginalXf(xf)
, mBezierB(0.f, 0.f, 0.f)
, mBezierC(0.f, 0.f, 0.f)
, mPreviousBezierC(0.f, 0.f, 0.f)
, mHomingTargetPoint(0.f, 0.f, 0.f)
, mTargetPoint(mOriginalXf.GetTranslation() + 25.f * mOriginalXf.GetColumn(2).AsNormalized())
, mSwoosh1Desc(NParticleUtilsMP1::build_swoosh_description_by_name("BusterSwoosh1"))
, mSwoosh2Desc(NParticleUtilsMP1::build_swoosh_description_by_name("BusterSwoosh2"))
, mSparksDesc(NParticleUtilsMP1::build_gen_description_by_name("BusterSparks"))
, mImpactDesc(static_cast< CGenDescription* >(nullptr))
, mSwoosh1(NParticleUtilsMP1::swoosh_build(mSwoosh1Desc, area.GetSceneProxy(),
                                           NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mSwoosh2(NParticleUtilsMP1::swoosh_build(mSwoosh2Desc, area.GetSceneProxy(),
                                           NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mSparks(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), mSparksDesc, NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mZapSound(TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, NMP1AudioSounds::SFXsam_a_wavcozap_00_oneshot, CObjectId::Invalid()))
, mRandom(99)
, mZappedId(kInvalidUniqueId)
, mSwoosh1Length(0)
, mSwoosh2Length(0)
, mSpiralOffset(6.2831855f)
, x50c_(0.5f)
, mBezierBlend(0.5f)
, mSourceAngleRate(0.f)
, mSourceAngleTimer(0.f)
, mSourceAngle(0.f)
, mSourceRadius(0.f)
, mSourceRadiusRate(0.f)
, mSourceRadiusTimer(0.f)
, mTargetAngleRate(0.f)
, mTargetAngleTimer(0.f)
, mTargetAngle(0.f)
, mInnerSwooshColorT(0.f)
, mInnerSwooshColorIdx(0)
, mFiring(true)
, mSeeking(true)
, mTrackingTarget(false)
, mCollided(false)
, mCollidedWithWorld(true) {
  mSwoosh1->HACK_PreGenerate(mSwoosh1->GetNodeCount());
  mSwoosh2->HACK_PreGenerate(mSwoosh2->GetNodeCount());
  if (gpResourceFactory->GetResourceIdByName("BusterImpact") != nullptr) {
    mImpactDesc = NParticleUtilsMP1::build_gen_description_by_name("BusterImpact");
    mImpact.reset(NParticleUtilsMP1::elementgen_build(
        area.GetSceneProxy(), TLockedToken< CGenDescription >(mImpactDesc),
        NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)));
    mImpact->SetParticleEmission(true, CParticleGen::kR_Yes);
  }
  if (const CParticleVariablesDescription* variables = mSwoosh1->mParticleVariables.GetDescription()) {
    mSwoosh1Length = variables->GetReal32Handle(skSwoosh1LengthVariable);
  }
  if (const CParticleVariablesDescription* variables = mSwoosh2->mParticleVariables.GetDescription()) {
    mSwoosh2Length = variables->GetReal32Handle(skSwoosh2LengthVariable);
  }
}

CWaveBusterMP1::~CWaveBusterMP1() {}

void CWaveBusterMP1::Touch(CActorMP1& actor, CStateManager& mgr) { CActorMP1::Touch(actor, mgr); }

void CWaveBusterMP1::SetNewTarget(TUniqueId id, CStateManager& mgr) {
  SetHomingTargetId(id);
  if (id != kInvalidUniqueId) {
    mTrackingTarget = true;
    mBezierBlend = 0.f;
    if (mZapSound.valid() && mZappedId != id) {
      NAudioManager::SSoundParameters parms;
      parms.mRoutingMode = NAudioManager::kRM_Unknown4;
      parms.mAreaAssetId = GetArea()->GetAssetId();
      parms.mOwnerId = 0;
      parms.mTransform = GetTransform();
      (**mZapSound)->Play(parms);
    }
  } else {
    mTrackingTarget = false;
  }
  mZappedId = id;
}

float CWaveBusterMP1::GetViewAngleToTarget(CVector3f& direction, const CActorMP1& actor) const {
  direction = actor.GetTranslation() - mOriginalXf.GetTranslation();
  if (direction.IsNormalizable()) {
    direction.Normalize();
  } else {
    direction = GetTransform().GetColumn(2);
  }
  return CVector2f::GetAngleDiff(CVector2f(mOriginalXf.GetColumn(2).GetX(), mOriginalXf.GetColumn(2).GetZ()),
                                 CVector2f(direction.GetX(), direction.GetZ()));
}

bool CWaveBusterMP1::UpdateBeamFrame(CStateManager& mgr, float dt) {
  CVector3f direction(0.f, 0.f, 1.f);
  float viewAngle = 0.f;
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mHomingTargetId))) {
    if (actor->GetHealthInfo(mgr) != nullptr && actor->GetHealthInfo(mgr)->GetHP() > 0.f) {
      const CVector3f delta = actor->GetTranslation() - mOriginalXf.GetTranslation();
      if (delta.MagSquared() > 10000.f) {
        return true;
      }
      viewAngle = GetViewAngleToTarget(direction, *actor);
    }
  }
  mSourceAngleTimer -= dt;
  if (mSourceAngleTimer <= 0.f) {
    const float angle = Area()->Random().RangeF(0.f, 6.2831855f);
    const float duration = Area()->Random().RangeF(0.05f, 0.25f);
    mSourceAngleRate = (1.f / duration) * (angle - mSourceAngle);
    mSourceAngleTimer = duration;
  }
  mSourceRadiusTimer -= dt;
  if (mSourceRadiusTimer <= 0.f) {
    const float radius = Area()->Random().RangeF(0.f, 0.5f);
    const float duration = Area()->Random().RangeF(0.1f, 0.5f);
    mSourceRadiusRate = (1.f / duration) * (radius - mSourceRadius);
    mSourceRadiusTimer = duration;
  }
  mTargetAngleTimer -= dt;
  if (mTargetAngleTimer <= 0.f) {
    const float angle = Area()->Random().RangeF(0.f, 6.2831855f);
    const float duration = Area()->Random().RangeF(0.05f, 0.25f);
    mTargetAngleRate = (1.f / duration) * (angle - mSourceAngle);
    mTargetAngleTimer = duration;
  }
  mSourceAngle += mSourceAngleRate * dt;
  mSourceRadius += mSourceRadiusRate * dt;
  mTargetAngle += mTargetAngleRate * dt;
  CVector3f sourceNode = GetSourceNodePosition();
  sourceNode.SetY(sourceNode.GetY() * ((mHomingTargetId != kInvalidUniqueId ? 1.25f : 1.f) - mSourceRadius * mSourceRadius));
  mBezierB = mOriginalXf * CTransform4f::RotateZ(CRelAngle::FromRadians(mSourceAngle)) * sourceNode;
  return viewAngle > 1.5707964f;
}

CVector3f CWaveBusterMP1::GetSourceNodePosition() const { return CVector3f(0.f, 0.7f, 0.7f); }

void CWaveBusterMP1::UpdateTargetDamage(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mHomingTargetId))) {
    if ((actor->GetHealthInfo(mgr) != nullptr && actor->GetHealthInfo(mgr)->GetHP() > 0.f) ||
        TCastToPtr< CWallCrawlerSwarmMP1 >(actor) != nullptr) {
      if (actor->GetMaterialList().HasMaterial(kMT_Target)) {
        mPreviousPos = GetTranslation();
        mHomingTargetPoint = actor->GetAimPosition(mgr, 0.f);
        SetTranslation(mHomingTargetPoint);
        logic.ApplyDamage(mgr, GetUniqueId(), mHomingTargetId, GetOwnerId(),
                          GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(),
                          NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
                          true);
        return;
      }
    } else if (CEnergyProjectileMP1* projectile = TCastToPtr< CEnergyProjectileMP1 >(*actor)) {
      mPreviousPos = GetTranslation();
      mHomingTargetPoint = projectile->GetTranslation();
      SetTranslation(mHomingTargetPoint);
      if (projectile->GetHitProjectileOwner() != GetOwnerId()) {
        projectile->SetHitProjectileOwner(GetOwnerId());
        if (projectile->Explode(projectile->GetTranslation(), GetTransform().GetColumn(2),
                                kWCR_OtherProjectile, mgr, *GetDamageVulnerability(), GetUniqueId())) {
          mHomingTargetId = logic.GetPlayer()->GetOrbitTargetId();
        }
      }
      return;
    }
  }
  SetTransform(CTransform4f::LookAt(GetTranslation(),
                                    mTargetPoint + 0.001f * mOriginalXf.GetColumn(2).AsNormalized(),
                                    CVector3f::skUpVector, 1.9073486e-06f));
  mHomingTargetId = kInvalidUniqueId;
  x50c_ = 0.f;
  mBezierBlend = 0.f;
  mPreviousPos = GetTranslation();
}

CRayCastResultMP1 CWaveBusterMP1::SeekTarget(TUniqueId& id, float dt, CStateManager& mgr) {
  const CVector3f delta = GetTranslation() - mPreviousPos;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TEntityList nearList;
  logic.BuildNearList(
      nearList, GetProjectileBounds(),
      CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player)), this);
  const CRayCastResultMP1 result =
      RayCollisionCheckWithWorld(id, mPreviousPos, GetTranslation(), delta.Magnitude(), nearList, mgr);
  if (result.IsValid()) {
    mSeeking = false;
    if (id != kInvalidUniqueId && id == mHomingTargetId) {
      mTrackingTarget = true;
      if (mZapSound.valid()) {
        NAudioManager::SSoundParameters parms;
        parms.mRoutingMode = NAudioManager::kRM_Unknown4;
        parms.mOwnerId = id.GetRaw();
        parms.mTransform = CTransform4f::Translate(result.GetPoint());
        (**mZapSound)->Play(parms);
      }
      mZappedId = id;
    } else {
      mHomingTargetId = kInvalidUniqueId;
    }
  } else {
    UpdateProjectileMovement(dt, mgr);
  }
  return result;
}

void CWaveBusterMP1::UpdateTargetSeek(float dt, CStateManager& mgr) {
  TUniqueId id = kInvalidUniqueId;
  SeekTarget(id, dt, mgr);
  if (mHomingTargetId != kInvalidUniqueId) {
    if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mHomingTargetId))) {
      CVector3f direction(0.f, 0.f, 1.f);
      if (!actor->GetMaterialList().HasMaterial(kMT_Target) ||
          GetViewAngleToTarget(direction, *actor) > 1.5707964f) {
        mHomingTargetId = kInvalidUniqueId;
        mTrackingTarget = false;
      } else if (mTrackingTarget) {
        mSeeking = false;
      }
    }
  } else if (!mTrackingTarget) {
    const CVector3f delta = GetTranslation() - mOriginalXf.GetTranslation();
    if (delta.MagSquared() > 625.f) {
      mSeeking = false;
    }
  }
}

void CWaveBusterMP1::Think(float dt, CStateManager& mgr) {
  CWeaponMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (GetAreaId() != logic.GetCurrentAreaId()) {
    logic.SetEntityAreaId(*this, logic.GetCurrentAreaId());
  }
  mCollided = false;
  mCollidedWithWorld = false;
  float beamDistance = 25.f;
  const CVector3f origin = mOriginalXf.GetTranslation();
  const CVector3f forward = mOriginalXf.GetColumn(2).AsNormalized();
  if (!mSeeking && !mTrackingTarget) {
    TUniqueId id = kInvalidUniqueId;
    const CRayCastResultMP1 result = CollideWithWorld(id, origin, forward, mgr, dt);
    if (result.IsValid() && result.GetTime() < 25.f) {
      beamDistance = result.GetTime();
      if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(id))) {
        actor->Touch(*this, mgr);
        logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetOwnerId(),
                          GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(), GetTransform().GetColumn(2),
                          rstl::optional_object< CVector3f >(), true);
      } else {
        mCollidedWithWorld = true;
      }
      mCollided = true;
      if (mImpact.get() != nullptr) {
        const CVector3f normal = result.GetPlane().GetNormal();
        CVector3f right = CVector3f::Cross(normal, forward).AsNormalizedOrZero();
        if (right == CVector3f::skZeroVector) {
          right = CVector3f::Cross(mOriginalXf.GetColumn(0), normal).AsNormalizedOrZero();
        }
        const CVector3f up = CVector3f::Cross(right, normal).AsNormalizedOrZero();
        const CTransform4f xf = CTransform4f::FromColumns(right, normal, up, result.GetPoint());
        mImpact->SetExternalTranslation(result.GetPoint());
        mImpact->SetExternalRotation(CQuaternion::FromMatrix(xf));
      }
    }
  }
  if (mImpact.get() != nullptr) {
    mImpact->EnableSystem(mCollided);
  }
  if (mHomingTargetId != kInvalidUniqueId && mTrackingTarget) {
    UpdateTargetDamage(dt, mgr);
  } else {
    beamDistance = CMath::FastFSel(beamDistance - 1.f, beamDistance, 1.f);
    mTargetPoint = origin + beamDistance * forward;
    if (mSeeking) {
      UpdateTargetSeek(dt, mgr);
    } else {
      const float x = Area()->Random().RangeF(-1.f, 1.f);
      const float y = Area()->Random().RangeF(-1.f, 1.f);
      mPreviousPos = GetTranslation();
      mTargetPoint += 0.f * CVector3f(x, y, 0.f); // it doesn't shake
      SetTranslation(mTargetPoint);
    }
  }
  if (UpdateBeamFrame(mgr, dt)) {
    ResetBeam(mgr, true);
  }
  const CVector3f target =
      mHomingTargetId != kInvalidUniqueId && mTrackingTarget
          ? GetTransform() * CTransform4f::RotateZ(CRelAngle::FromRadians(mTargetAngle)) * GetTargetNodePosition()
          : GetTranslation() + GetTargetNodePosition().GetY() * GetTransform().GetColumn(2).AsNormalized();
  if (mBezierBlend < 0.5f && mHomingTargetId != kInvalidUniqueId) {
    mBezierC = CVector3f::Lerp(mPreviousBezierC, target, mBezierBlend / 0.5f);
    mBezierBlend += 0.125f * dt;
  } else {
    mPreviousBezierC = mBezierC;
    mBezierC = target;
    mBezierBlend = 0.5f;
  }
  mInnerSwooshColorT += 20.f * dt;
  if (mInnerSwooshColorT > 1.f) {
    ++mInnerSwooshColorIdx;
    if (mInnerSwooshColorIdx > 2) {
      mInnerSwooshColorIdx = 0;
    }
    mInnerSwooshColorT = 0.f;
  }
  if (mImpact.get() != nullptr) {
    mImpact->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mGeometry.get() == nullptr) {
    mGeometry.reset(CStreamedGeometrySceneNodeProxy::Build(
        GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), "CWaveBusterMP1_StreamedGeoProxy", GetTransform(),
        true, CStreamedGeometrySceneNodeProxy::kDS_Sort1));
  }
}

CRayCastResultMP1 CWaveBusterMP1::CollideWithWorld(TUniqueId& id, const CVector3f& pos, const CVector3f& dir,
                                                   CStateManager& mgr, float dt) {
  const CRayCastResultMP1 staticResult = GameLogicMP1(mgr).RayStaticIntersection(pos, dir, 25.f, mCollisionFilter);
  CRayCastResultMP1 physicsResult;
  CRayCastResultMP1 actorResult = physicsResult;
  const float length = staticResult.IsValid() ? staticResult.GetTime() : 25.f;
  TUniqueId physicsId = kInvalidUniqueId;
  TUniqueId actorId = kInvalidUniqueId;
  CollideWithObject(mgr, physicsId, actorId, pos, dir, length, physicsResult, actorResult);
  if (physicsResult.IsValid()) {
    if (IsNearest(actorId, physicsId, physicsResult, actorResult, staticResult, dt, mgr)) {
      id = physicsId;
      return physicsResult;
    }
  } else if (actorResult.IsValid() &&
             IsNearest(physicsId, kInvalidUniqueId, actorResult, physicsResult, staticResult, dt, mgr)) {
    id = actorId;
    return actorResult;
  }
  return staticResult;
}

void CWaveBusterMP1::ResetBeam(CStateManager& mgr, bool deactivate) {
  if (mFiring) {
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skRumble, 1.f);
  }
  if (deactivate) {
    SetActive(false);
    mFiring = false;
    mSparks->SetParticleEmission(false, CParticleGen::kR_Yes);
    mSpiralOffset = 6.2831855f;
  } else {
    mSparks->SetParticleEmission(false, CParticleGen::kR_Yes);
    mFiring = false;
  }
  if (mImpact.get() != nullptr) {
    mImpact->EnableSystem(false);
  }
}

CVector3f CWaveBusterMP1::GetTargetNodePosition() const { return CVector3f(0.f, -1.5f, -3.f); }

void CWaveBusterMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  if (GetActive()) {
    mOriginalXf = xf;
    mSpiralOffset -= 60.f * dt;
    if (mSpiralOffset < 0.f) {
      mSpiralOffset = 6.2831855f;
    }
    Projectile().SetVelocity(CVector3f(-0.f, 0.f, mSeeking ? 1.6f : 0.f));
    UpdateSwooshesAndSparks(dt);
  }
}

void CWaveBusterMP1::UpdateSwooshesAndSparks(float dt) {
  const CTransform4f rotation = mOriginalXf.GetRotation().AsOrthonormalized();
  const CQuaternion orientation = CQuaternion::FromMatrix(rotation);
  const CVector3f origin = mOriginalXf.GetTranslation();
  mSparks->SetParticleEmission(true, CParticleGen::kR_Yes);
  const CColor4f color = CColor4f::Lerp(skSwooshColors[mInnerSwooshColorIdx],
                                        skSwooshColors[mInnerSwooshColorIdx + 1], mInnerSwooshColorT);
  NParticleUtilsMP1::particlegen_set_orientation(*mSwoosh1, rotation);
  NParticleUtilsMP1::particlegen_set_orientation(*mSwoosh2, rotation);
  CParticleSwoosh& swoosh1 = *mSwoosh1;
  CParticleSwoosh& swoosh2 = *mSwoosh2;
  float t = 0.f;
  for (int i = 0; i < swoosh1.GetNodeCount(); ++i) {
    SSwooshData& node1 = swoosh1.GetNode(i);
    SSwooshData& node2 = swoosh2.GetNode(i);
    const CVector3f point = CMath::GetBezierPoint(GetTranslation(), mBezierC, mBezierB, origin, t);
    node1.mTranslation = point;
    node2.mTranslation = point;
    node1.mOrientation = orientation;
    node2.mOrientation = orientation;
    node2.mColor = CColor4f16::FromColor4f(color);
    NParticleUtilsMP1::elementgen_set_translation(*mSparks, point);
    NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mSparks, 1);
    t += 0.04f;
  }
  mSparks->SetParticleEmission(false, CParticleGen::kR_Yes);
  const float length = (GetTranslation() - origin).Magnitude();
  mSwoosh1->mParticleVariables.BindReal32(mSwoosh1Length, length);
  mSwoosh2->mParticleVariables.BindReal32(mSwoosh2Length, length);
  mSwoosh1->HACK_FullUpdateForPreGenerated(dt);
  mSwoosh2->HACK_FullUpdateForPreGenerated(dt);
  mSparks->Update(dt, NParticle::TUpdateFlags(1));
}

void CWaveBusterMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  EnsureRendered(mgr, mOriginalXf.GetTranslation(), GetSortingBounds(mgr));
}

void CWaveBusterMP1::Render(const CStateManager& mgr) const {
  RenderSwooshes(mgr);
  RenderElectricSpiral(mgr);
  CGameRenderCommandState& commands = *GameLogicMP1(mgr).RenderCommandState();
  if (mImpact.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, commands, *mImpact, 1.f);
  }
  CWeaponMP1::Render(mgr);
}

void CWaveBusterMP1::RenderSwooshes(const CStateManager& mgr) const {
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSwoosh1, 1.f);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSwoosh2, 1.f);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mSparks, 1.f);
}

// The spiral as a line, which gets fainter near its start. Not static: our compiler would leave out the count, always 216.
inline void DrawLineList(CStreamedGeometrySceneNodeProxy& geometry, const CTransform4f& xf, const CColor4f& color,
                         int count, float width) {
  const CVector2f uv(0.f, 0.f);
  const int points = sSpiral.size() > count ? count : sSpiral.size();
  geometry.BeginDrawRequest(EPrimitive(2), points, kCM_None, SBlendModeState(kBM_Alpha),
                            SDepthModeState(kDM_TestAndWrite), xf, rstl::optional_object< CToken >());
  geometry.SetLineWidth(width);
  for (int i = 0; i < points; ++i) {
    const float fade = sSpiral[i].GetZ() * FastReciprocalF(1.f);
    geometry.AddVertex(sSpiral[i], uv,
                       CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(),
                                color.GetAlpha() * CMath::Clamp(0.f, fade, 1.f)));
  }
  geometry.EndDrawRequest();
}

void CWaveBusterMP1::RenderElectricSpiral(const CStateManager& mgr) const {
  const CTransform4f inverse = mOriginalXf.GetInverse();
  const CVector3f a = inverse * mOriginalXf.GetTranslation();
  const CVector3f b = inverse * mBezierB;
  const CVector3f c = inverse * mBezierC;
  const CVector3f d = inverse * GetTranslation();
  sSpiral.clear();
  const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  const CColor4f coreColor = CColor4f::ScaleRGB(skESInnerColor, 6.f * exposure);
  const CColor4f color = CColor4f::ScaleRGB(skESOuterColor, 1.5f * exposure);
  float radius = 0.f;
  CVector3f previous = a;
  for (float t = 0.16f; t <= 1.f; t += 0.16f) {
    const CVector3f point = CMath::GetBezierPoint(a, b, c, d, t);
    float angle = 0.f;
    for (int i = 0; i < 36; ++i) {
      const float randX = mRandom.RangeF(-0.041667f, 0.041667f);
      const float randY = mRandom.RangeF(-0.041667f, 0.041667f);
      const float x = radius * CMath::FastCosR(angle + mSpiralOffset) + randX;
      const float y = radius * CMath::FastSinR(angle + mSpiralOffset) + randY;
      sSpiral.push_back(CVector3f::Lerp(previous, point, angle / 6.2831855f) + CVector3f(x, y, 0.f));
      angle += 0.17453294f;
    }
    radius = 0.25f;
    previous = point;
  }
  if (mGeometry.get() != nullptr) {
    DrawLineList(*mGeometry, mOriginalXf, coreColor, 216, 0.5f);
    DrawLineList(*mGeometry, mOriginalXf, color, 216, 3.f);
  }
}

void CWaveBusterMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skRumble, 1.f);
    SetThermalFlags(kTF_Hot);
    mBezierB = mOriginalXf.GetTranslation();
    mBezierC = GetTranslation();
    mPreviousBezierC = mBezierC;
    break;
  case kSM_Deleted:
    if (mFiring) {
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skRumble, 1.f);
    }
    mGeometry.reset();
    break;
  default:
    break;
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CWaveBusterMP1::CollideWithObject(const CStateManager& mgr, TUniqueId& physicsId, TUniqueId& actorId,
                                       const CVector3f& pos, const CVector3f& dir, float length,
                                       CRayCastResultMP1& physicsResult, CRayCastResultMP1& actorResult) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TEntityList nearList;
  logic.BuildNearList(
      nearList,
      CAABox(CVector3f(-0.5f, -0.5f, 0.f), CVector3f(0.5f, 0.5f, 25.f)).GetTransformedAABox(mOriginalXf),
      CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player)), this);
  const float maxLength = length > 0.f ? length : 100000.f;
  float physicsLength = maxLength;
  float actorLength = maxLength;
  bool hitDoor = false; // what is half a meter behind a door still counts
  for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    if (const CPhysicsActorMP1* physics = TCastToConstPtr< CPhysicsActorMP1 >(logic.GetObjectById(*it))) {
      float distance = hitDoor ? physicsLength + 0.5f : physicsLength;
      CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
      CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
      const CUnitVector3f direction = static_cast< const CUnitVector3f& >(dir);
      const CFixedLengthRay ray(pos, direction, distance);
      const NCollisionRayCast::ERayResult hit =
          physics->GetCollisionPrimitive()->RayCast(physics->GetPrimitiveTransform(), ray, mCollisionFilter,
                                                    NCollisionRayCast::kBT_Unknown1, distance, normal, material);
      if (hit == NCollisionRayCast::kRR_Miss ||
          !(distance < physicsLength || (hitDoor && distance < physicsLength + 0.5f))) {
        continue;
      }
      const bool isDoor = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(*it)) != nullptr;
      if (isDoor && !((hitDoor ? distance : distance + 0.5f) <= physicsLength)) {
        continue;
      }
      hitDoor = isDoor;
      const CVector3f point = pos + distance * dir;
      physicsResult = CRayCastResultMP1(distance, point, CPlane(normal, CVector3f::Dot(point, normal)),
                                        NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material));
      physicsId = physics->GetUniqueId();
      physicsLength = distance;
    } else {
      const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(*it));
      const bool isSwarm = TCastToConstPtr< CWallCrawlerSwarmMP1 >(actor) != nullptr;
      if (actor == nullptr || isSwarm) {
        continue;
      }
      const rstl::optional_object< CAABox > bounds = actor->GetTouchBounds();
      if (!bounds.valid()) {
        continue;
      }
      const CCollidableAABoxMP1 box(*bounds, actor->GetMaterialList());
      const CRayCastResultMP1 result = box.CastRay(pos, dir, actorLength, GetFilter(), CTransform4f::skIdentity);
      if (result.IsValid() && result.GetTime() < actorLength) {
        actorResult = result;
        actorId = actor->GetUniqueId();
        actorLength = result.GetTime();
      }
    }
  }
}

bool CWaveBusterMP1::IsNearest(const TUniqueId& otherId, const TUniqueId& id, const CRayCastResultMP1& result,
                               const CRayCastResultMP1& otherResult, const CRayCastResultMP1& staticResult, float dt,
                               CStateManager& mgr) {
  if (staticResult.IsValid() && !(result.GetTime() <= staticResult.GetTime())) {
    return false;
  }
  if (otherResult.IsValid()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(id)) != nullptr) {
      if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(otherId))) {
        actor->Touch(*this, mgr);
        logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetOwnerId(),
                          GetCurrentDamageInfo().MakeScaledForTime(dt), GetFilter(), GetTransform().GetColumn(2),
                          rstl::optional_object< CVector3f >(), true);
      }
    }
  }
  return true;
}

rstl::optional_object< CAABox > CWaveBusterMP1::GetTouchBounds() const {
  if (mCollidedWithWorld || (!mTrackingTarget && !mCollided)) {
    return rstl::optional_object< CAABox >();
  }
  return GetProjectileBounds();
}
