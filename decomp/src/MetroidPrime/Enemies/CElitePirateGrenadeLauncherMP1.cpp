#include "MetroidPrime/Enemies/CElitePirateGrenadeLauncherMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CBouncyGrenadeMP1GOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "libm.h"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const CMaterialListMP1 skLauncherMaterial(kMT_Character, kMT_Solid, kMT_CollisionActor);

const int CElitePirateGrenadeLauncherMP1::skStateToLocoTypeLookup[2] = {0, 3};
const float CElitePirateGrenadeLauncherMP1::skGrenadeLaunchThreshold = 0.7853982f;
const float CElitePirateGrenadeLauncherMP1::skGrenadeLauncherDamageHitTime = 0.5f;
const float CElitePirateGrenadeLauncherMP1::skAimClampWeight = 0.5f;
const float CElitePirateGrenadeLauncherMP1::skOOLaunchNumSamples = 0.1f;
const float CElitePirateGrenadeLauncherMP1::skDamageHitTime = 0.33f;
const char* const CElitePirateGrenadeLauncherMP1::skpGrenadeLCTR = "grenade_LCTR";
const char* const CElitePirateGrenadeLauncherMP1::skpLockOnTargetLCTR = "lockon_target_LCTR";

static inline rstl::optional_object< TLockedToken< CGenDescription > >
GetShootParticle(CObjectId id, const CEntityGOC& entity) {
  if (id == gkInvalidAssetId) {
    return rstl::optional_object< TLockedToken< CGenDescription > >();
  }
  return NParticleUtilsMP1::build_gen_description(id, entity.GetAreaAssetId());
}

static inline float Limit(float v, float limit) {
  return CMath::FastMin(CMath::FastMax(-limit, v), limit);
}

CElitePirateGrenadeLauncherMP1::CElitePirateGrenadeLauncherMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
    const CModelDataMP1& model, const CAABox& bounds, const CHealthInfoMP1& healthInfo,
    const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& params,
    TUniqueId parentId, const CEPGrenadeLauncherDataMP1& data, float explodePlayerDistance)
: CPhysicsActorMP1(info, xf, model, skLauncherMaterial, bounds, SMoverData(1000.f), params, 0.3f,
                   0.1f)
, mStarted(0)
, mHealthInfo(healthInfo)
, mVulnerability(vulnerability)
, mParentId(parentId)
, mData(data)
, mRadius(model.GetScale().GetX())
, mShotTimer(-1.f)
, mShotColor(1.f, 1.f, 1.f, 1.f)
, mGrenadeActorParams(params)
, mParticleGenDesc(GetShootParticle(data.GetShootParticleGenDescId(), *GetOwnerGOC()->EntityGOC()))
, mYaw(0.f)
, mYawVelocity(0.f)
, mPitch(0.f)
, mPitchVelocity(0.f)
, mThermalMag(params.GetThermalHeat())
, mDamageTimer(0.f)
, mDamageColor(gpTweakGuiColors->x898_)
, mDamageAddColor(0.f, 0.f, 0.f, 1.f)
, mExplodePlayerDistance(explodePlayerDistance)
, mLaunchGrenade(false)
, mVisible(true)
, mFollowPlayer(true)
, mAimAnim(-1)
, mAimX(-1)
, mAimY(-1)
, mCanTrackPlayer(true) {
  mGrenadeActorParams =
      mGrenadeActorParams.Scannable(CScannableParametersMP1(CObjectId::Invalid()));
  if (HasAnimation()) {
    AnimationData()->SetIsAnimating(true);
  }
  for (int i = 0; i < 4; ++i) {
    const CPASAnimParmData parms(pas::kAS_AdditiveAim, CPASAnimParm::FromEnum(i));
    mAnimIds[i] = GetAnimationData()->FindBestPASAnimation(parms, Area()->Random(), -1).second;
  }
  Set_x1a8_29(true);
}

void CElitePirateGrenadeLauncherMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    AddMaterial(kMT_ScanPassthrough, mgr);
  } else {
    RemoveMaterial(kMT_ScanPassthrough, mgr);
  }
  if (mLaunchGrenade) {
    LaunchGrenadeProjectile(mgr);
    mLaunchGrenade = false;
  }
  UpdateCollisionPrimitive();
  UpdateGrenadeLauncherDamageTime(dt);
  UpdateGunTracking(dt, mgr);
  UpdateHitDamageTime(dt);
  const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
  MoveToOR(mgr, deltas.mPosDelta, dt);
  RotateToOR(mgr, deltas.mRotDelta, dt);
  CPatternedMP1* const parent = TCastToPtr< CPatternedMP1 >(logic.ObjectById(mParentId));
  if (parent == nullptr || !parent->IsAlive() || HealthInfo(mgr)->GetHP() <= 0.f) {
    logic.DeliverScriptMsg(parent, GetUniqueId(), kSM_Damage);
    StartExplosionEffect(mgr);
    logic.DeleteObjectRequest(GetUniqueId());
  }
}

void CElitePirateGrenadeLauncherMP1::LaunchGrenadeProjectile(CStateManager& mgr) {
  if (!HasAnimation()) {
    return;
  }
  const CPASAnimParmData parms(pas::kAS_AdditiveFlinch);
  const TWeightedAnimation anim = GetAnimationData()->FindBestPASAnimation(parms, Area()->Random(), -1);
  if (!(anim.first > 0.f)) {
    return;
  }

  AnimationData()->AddAdditiveAnimation(anim.second, 1.f, false, true);
  const CTransform4f locator = GetLocatorTransform(rstl::string_l(skpGrenadeLCTR));
  const CVector3f origin =
      GetTransform().GetTranslation() + GetTransform().Rotate(locator.GetTranslation());
  float angle = mData.GetLaunchParms().GetAngleMin();
  float speed = mData.GetLaunchParms().GetVelocityMin();
  const CVector3f target = PredictTargetPosition(mgr);
  ComputeLaunchSpeedAndAngle(target, origin, mData.GetLaunchParms(), angle, speed);
  CVector3f distance = target - origin;
  distance.SetY(0.f);
  const CVector3f forward = GetTransform().GetColumn(2);
  CVector3f direction = distance.IsNormalizable() ? distance.AsNormalized() : forward;
  if (CVector3f::GetAngleDiff(forward, direction) > skGrenadeLaunchThreshold) {
    direction = CVector3f::Slerp(forward, direction, CRelAngle::FromRadians(skGrenadeLaunchThreshold));
  }
  const CVector3f look = CVector3f::Slerp(direction, CVector3f::skUpVector, CRelAngle::FromRadians(angle));
  const CTransform4f xf =
      CTransform4f::LookAt(origin, origin + look, CVector3f::skUpVector, 1.9073486e-06f);
  const CModelLightingDataMP1 lighting = CModelLightingDataMP1::FromParams(mGrenadeActorParams);
  CBouncyGrenadeMP1GOC::CreateBouncyGrenade(
      true, mgr, GetAreaId(), xf,
      CModelDataMP1(*GetOwnerGOC(),
                    CStaticResMPT(mData.GetGrenadeModelId(), GetModelData()->GetScale3f()), lighting),
      mGrenadeActorParams, mParentId, speed, mData.GetGrenadeData(), mExplodePlayerDistance);
}

void CElitePirateGrenadeLauncherMP1::UpdateCollisionPrimitive() {
  const CTransform4f locator =
      GetTransform().GetRotation() * GetLocatorTransform(rstl::string_l(skpLockOnTargetLCTR));
  SetPrimitiveOffset(CVector3f::ByElementMultiply(locator.GetTranslation(), GetScale()));
}

void CElitePirateGrenadeLauncherMP1::UpdateGrenadeLauncherDamageTime(float dt) {
  if (mShotTimer > 0.f) {
    mShotTimer = CMath::FastMax(0.f, mShotTimer - dt);
    mShotColor =
        CColor4f::Lerp(CColor4f(1.f, 1.f, 1.f, 1.f), CColor4f(1.f, 0.f, 0.f, 1.f), mShotTimer);
  }
}

void CElitePirateGrenadeLauncherMP1::UpdateGunTracking(float dt, CStateManager& mgr) {
  if (HasAnimation() && mStarted == 1 && mFollowPlayer) {
    float yaw = 0.f;
    float pitch = 0.f;
    if (mCanTrackPlayer) {
      CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
      target.SetY(GetTransform().GetTranslation().GetY());
      const CTransform4f& xf = GetTransform();
      const CVector3f local = xf.TransposeRotate(target - xf.GetTranslation());
      if (local.IsNormalizable()) {
        yaw = atan2f(local.GetX(), local.GetZ());
        pitch = atan2f(local.GetY(),
                       CMath::SqrtF(local.GetZ() * local.GetZ() + local.GetX() * local.GetX()));
      } else {
        yaw = mYaw;
        pitch = mPitch;
      }
    }

    const float maxAngle = 0.7853982f;
    const float maxSpeed = 3.f;
    const float maxAcceleration = 10.f;
    const float toWeight = 0.63661975f;
    yaw = Limit(yaw, maxAngle) * toWeight;
    const float yawSpeed = Limit(((yaw - mYaw) * 0.25f) / dt, maxSpeed);
    const float yawVelocity =
        mYawVelocity + Limit((yawSpeed - mYawVelocity) / dt, maxAcceleration) * dt;
    pitch = Limit(pitch, maxAngle) * toWeight;
    const float pitchSpeed = Limit(((pitch - mPitch) * 0.25f) / dt, maxSpeed);
    const float pitchAcceleration = Limit((pitchSpeed - mPitchVelocity) / dt, maxAcceleration);
    mYawVelocity = yawVelocity;
    mPitchVelocity = mPitchVelocity + pitchAcceleration * dt;
    const float nextYaw = Limit(mYaw + mYawVelocity * dt, skAimClampWeight);
    const float nextPitch = Limit(mPitch + mPitchVelocity * dt, skAimClampWeight);

    if (!CanUseGrids()) {
      CAnimDataMP1* const animData = AnimationData();
      if (nextYaw != mYaw) {
        if (__builtin_fabsf(mYaw) > 0.f && nextYaw * mYaw <= 0.f) {
          animData->DelAdditiveAnimation(mAnimIds[mYaw < 0.f ? 0 : 1]);
        }
        const float weight = __builtin_fabsf(nextYaw);
        if (weight > 0.f) {
          const int anim = mAnimIds[nextYaw < 0.f ? 0 : 1];
          if (animData->IsAdditiveAnimationActive(anim)) {
            animData->SetAdditiveAnimationWeight(anim, weight);
          } else {
            animData->AddAdditiveAnimation(anim, weight, true, false);
          }
        }
      }
      if (nextPitch != mPitch) {
        if (__builtin_fabsf(mPitch) > 0.f && nextPitch * mPitch <= 0.f) {
          animData->DelAdditiveAnimation(mAnimIds[mPitch > 0.f ? 2 : 3]);
        }
        const float weight = __builtin_fabsf(nextPitch);
        if (weight > 0.f) {
          const int anim = mAnimIds[nextPitch > 0.f ? 2 : 3];
          if (animData->IsAdditiveAnimationActive(anim)) {
            animData->SetAdditiveAnimationWeight(anim, weight);
          } else {
            animData->AddAdditiveAnimation(anim, weight, true, false);
          }
        }
      }
    } else if (CChar* const chr = Character()) {
      chr->SetReal32Value(mAimX, nextYaw);
      chr->SetReal32Value(mAimY, nextPitch);
    }
    mYaw = nextYaw;
    mPitch = nextPitch;
  } else if (!CanUseGrids()) {
    CAnimDataMP1* const animData = AnimationData();
    if (mYaw != 0.f) {
      animData->DelAdditiveAnimation(mAnimIds[mYaw < 0.f ? 0 : 1]);
      mYaw = 0.f;
    }
    if (mPitch != 0.f) {
      animData->DelAdditiveAnimation(mAnimIds[mPitch > 0.f ? 2 : 3]);
      mPitch = 0.f;
    }
  } else {
    mYaw = 0.f;
    mPitch = 0.f;
    if (CChar* const chr = Character()) {
      chr->SetReal32Value(mAimX, mYaw);
      chr->SetReal32Value(mAimY, mPitch);
    }
  }
}

void CElitePirateGrenadeLauncherMP1::UpdateHitDamageTime(float dt) {
  if (mDamageTimer > 0.f) {
    mDamageTimer = CMath::FastMax(0.f, mDamageTimer - dt);
    mDamageAddColor =
        CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), mDamageColor,
                       CMath::FastMin(CMath::FastMax(0.f, mDamageTimer / skDamageHitTime), 1.f));
    SetThermalHeat(mThermalMag + mDamageTimer * 5.f);
  } else {
    SetThermalHeat(mThermalMag);
  }
}

void CElitePirateGrenadeLauncherMP1::StartExplosionEffect(CStateManager& mgr) {
  if (!mParticleGenDesc.valid()) {
    return;
  }
  const CTransform4f xf = GetTransform();
  const TUniqueId id = CExplosionMP1GOC::CreateExplosionGameObject(
      mgr, *mParticleGenDesc, *GetOwnerGOC()->EntityGOC()->GetArea(),
      rstl::string_l("Grenade Launcher Explode Fx"), xf, 0, GetModelData()->GetScale(),
      skWhite);
  if (id != kInvalidUniqueId) {
    NMP1AudioUtils::CSfxManager::SfxStart(CObjectId(mData.GetShootSfxId()), *GetOwnerGOC(), 0x7f,
                                          0x40, false, 0x7f, false, 0);
  }
}

void* CElitePirateGrenadeLauncherMP1::TypesMatch(int type) const {
  if (type == kTI_CElitePirateGrenadeLauncherMP1) {
    return const_cast< CElitePirateGrenadeLauncherMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

void CElitePirateGrenadeLauncherMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                                     CStateManager& mgr) {
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Start:
    if (mParentId == sender && mStarted != 1) {
      mStarted = 1;
      UpdateLauncherAnimation(Area()->Random());
      if (CanUseGrids()) {
        if (CChar* const chr = Character()) {
          chr->PlayAnimation(CAnimPlaybackParms(mAimAnim, true));
        }
      }
    }
    break;
  case kSM_Stop:
    if (mParentId == sender && mStarted != 0) {
      mStarted = 0;
      UpdateLauncherAnimation(Area()->Random());
      if (CanUseGrids()) {
        if (CChar* const chr = Character()) {
          chr->StopAnim(CAnimStopParms(mAimAnim, CAnimStopParms::kS_1));
        }
      }
    }
    break;
  case kSM_Action:
    if (mParentId == sender && mStarted == 1) {
      mLaunchGrenade = true;
    }
    break;
  case kSM_Registered: {
    const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableSphere >(
        GetOwnerGOC()->GetUniqueId(),
        NGamePhysicsUtilsMP1::TranslateMP1Material(skLauncherMaterial),
        CSphere(CVector3f(0.f, 0.f, 0.f), mRadius), CCollidableSphere::kTB_Unknown0);
    SetCollisionObject(mgr, object);
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(CMaterialListMP1(kMT_CollisionActor, kMT_NoStaticCollision));
    SetMaterialFilter(mgr, filter);
    if (CChar* const chr = Character()) {
      if (mAimAnim == -1) {
        const rstl::optional_object< int > anim =
            chr->GetInfo()->GetAnimIdByNameHash(string_hashed_case_l("Aim").GetHash());
        if (anim.valid()) {
          mAimAnim = *anim;
        }
      }
      if (mAimX == -1) {
        mAimX = chr->GetNodeIdByName(string_hashed_case_l("Aim.X"), NAnim::EAttrSpace(3));
      }
      if (mAimY == -1) {
        mAimY = chr->GetNodeIdByName(string_hashed_case_l("Aim.Y"), NAnim::EAttrSpace(3));
      }
    }
    UpdateLauncherAnimation(Area()->Random());
    break;
  }
  case kSM_Damage:
    mDamageTimer = skDamageHitTime;
    break;
  default:
    break;
  }
}

void CElitePirateGrenadeLauncherMP1::UpdateLauncherAnimation(CRandom16& random) {
  if (HasAnimation() && uint(mStarted) < 2) {
    const CPASAnimParmData parms(pas::kAS_Locomotion, CPASAnimParm::FromEnum(0),
                                 CPASAnimParm::FromEnum(skStateToLocoTypeLookup[mStarted]));
    const TWeightedAnimation anim = GetAnimationData()->FindBestPASAnimation(parms, random, -1);
    if (anim.first > 0.f) {
      AnimationData()->SetAnimation(
          CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_Yes, false));
    }
  }
}

bool CElitePirateGrenadeLauncherMP1::CanUseGrids() const {
  return mAimAnim != -1 && mAimX != -1 && mAimY != -1;
}

void CElitePirateGrenadeLauncherMP1::Render(const CStateManager& mgr) const {
  if (mVisible) {
    CPhysicsActorMP1::Render(mgr);
  }
}

void CElitePirateGrenadeLauncherMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (mDamageAddColor.GetAlpha() == 1.f) {
    SetModelFlags(CModelFlagsMPT::ColorAdd(mDamageAddColor)
                      .WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown14)));
  } else {
    CColor4f color = mDamageAddColor;
    if (__builtin_fabsf(color.GetRed()) < 1e-05f && __builtin_fabsf(color.GetGreen()) < 1e-05f &&
        __builtin_fabsf(color.GetBlue()) < 1e-05f) {
      color = CColor4f(1.f, 1.f, 1.f, mDamageAddColor.GetAlpha());
    }
    SetModelFlags(CModelFlagsMPT::AlphaBlended(color)
                      .DepthCompareUpdate(true, true)
                      .SetWriteZBufferBeforeRender(true, false));
  }
  CPhysicsActorMP1::PreRender(mgr, planes);
}

void CElitePirateGrenadeLauncherMP1::AddToRenderer(const CFrustumPlanes& planes,
                                                   const CStateManager& mgr) const {
  CPhysicsActorMP1::AddToRenderer(planes, mgr);
}

void CElitePirateGrenadeLauncherMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (const CGameProjectileMP1* const projectile = TCastToPtr< CGameProjectileMP1 >(other)) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (projectile->GetOwnerId() == logic.GetPlayer()->GetUniqueId()) {
      if (GetDamageVulnerability()->WeaponHurts(CWeaponModeMP1(projectile->GetType()),
                                                CDamageVulnerabilityMP1::kRD_No)) {
        mShotTimer = skGrenadeLauncherDamageHitTime;
        if (CEntityMP1* const parent = logic.ObjectById(mParentId)) {
          logic.DeliverScriptMsg(parent, GetUniqueId(), kSM_Touched);
        }
      }
    }
  }
}

rstl::optional_object< CAABox > CElitePirateGrenadeLauncherMP1::GetTouchBounds() const {
  const CCollidableObject& object = *GetCollisionPrimitive();
  return object.GetTransformedAABox(GetPrimitiveTransform());
}

CVector3f CElitePirateGrenadeLauncherMP1::PredictTargetPosition(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f aim = logic.GetPlayer()->GetAimPosition(mgr, 1.f);
  if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    aim += CVector3f(0.f, logic.GetPlayer()->GetEyeHeight() * -0.5f, -0.f);
  }
  return aim;
}

void CElitePirateGrenadeLauncherMP1::ComputeLaunchSpeedAndAngle(
    const CVector3f& target, const CVector3f& origin, const CEPGrenadeLaunchParmsMP1& parms,
    float& angleOut, float& velocityOut) {
  float angle = parms.GetAngleMin();
  float velocity = parms.GetVelocityMin();
  float bestError = 3.4028235e+38f;
  const float height = target.GetY() - origin.GetY();
  const CVector2f horizontal(target.GetX() - origin.GetX(), target.GetZ() - origin.GetZ());
  const float distance = horizontal.Magnitude();
  const float minSpeedSq = parms.GetVelocityMin() * parms.GetVelocityMin();
  const float maxSpeedSq = parms.GetVelocityMax() * parms.GetVelocityMax();
  const float range = (parms.GetAngleMax() - parms.GetAngleMin()) * skOOLaunchNumSamples;
  const float step = range > 0.01f ? range : 0.01f;
  for (float candidate = parms.GetAngleMin(); candidate <= parms.GetAngleMax(); candidate += step) {
    const float cosine = CMath::FastCosR(candidate);
    const float sine = CMath::FastSinR(candidate);
    const float divisor = distance * (cosine * sine) - height * (cosine * cosine);
    if (divisor > 1.1920929e-07f) {
      const float speedSq = (distance * (distance * (kGravityAccel * 0.5f))) / divisor;
      if (speedSq >= minSpeedSq && speedSq <= maxSpeedSq) {
        velocity = CMath::SqrtF(speedSq);
        angle = candidate;
        break;
      }
      const float error = speedSq > maxSpeedSq ? speedSq - maxSpeedSq : minSpeedSq - speedSq;
      if (error < bestError) {
        velocity = CMath::SqrtF(speedSq);
        bestError = error;
        angle = candidate;
      }
    }
  }
  angleOut = angle;
  velocityOut = velocity;
}
