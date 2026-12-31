#include "MetroidPrime/Enemies/CDroneMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorFlareMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Components/CDroneLaserMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CMaterialVariableDriverMP1GOC.hpp"
#include "MetroidPrime/Components/CVisorFlareMP1RuntimeGOC.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CDroneLaserMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptVisorFlareMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

const float CDroneMP1::skThermalFlashRampUpTime = 0.25f;
const float CDroneMP1::skThermalFlashRampDownTime = 2.f;
const float CDroneMP1::skThermalFlashTime = 0.5f;
const float CDroneMP1::skHoverPitchBend = 0.f;
const float CDroneMP1::skMovePitchBend = 0.333333f;
const float CDroneMP1::skDodgePitchBend = 1.f;
const float CDroneMP1::skKnockBackPitchBend = 1.f;
const float CDroneMP1::skPitchAdjustTime = 0.15f;
const float CDroneMP1::skWaterRippleDistance = 6.f;
const float CDroneMP1::skRippleWaitTime = 0.1f;
const float CDroneMP1::skSplashSize = 0.2f;
const float CDroneMP1::skHitProb = 0.2f;

const char* const CDroneMP1::skBeaconName = "Beacon_LCTR";
const char* const CDroneMP1::skRightGunLocator = "R_GUN_TOP_LCTR";
const char* const CDroneMP1::skLeftGunLocator = "L_GUN_TOP_LCTR";

static const CMaterialFilterMP1 skNearFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough));
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));
static const CIncludeExcludeCollisionFilterMP1
    skFloorFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_AIBlock)));
static const CIncludeExcludeCollisionFilterMP1 skRayFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough)));
static const CIncludeExcludeCollisionFilterMP1
    skWaterFilter(CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Trigger),
                                                         CMaterialListMP1(kMT_Character)));

CDroneMP1::CDroneMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
                     const CTransform4f& xf, const CModelDataMP1& mData,
                     const CPatternedInfoMP1& pInfo, const CActorParametersMP1& aParms,
                     CPatternedMP1::EMovementType moveType, CPatternedMP1::EColliderType collider,
                     CBodyStateInfoMP1::EBodyType bodyType, const CDamageInfoMP1& dInfo1,
                     CObjectId aId1, const CDamageInfoMP1& dInfo2, float f1, CObjectId aId2,
                     rstl::vector< CVisorFlareMP1::CFlareDefMP1 > flares, float f2, float f3,
                     float f4, float f5, float f6, float f7, float f8, float f9, float f10,
                     float f11, float f12, float f13, float f14, float f15, float f16, float f17,
                     float f18, float f19, float f20, CObjectId crscId, float f21, float f22,
                     float f23, float f24, CObjectId p40, bool b1, CObjectId p42, CObjectId p43,
                     CObjectId p44, CObjectId p45, CObjectId p46,
                     rstl::single_ptr< CParticleGen >&& p47)
: CPatternedMP1(kPA_Drone, flavor, info, xf, mData, pInfo, moveType, collider, bodyType, aParms,
                flavor == kFT_Zero ? CKnockBackMgrMP1::kCS_Medium : CKnockBackMgrMP1::kCS_Large)
, mLaserParticlesId(aId1)
, mCollisionResponse(
      gpResourceStore->GetObj(CObjectTag(CCollisionResponseData::ResType(), crscId,
                                         GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr)))
, x818_(p47.release())
, mVisorFlareId(kInvalidUniqueId)
, mFlares(flares)
, mPrevDodgeDir(pas::kSD_Left)
, mDamageInfo(dInfo1)
, mLaserDamageInfo(dInfo2)
, x89c_(0.f)
, x8a0_(0.f)
, x8a4_(0.f)
, x8a8_(0.f)
, x8ac_(0.f)
, x8b0_(0.f)
, x8b4_(0.f)
, x8b8_(f23)
, mShieldTime(0.f)
, mTurnSpeed(f1)
, x8c4_(f2)
, x8c8_(f3)
, x8cc_(f4)
, x8d0_(f5)
, x8d4_(f11)
, x8d8_(0.f)
, x8dc_(f6)
, x8e0_(f7)
, x8e4_(f8)
, x8e8_(f9)
, x8ec_(f10)
, x8f0_(f12)
, x8f4_(f20)
, x8f8_(0.f)
, x8fc_(0.f)
, x900_(0.f)
, x904_(0.f)
, x908_(0.f)
, x90c_(0.f)
, x910_(f13)
, x914_(f14)
, x918_(0.f)
, x91c_(f15)
, x920_(f16)
, x924_(f17)
, x928_(f18)
, x92c_(f19)
, x930_(f21)
, x934_(f22)
, x938_(f24)
, x93c_(0.f)
, x940_(0.f)
, x944_(CVector3f::skZeroVector)
, x950_(CVector3f::skZeroVector)
, mTeamMgr(kInvalidUniqueId)
, mColSphere(NEW CCollidableSphere(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      CSphere(CVector3f(-0.f, 1.8f, 0.f), 1.1f), CCollidableSphere::kTB_Unknown0))
, mPathFind(nullptr, b1 ? 4 : 3, pInfo.GetPathfindingIndex(), 1.f, 2.4f)
, xa88_(CAxisAngle::ZeroRotation())
, xa94_(CVector3f::skZeroVector)
, mLightPos(0.f, 0.f, 0.f)
, xaac_(0.f)
, xab0_(0.f)
, xab4_(0.f)
, xab8_(0.f)
, mTouchRadius(pInfo.GetHalfExtent())
, xac0_(0)
, mLaserSfx(p40)
, xad4_(p42)
, xae4_(p43)
, xaf4_(p44)
, xb04_(p45)
, xb14_(p46)
, mLaserSfxHandle()
, mLaserIds(2, kInvalidUniqueId)
, mLasersStart(2, CVector3f::skZeroVector)
, mLasersEnd(2, CVector3f::skZeroVector)
, mLasersTime(2, 0.f)
, mActiveLasers(2, false)
, mShieldModel(NEW CModelDataMP1(*GetOwnerGOC(), CStaticResMPT(aId2, CScale3f(1.f, 1.f, 1.f)),
                                 CModelLightingDataMP1::FromParams(aParms)))
, xb88_(0)
, xb8a_0_(0)
, xb8a_3_(0)
, mWaveHit(false)
, xb8a_7_(false)
, xb8a_8_(false)
, xb8a_9_(false)
, xb8a_10_(false)
, mCodeTrigger(false)
, mVisible(false)
, mAttackOver(false)
, xb8a_14_(false)
, xb8a_15_(b1)
, xb8a_16_(false)
, xb90_(kInvalidUniqueId)
, xb94_(mMinAttackRange)
, xb98_(mMinAttackRange * 0.65f)
, xb9c_(0.5f) {
  KnockBackCtrl().SetEnableShock(true);
  KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_Hurled, false);
  KnockBackCtrl().SetLocomotionDuringElectrocution(true);
  EnableDualRenderMode();
  SetDrawShadow(mFlavor != kFT_One);
  mPathFind.SetAllowOffMeshPathEndpointsForFliers(pInfo.AllowsOffMeshPathEndpoints());
}

CDroneMP1::~CDroneMP1() {}

void* CDroneMP1::TypesMatch(int type) const {
  if (type == kTI_CDroneMP1) {
    return const_cast< CDroneMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CDroneMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
    SetLightEnabled(mgr, true);
    SquadAdd(mgr);
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    for (int i = 0; i < mLaserIds.size(); ++i) {
      if (mLaserIds[i] != kInvalidUniqueId) {
        GameLogicMP1(mgr).DeleteObjectRequest(mLaserIds[i]);
        mLaserIds[i] = kInvalidUniqueId;
      }
    }
    mFlares.clear();
    SquadRemove(mgr);
    GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
    if (mVisorFlareId != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mVisorFlareId);
      mVisorFlareId = kInvalidUniqueId;
    }
    if (mLaserSfxHandle.IsValid()) {
      mLaserSfxHandle.Stop();
      mLaserSfxHandle.SetNull();
    }
    mShieldModel.reset();
    break;
  case kSM_Registered: {
    BodyCtrl()->Activate(mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    BodyCtrl()->BodyStateInfo().SetMaximumPitch(0.f);
    x8a0_ = 0.f;
    KnockBackCtrl().SetEnableFreeze(false);
    AddMaterial(kMT_AIJoint, mgr);
    break;
  }
  case kSM_Alert:
    mCodeTrigger = true;
    break;
  case kSM_InitializedInArea: {
    UpdateTouchBounds(mgr, mTouchRadius);
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      mPathFind.SetArea(area->GameLogicMP1()->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    if (mTeamMgr == kInvalidUniqueId) {
      mTeamMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
      if (GetActive()) {
        SquadAdd(mgr);
      }
    }
    x8d8_ = HealthInfo(mgr)->GetHP();
    mMoveScale = CVector3f(1.f, 1.f, 1.f) / GetModelData()->GetScale().GetX();
    if (xb8a_15_) {
      GetTrackedEmitterHandle().SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(),
                                                     xb8a_15_ ? 1.f : 0.f);
    }
    break;
  }
  case kSM_OnFloor:
    if (!xb8a_16_ && mWaveHit && !IsAlive()) {
      xb8a_16_ = true;
      MassiveFrozenDeath(mgr);
    }
    break;
  }
}

void CDroneMP1::SetLightEnabled(CStateManager& mgr, bool active) {
  if (x818_.get() != nullptr) {
    x818_->EnableSystemLights(active);
  }
}

void CDroneMP1::SetVisorFlareEnabled(CStateManager& mgr, bool active) {
  if (IsAlive()) {
    CScriptVisorFlareMP1* flare =
        TCastToPtr< CScriptVisorFlareMP1 >(GameLogicMP1(mgr).ObjectById(mVisorFlareId));
    if (flare == nullptr && active) {
      const CTransform4f xf(GetLctrTransform(rstl::string_l("Beacon_LCTR")));
      mVisorFlareId = CVisorFlareMP1RuntimeGOC::CreateVisorFlareGameObject(
          active, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), xf, CVisorFlareMP1::kBM_Additive,
          true, 0.1f, 1.f, 2.f, CVisorFlareMP1::EThermalMode(0), CVisorFlareMP1::ECombatMode(0),
          mFlares);
      flare = TCastToPtr< CScriptVisorFlareMP1 >(GameLogicMP1(mgr).ObjectById(mVisorFlareId));
    }
    GameLogicMP1(mgr).DeliverScriptMsg(flare, GetUniqueId(),
                                       active ? kSM_Activate : kSM_Deactivate);
  }
}

void CDroneMP1::UpdateVisorFlare(CStateManager& mgr) {
  CScriptVisorFlareMP1* flare =
      TCastToPtr< CScriptVisorFlareMP1 >(GameLogicMP1(mgr).ObjectById(mVisorFlareId));
  const CVector3f direction =
      (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized();
  SetVisorFlareEnabled(mgr, CVector3f::Dot(direction, GetTransform().GetColumn(2)) > 0.f);
  if (flare != nullptr) {
    const CTransform4f xf(GetLctrTransform(rstl::string_l("Beacon_LCTR")));
    flare->SetTranslation(xf.GetTranslation() + 0.1f * xf.GetColumn(2));
  }
}

void CDroneMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f xf(GetLctrTransform(node));
    FireProjectile(mgr, xf);
    handled = true;
    break;
  }
  case kUE_DamageOn:
    if (IsAlive() && xb8a_14_) {
      if (!mActiveLasers[0]) {
        SetLaserActive(mgr, 0, true);
        mActiveLasers[0] = true;
        SetVisorFlareEnabled(mgr, true);
      } else if (mFlavor == kFT_One && !mActiveLasers[1]) {
        SetLaserActive(mgr, 1, true);
        mActiveLasers[1] = true;
      }
    }
    handled = true;
    break;
  case kUE_DamageOff:
    if (mActiveLasers[0]) {
      SetLaserActive(mgr, 0, false);
      mActiveLasers[0] = false;
      SetVisorFlareEnabled(mgr, false);
    } else if (mFlavor == kFT_One && mActiveLasers[1]) {
      SetLaserActive(mgr, 1, false);
      mActiveLasers[1] = false;
    }
    handled = true;
    break;
  case kUE_FadeIn:
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    handled = true;
    break;
  case kUE_FadeOut:
    if (mFlavor == kFT_One) {
      mVisible = false;
    }
    handled = true;
    break;
  case kUE_Delete:
    if (mLaserSfxHandle.IsValid()) {
      mLaserSfxHandle.Stop();
      mLaserSfxHandle.SetNull();
    }
    StopTrackedEmitterSound();
    MassiveDeath(mgr, kPS_No);
    break;
  case kUE_EggLay:
  case kUE_SoundPlay:
  case kUE_EffectOn:
  case kUE_EffectOff: {
    CObjectId sound = CObjectId::Invalid();
    const char* why = "UNKNOWN";
    switch (type) {
    case kUE_EggLay:
      sound = xb8a_15_ ? xb14_ : xb04_;
      why = "kUEVT_EggLay";
      break;
    case kUE_SoundPlay:
      sound = xad4_;
      why = "kUEVT_SoundPlay";
      break;
    case kUE_EffectOn:
      sound = xae4_;
      why = "kUEVT_EffectOn";
      break;
    case kUE_EffectOff:
      sound = xaf4_;
      why = "kUEVT_EffectOff";
      break;
    default:
      break;
    }
    if (node.GetValue() == 1) {
      RequestPlayTrackedEmitterSound(mgr, sound, kTL_Yes, why);
    } else {
      RequestStopTrackedEmitterSound(mgr, sound, why);
    }
    handled = true;
    break;
  }
  default:
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CDroneMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  CPatternedMP1::Touch(actor, mgr);
  if (CWeaponMP1* weapon = TCastToPtr< CWeaponMP1 >(actor)) {
    if (IsAlive()) {
      mWaveHit = weapon->GetType() == kWT_Wave;
      if (mFlavor == kFT_One) {
        const CVector3f direction = weapon->GetTranslation() - GetTranslation();
        if (HitShield(direction)) {
          mShieldTime = 1.f;
        }
      }
    }
  }
}

void CDroneMP1::FireProjectile(CStateManager& mgr, const CTransform4f& xf) {
  const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  if (CVector3f::Dot((target - xf.GetTranslation()).AsNormalized(), xf.GetColumn(2)) > 0.8660254f) {
    CVector3f offset = CVector3f::skZeroVector;
    if (Area()->Random().Float() > 0.2f) {
      const CTransform4f lookAt(
          CTransform4f::LookAt(xf.GetTranslation(), target, CVector3f::skUpVector, 1.9073486e-06f));
      const CVector3f forward = lookAt.GetColumn(2);
      const CUnitVector3f axis(forward.GetX(), forward.GetY(), forward.GetZ()); // as it is, not normalized again
      const CQuaternion rotation = CQuaternion::AxisAngle(
          axis, CRelAngle::FromRadians(Area()->Random().RangeF(0.f, 3.1415927f)));
      offset = rotation.Transform(4.f * -lookAt.GetColumn(0));
    }
    const CTransform4f shot(CTransform4f::LookAt(xf.GetTranslation(), target + offset,
                                                 CVector3f::skUpVector, 1.9073486e-06f));
    LaunchProjectile(shot, mgr);
  } else {
    LaunchProjectile(xf, mgr);
  }
}

void CDroneMP1::LaunchProjectile(const CTransform4f& xf, CStateManager& mgr) const {
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  TUniqueId hitId = kInvalidUniqueId;
  GameLogicMP1(mgr).BuildNearList(nearList, xf.GetTranslation(), xf.GetColumn(2), 100000.f,
                                  skNearFilter, this);
  const CRayCastResultMP1 result = GameLogicMP1(mgr).RayWorldIntersection(
      hitId, xf.GetTranslation(), xf.GetColumn(2), 100000.f, skRayFilter, nearList);
  if (result.IsValid()) {
    if (hitId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), hitId, GetUniqueId(), mLaserDamageInfo,
                                    NStateManagerLogicDefaults::default_damage_filter(),
                                    NStateManagerLogicDefaults::default_knockback_dir(),
                                    rstl::optional_object< CVector3f >(), true);
    }
    GameLogicMP1(mgr).DoCollisionResponse(mgr, **mCollisionResponse, result, hitId,
                                          mLaserDamageInfo, true,
                                          (GetThermalFlags() & kTF_Hot) != 0);
  }
}

bool CDroneMP1::HitShield(const CVector3f& dir) const {
  if (mFlavor != kFT_One) {
    return false;
  }
  if (close_enough(x8b0_, 0.f)) {
    return false;
  }
  return CVector3f::Dot(GetLctrTransform(rstl::string_l("Shield_LCTR")).GetColumn(2),
                        dir.AsNormalized()) > 0.85f;
}

EWeaponCollisionResponseTypes
CDroneMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2, const CVector3f& dir,
                                    const CWeaponModeMP1& p4, int p5) const {
  EWeaponCollisionResponseTypes result = kWCR_Unknown37;
  if (mFlavor == kFT_One && HitShield(-dir)) {
    mShieldTime = 1.f;
    result = kWCR_Unknown101;
  }
  return result;
}

const CDamageVulnerabilityMP1* CDroneMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                                 const CVector3f& dir,
                                                                 const CDamageInfoMP1& p4) const {
  if (mFlavor == kFT_One && HitShield(-dir)) {
    mShieldTime = 1.f;
    return &CDamageVulnerabilityMP1::sImmuneRicochetVulnerability;
  }
  return CAiMP1::GetDamageVulnerability();
}

void CDroneMP1::Think(float dt, CStateManager& mgr) {
  mBreadCrumb.TryDropCrumb(*this);
  if (mFlavor == kFT_One) {
    if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
      mColor.SetAlpha(0.f);
    } else {
      mColor.SetAlpha(1.f);
      const float cloak =
          GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay
              ? 0.f
              : 1.f - CMath::FastMax(0.f, mDamageCooldownTimer / skDamageHitTime);
      if (CMaterialVariableDriverMP1GOC* driver = const_cast< CMaterialVariableDriverMP1GOC* >(
              CMaterialVariableDriverMP1GOC::CastToConstPtr(
                  mgr.GetObjectManager().GetComponentById(xb90_)))) {
        driver->CMaterialVariableDriverMP1GOC::ApplyFloat(mgr, cloak);
      }
    }
  }
  mEnableStateMachine = !GetBodyCtrl()->IsElectrocuting();
  if (GetBodyCtrl()->IsElectrocuting() && (mActiveLasers[0] || mActiveLasers[1])) {
    mActiveLasers[0] = false;
    mActiveLasers[1] = false;
    SetLaserActive(mgr, 0, false);
    SetLaserActive(mgr, 1, false);
    SetVisorFlareEnabled(mgr, false);
  }
  CPatternedMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  x89c_ -= dt;
  xb9c_ += dt;
  if (xab8_ >= 0.f) {
    xab8_ -= dt;
  }
  if (x8a4_ >= 0.f) {
    if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      x8a4_ -= 3.f * dt;
    } else {
      x8a4_ -= dt;
    }
  }
  if (x8f8_ >= 0.f) {
    x8f8_ -= dt;
  }
  if (x918_ >= 0.f) {
    x918_ -= dt;
  }
  if (mActiveLasers[0] || (mActiveLasers[1] && IsAlive())) {
    UpdateLaser(mgr, dt);
    UpdateVisorFlare(mgr);
  }
  if (xb8a_7_ && IsAlive()) {
    UpdateScanner(mgr, dt);
  }
  const float distance =
      (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared();
  if (xb8a_10_ && distance < x8e0_ * x8e0_) {
    GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
    const float intensity = CMath::FastMax(
        0.f, x8dc_ - GameLogicMP1(mgr).PlayerState()->StaticInterference().GetTotalInterference());
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), intensity, 0.2f);
  }
  if (!xb8a_10_ && distance < x8e8_ * x8e8_) {
    GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
    const float intensity = CMath::FastMax(
        0.f, x8e4_ - GameLogicMP1(mgr).PlayerState()->StaticInterference().GetTotalInterference());
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), intensity, 0.2f);
  }
  if (!xb8a_10_ && IsAlive() && !xb8a_15_) {
    x8b4_ -= dt;
    if (x8b4_ <= 0.f) {
      UpdateWaterRipples(mgr);
      x8b4_ = 0.1f;
    }
  }
  const float healthDiff = x8d8_ - HealthInfo(mgr)->GetHP();
  if (!close_enough(x8d4_, 0.f)) {
    x8a4_ -= healthDiff / x8d4_;
    x8f8_ -= healthDiff / x8d4_;
  }
  x8d8_ = HealthInfo(mgr)->GetHP();
  if (mFlavor == kFT_One) {
    if (mVisible) {
      x8b0_ = CMath::NeonMin(1.f, x8b0_ + 3.f * dt);
    } else {
      x8b0_ = CMath::NeonMax(0.f, x8b0_ - 3.f * dt);
    }
    mShieldTime = CMath::NeonMax(0.f, mShieldTime - dt);
    if (!close_enough(x8b0_, 0.f)) {
      if (!mLaserSfxHandle.IsValid() && IsAlive()) {
        mLaserSfxHandle = NMP1AudioUtils::CSfxManager::AddEmitter(
            NMP1AudioSounds::SFXdr2_b_shield_lp_00_looped, *GetOwnerGOC(),
            GetAudioEmitterTransform(), CVector3f::skZeroVector, true, true, 0x7f,
            GetAreaId().Value());
      }
    } else if (mLaserSfxHandle.IsValid()) {
      mLaserSfxHandle.Stop();
      mLaserSfxHandle.SetNull();
    }
  }
  UpdateThermal(mgr, dt);
  UpdatePitchBend(dt);
  if (!xb8a_15_) {
    NCollisionMP1::PushActorAwayFromWalls(
        mgr, *this, dt, 0.25f, 3.5f * GetModelData()->GetScale().GetX(), 3000.f, 8, 0.5f);
  }
  if (x940_ <= 0.f) {
    x93c_ = GameLogicMP1(mgr)
                .RayStaticIntersection(GetTranslation(), CVector3f::skDownVector, 10000.f,
                                       skSolidFilter)
                .GetTime();
    x940_ = 0.f;
  } else {
    x940_ -= dt;
  }
  if (IsAlive()) {
    bool inWater = false;
    if (xb8a_15_) {
      if (const CScriptWaterMP1* water =
              TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
        const float y = GetTranslation().GetY();
        const float height = water->GetTriggerBoundsWR().GetMaxPoint().GetY() - y;
        if (height < 3.f) {
          inWater = true;
          const CMotionStateMP1 motion = PredictLinearMotion(mgr, dt);
          Stop(mgr);
          const CVector3f& moved = motion.GetTranslation();
          const CVector3f move = CVector3f(moved.GetX(), 0.f, moved.GetZ()) +
                                 (3.f - height) * CVector3f::skDownVector;
          ApplyImpulseWR(mgr, GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), dt),
                         CAxisAngle::ZeroRotation());
        }
      } else {
        MassiveDeath(mgr, kPS_No);
        return;
      }
    }
    if (!inWater && x93c_ < x938_) {
      const CVector3f move = dt * (1.f * CVector3f(0.f, 1.f, 0.f));
      const CVector3f impulse = GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), dt);
      ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
    }
  }
  SetTargetable(IsAlive());
}

void CDroneMP1::UpdateTouchBounds(CStateManager& mgr, float radius) {
  const CTransform4f xf(GetLctrTransform(rstl::string_l(CAnimDataMP1::skSkeletonRoot)));
  const CVector3f center = xf.GetTranslation() - GetTranslation();
  const CVector3f extent(radius, radius, radius);
  const CAABox bounds(center - extent, center + extent);
  mColSphere.reset(NEW CCollidableSphere(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      CSphere(center, radius), CCollidableSphere::kTB_Unknown0));
  SetBoundingBox(mgr, bounds);
  mPathFind.SetRadius(radius + 0.25f);
}

void CDroneMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    SetLightEnabled(mgr, true);
    xb8a_7_ = true;
    break;
  case kStateMsg_Update: {
    rstl::reserved_vector< TUniqueId, 1024 > nearList;
    BuildNearList(kMT_Character, kMT_Player, 5.f, nearList, mgr);
    if (!nearList.empty()) {
      const CActorMP1* actor =
          static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(nearList[0]));
      const CVector3f separation =
          mSteeringBehaviors.Separation(*this, actor->GetTranslation(), 5.f);
      if (!(separation == CVector3f::skZeroVector)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 0.5f));
      }
    }
    break;
  }
  case kStateMsg_Deactivate:
    SetLightEnabled(mgr, false);
    xb8a_7_ = false;
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

rstl::ncrc_ptr< CCollidableObject > CDroneMP1::GetCollisionPrimitive() const {
  if (xb8a_10_) {
    return CPhysicsActorMP1::GetCollisionPrimitive();
  }
  return mColSphere;
}

void CDroneMP1::UpdateScanner(CStateManager& mgr, float dt) {
  x8a8_ = 1.2f * dt + x8a8_;
  if (x8a8_ > 6.2831855f) {
    x8a8_ -= 6.2831855f;
  }
  if (x8a8_ < 0.f) {
    x8a8_ = 0.f;
  }
  if (x8ac_ > 6.2831855f) {
    x8ac_ -= 6.2831855f;
  }
  if (x8ac_ < 0.f) {
    x8ac_ = 0.f;
  }
  const float angle = CMath::Clamp(0.f, 0.5f * (1.f + CMath::FastSinR(x8a8_)), 1.f);
  if (__builtin_fpclassify(0, 1, 2, 3, 4, angle) != 3) {
    x8ac_ += 0.03f * powf(angle, 5.f);
  }
  const float x = 0.5f * CMath::FastCosR(x8ac_);
  const CVector3f scan(-x, 0.5f * CMath::FastSinR(2.05f * x8ac_), 1.f);
  const CVector3f direction = GetTransform().Rotate(scan.AsNormalized());
  const CTransform4f beacon(GetLctrTransform(rstl::string_l(skBeaconName)));
  if (x818_.get() != nullptr) {
    x818_->SetExternalTranslation(beacon.GetTranslation());
    x818_->SetExternalRotation(
        CQuaternion::LookAt(static_cast< const CUnitVector3f& >(CVector3f::skForwardVector),
                            CUnitVector3f(direction), CRelAngle::FromRadians(6.2831855f)));
    NParticleUtilsMP1::particlegen_update(x818_.get(), dt);
  }
}

void CDroneMP1::UpdateLaser(CStateManager& mgr, float dt) {
  const CTransform4f beacon(GetLctrTransform(rstl::string_l(skBeaconName)));
  for (int i = 0; i < mLasersTime.size(); ++i) {
    if ((mLasersTime[i] < 1.f && mActiveLasers[i]) || close_enough(dt, 0.f)) {
      mLasersTime[i] += dt;
      const CVector3f target = CVector3f::Lerp(mLasersStart[i], mLasersEnd[i], mLasersTime[i]);
      const CVector3f direction = (target - beacon.GetTranslation()).AsNormalized();
      TUniqueId hitId = kInvalidUniqueId;
      CAABox bounds = CAABox::skInvertedBox;
      bounds.AccumulateBounds(GetTranslation() + 1000.f * direction);
      bounds.AccumulateBounds(GetTranslation());
      rstl::reserved_vector< TUniqueId, 1024 > nearList;
      GameLogicMP1(mgr).BuildNearList(nearList, bounds, skNearFilter, nullptr);
      const CRayCastResultMP1 result =
          GameLogicMP1(mgr).RayWorldIntersection(hitId, beacon.GetTranslation() + 2.f * direction,
                                                 direction, 10000.f, skRayFilter, nearList);
      if (result.IsValid()) {
        if (mLaserIds[i] != kInvalidUniqueId) {
          if (CDroneLaserMP1* laser =
                  static_cast< CDroneLaserMP1* >(GameLogicMP1(mgr).ObjectById(mLaserIds[i]))) {
            laser->SetTransform(beacon);
            laser->SetWallIntersection(mgr, result.GetPoint(), result.GetPlane().GetNormal());
          }
        }
        if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(hitId))) {
          if (mCurDamageRemTime <= 0.f) {
            GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                          GetContactDamage(),
                                          NStateManagerLogicDefaults::default_damage_filter(),
                                          NStateManagerLogicDefaults::default_knockback_dir(),
                                          rstl::optional_object< CVector3f >(), true);
            mCurDamageRemTime = mDamageWaitTime;
            GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.3f,
                                                                            1.f);
            x8fc_ = 0.5f;
            NMP1AudioUtils::CSfxManager::SfxStart(mLaserSfx, *GetOwnerGOC(), 0x7f, 0x40, true, 0x7f,
                                                  false, 0);
          }
        }
        if (hitId != GetUniqueId()) {
          if (CPatternedMP1* patterned =
                  TCastToPtr< CPatternedMP1 >(GameLogicMP1(mgr).ObjectById(hitId))) {
            mAttackOver = true;
            UpdateAnimation(AnimationData()->GetAnimTimeRemaining(false), mgr, true);
          }
        }
      }
    }
  }
}

static inline CRayCastResultMP1 CastRay(const CPhysicsActorMP1& actor, const CVector3f& pos,
                                        const CVector3f& dir, float length) {
  const CFixedLengthRay ray(pos, CUnitVector3f(dir), length);
  CUnitVector3f normal(0.f, 1.f, 0.f);
  CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
  float distance = 0.f;
  if (actor.GetCollisionPrimitive()->RayCast(actor.GetPrimitiveTransform(), ray,
                                             CPassAllCollisionFilter(),
                                             NCollisionRayCast::kBT_Unknown1, distance, normal,
                                             material) == NCollisionRayCast::kRR_Miss) {
    return CRayCastResultMP1();
  }
  const CVector3f point = ray.GetStart() + distance * ray.GetDirection();
  return CRayCastResultMP1(distance, point, CPlane(normal, CVector3f::Dot(point, normal)),
                           actor.GetMaterialList());
}

static CRayCastResultMP1 FindBestCollision(const CStateManager& mgr, TUniqueId& hitId,
                                           const CVector3f& pos, const CVector3f& dir,
                                           const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                                           const CRayCastResultMP1& initial) {
  CRayCastResultMP1 best = initial;
  float length = best.GetTime();
  for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
    if (const CPhysicsActorMP1* const actor =
            TCastToConstPtr< CPhysicsActorMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
      const CRayCastResultMP1 result = CastRay(*actor, pos, dir, length);
      if (!result.IsValid()) {
        continue;
      }
      if (result.GetTime() < length || !best.IsValid()) {
        length = result.GetTime();
        best = result;
        hitId = actor->GetUniqueId();
      }
    }
    if (const CScriptWaterMP1* const water =
            TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
      const CCollidableAABoxMP1 bounds(water->GetTriggerBoundsWR(), water->GetMaterialList());
      const CRayCastResultMP1 result = bounds.CastRay(
          pos, dir, length, CMaterialFilterMP1::skPassEverything, CTransform4f::skIdentity);
      if (!result.IsValid()) {
        continue;
      }
      if (result.GetTime() < length || !best.IsValid()) {
        length = result.GetTime();
        best = result;
        hitId = water->GetUniqueId();
      }
    }
    if (close_enough(length, 0.f)) {
      break;
    }
  }
  return best;
}

void CDroneMP1::UpdateWaterRipples(CStateManager& mgr) const {
  static const CMaterialFilterMP1 nearFilter = CMaterialFilterMP1::MakeIncludeExclude(
      CMaterialListMP1(kMT_Trigger), CMaterialListMP1(kMT_Character));
  const CVector3f direction = -GetTransform().GetColumn(1);
  CAABox bounds(GetBoundingBox());
  bounds.AccumulateBounds(GetBoundingBox().GetMinPoint() + -6.f * GetTransform().GetColumn(1));
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  GameLogicMP1(mgr).BuildNearList(nearList, bounds, nearFilter, nullptr);
  if (nearList.size() > 0) {
    TUniqueId hitId = kInvalidUniqueId;
    CRayCastResultMP1 result(
        GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), direction, 7.f, skWaterFilter));
    result = FindBestCollision(mgr, hitId, GetTranslation(), direction, nearList, result);
    if (result.IsValid() && hitId != kInvalidUniqueId) {
      if (CScriptWaterMP1* water =
              TCastToPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).ObjectById(hitId))) {
        const CVector3f point = result.GetPoint();
        water->FluidPlane().CreateRipple(GetUniqueId(), point, 0.65f, *water, mgr);
      }
    }
  }
}

void CDroneMP1::SetLaserActive(CStateManager& mgr, int laserIdx, bool active) {
  if (active && mLaserIds[laserIdx] == kInvalidUniqueId) {
    mLaserIds[laserIdx] = CDroneLaserMP1RuntimeGOC::CreateDroneLaserGameObject(
        true, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), GetTransform(), mLaserParticlesId);
  }
  if (CEntityMP1* laser = GameLogicMP1(mgr).ObjectById(mLaserIds[laserIdx])) {
    GameLogicMP1(mgr).DeliverScriptMsg(laser, GetUniqueId(),
                                       active ? kSM_Activate : kSM_Deactivate);
  }
}

void CDroneMP1::KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                          float magnitude, bool direct, bool inDeferred) {
  if (IsAlive()) {
    CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, inDeferred);
    if (KnockBackCtrl().GetActiveParms().mAnimReaction != CKnockBackMgrMP1::kAR_Invalid) {
      x904_ = 0.5f;
      x908_ = 1.f;
    }
  }
}

bool CDroneMP1::ShouldAttack(CStateManager& mgr, float p2) {
  if (x8a4_ <= 0.f) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (team->HasTeamAiRole(GetUniqueId())) {
        return team->StartRangedAttack(GetUniqueId());
      }
    }
    return true;
  }
  return false;
}

bool CDroneMP1::HearShot(CStateManager& mgr, float p2) {
  rstl::reserved_vector< TUniqueId, 1024 > nearList;
  BuildNearList(kMT_Projectile, kMT_Player, 10.f, nearList, mgr);
  for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
    if (const CWeaponMP1* weapon =
            TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
      if (weapon->GetType() != kWT_AI) {
        return true;
      }
    }
  }
  return false;
}

void CDroneMP1::BuildNearList(EMaterialTypesMP1 includeMat, EMaterialTypesMP1 excludeMat,
                              float radius, rstl::reserved_vector< TUniqueId, 1024 >& p4,
                              CStateManager& mgr) {
  const CVector3f pos = GetTranslation();
  const CVector3f extent(radius, radius, radius);
  const CAABox bounds(pos - extent, pos + extent);
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeIncludeExclude(
      CMaterialListMP1(includeMat), CMaterialListMP1(excludeMat));
  GameLogicMP1(mgr).BuildNearList(p4, bounds, filter, nullptr);
}

bool CDroneMP1::InRange(CStateManager& mgr, float p2) {
  const float distance =
      (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared();
  return distance > mMinAttackRange * mMinAttackRange &&
         distance < mMaxAttackRange * mMaxAttackRange;
}

bool CDroneMP1::CodeTrigger(CStateManager& mgr, float p2) { return mCodeTrigger; }

bool CDroneMP1::AttackOver(CStateManager& mgr, float p2) { return mAttackOver; }

void CDroneMP1::Dodge(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    xac0_ = 0;
    x904_ = 0.5f;
    x908_ = 1.f;
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    break;
  case kStateMsg_Update: {
    switch (xac0_) {
    case 0:
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
      switch (mPrevDodgeDir) {
      case pas::kSD_Left:
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Right, pas::kStep_Dodge));
        mPrevDodgeDir = pas::kSD_Right;
        break;
      case pas::kSD_Right:
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Up, pas::kStep_Dodge));
        mPrevDodgeDir = pas::kSD_Up;
        break;
      case pas::kSD_Up:
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Down, pas::kStep_Dodge));
        mPrevDodgeDir = pas::kSD_Down;
        break;
      case pas::kSD_Down:
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Dodge));
        mPrevDodgeDir = pas::kSD_Left;
        break;
      }
      xac0_ = 1;
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        xac0_ = 2;
      }
      break;
    }
    const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f(-0.f, 1.f, 0.f);
    BodyCtrl()->CommandMgr().DeliverTargetVector(target - GetTranslation());
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CDroneMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    DeathDelete(mgr);
    break;
  }
}

bool CDroneMP1::LineOfSight(CStateManager& mgr, float p2) {
  const CVector3f pos =
      GetLctrTransform(rstl::string_l(CAnimDataMP1::skSkeletonRoot)).GetTranslation();
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeIncludeExclude(
      CMaterialListMP1(kMT_Solid, kMT_Character),
      CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough));
  const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  return GameLogicMP1(mgr).LineOfSightTest(pos, target, filter, this);
}

bool CDroneMP1::ShouldFire(CStateManager& mgr, float p2) {
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed &&
      x8f8_ <= 0.f) {
    const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeIncludeExclude(
        CMaterialListMP1(kMT_Solid, kMT_Character),
        CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough));
    const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CTransform4f right(GetLctrTransform(rstl::string_l(skRightGunLocator)));
    if (GameLogicMP1(mgr).LineOfSightTest(right.GetTranslation(), target, filter, this)) {
      const CTransform4f left(GetLctrTransform(rstl::string_l(skLeftGunLocator)));
      if (GameLogicMP1(mgr).LineOfSightTest(left.GetTranslation(), target, filter, this)) {
        return true;
      }
    }
  }
  return false;
}

bool CDroneMP1::SpotPlayer(CStateManager& mgr, float p2) {
  if ((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() >
      mDetectionRange * mDetectionRange) {
    return false;
  }
  if (!LineOfSight(mgr, 0.f)) {
    return false;
  }
  const CVector3f forward =
      (GetTransform().GetColumn(2) - GetTransform().GetColumn(0) * x8a0_).AsNormalized();
  return CVector3f::Dot(forward,
                        (GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetTranslation())
                            .AsNormalized()) > 0.5;
}

void CDroneMP1::Dead(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    KnockBackCtrl().EnableKnockBackPhysics(false);
    if (mWaveHit) {
      SetConstantForceWR(mgr, CVector3f(-0.f, -GetWeight(mgr), 0.f));
    } else {
      Stop(mgr);
      SetVelocityWR(mgr, CVector3f::skZeroVector);
      SetConstantForceWR(mgr, CVector3f::skZeroVector);
    }
    mDisableMove = true;
    x89c_ = 0.f;
    SetVisorFlareEnabled(mgr, false);
    xac0_ = 0;
    break;
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (mWaveHit) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCHurledCmdMP1(CVector3f::skZeroVector, CVector3f::skZeroVector, false));
        xac0_ = 1;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockDownCmdMP1(CVector3f::skZeroVector, pas::kS_Zero));
        xac0_ = 1;
        Stop(mgr);
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CDroneMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  if (IsAlive()) {
    mActiveLasers[0] = false;
    mActiveLasers[1] = false;
    SetLaserActive(mgr, 0, false);
    SetLaserActive(mgr, 1, false);
    SetVisorFlareEnabled(mgr, false);
    if (mLastHP - HealthInfo(mgr)->GetHP() >= mXDamageThreshold && !mWaveHit) {
      mPendingMassiveDeath = true;
      if (mXDamageDelay <= 0.f) {
        const CVector3f pos = GetTranslation();
        const CVector3f target = pos - direction;
        const CTransform4f xf(
            CTransform4f::LookAt(pos, target, CVector3f::skUpVector, 1.9073486e-06f) *
            CTransform4f::RotateX(CRelAngle::FromDegrees(-45.f)));
        SetTransform(xf);
      }
    } else {
      StateMachineState().SetState(mgr, *this, GetStateMachine(), rstl::string_l("Dead"));
    }
    if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
      BodyCtrl()->UnFreeze(mgr);
    }
    mAlive = false;
    SendScriptMsgs(state, mgr, kSM_None);
  }
}

void CDroneMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
  if (mFlavor == kFT_One) {
    if (HasModelData() && HasAnimation()) {
      const bool visible = GetModelAlphau8(mgr) != 0;
      if (!visible) {
        AnimationData()->BuildPose();
      }
    }
    const CModelFlagsMPT flags = GetModelFlags();
    SetModelFlags(flags.SetWriteZBufferBeforeRender(false, true));
  }
}

void CDroneMP1::Render(const CStateManager& mgr) const {
  const bool isOne = mFlavor == kFT_One;
  const float alpha = 1.f - CMath::FastMax(0.f, mDamageCooldownTimer / skDamageHitTime);
  CPatternedMP1::Render(mgr);
  if (isOne && alpha < 1.f && !close_enough(x8b0_, 0.f)) {
    const CColor4f color =
        CColor4f::Lerp(CColor4f(1.f, 1.f, 1.f, x8b0_), CColor4f(1.f, 0.f, 0.f, 1.f), mShieldTime);
    const CTransform4f xf(GetLctrTransform(rstl::string_l("Shield_LCTR")));
    mShieldModel->Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, xf,
                         CModelFlagsMPT::AdditiveRGB(color).DepthCompareUpdate(true, true),
                         nullptr);
  }
}

void CDroneMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  CPatternedMP1::AddToRenderer(frustum, mgr);
  if (xb8a_7_ && x818_.get() != nullptr) {
    GameLogicMP1(mgr).AddParticleGen(*x818_, 0.f);
  }
}

void CDroneMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float p3) {
  const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  switch (msg) {
  case kStateMsg_Activate:
    CPatternedMP1::mTurnSpeed = mTurnSpeed;
    BodyCtrl()->SetTurnSpeed(mTurnSpeed);
    if (GetBodyCtrl()->GetLocomotionType() != pas::kLT_Combat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    }
    BodyCtrl()->BodyStateInfo().SetMaximumPitch(CMath::Deg2Rad(60.f));
    SetDestPos(aim + CVector3f(-0.f, x938_, 0.f));
    mHitByPlayerProjectile = false;
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    StateMachineState().SetDelay(CMath::FastMax(0.3f, x8f8_));
    break;
  case kStateMsg_Update: {
    const CVector3f target =
        (aim - GetTranslation()).AsNormalized();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(1.1920929e-07f * GetTransform().GetColumn(2), target, 1.f));
    BodyCtrl()->CommandMgr().DeliverTargetVector(target);
    AvoidOtherAIs(mgr);
    if (x904_ <= 0.f) {
      x908_ = 0.f;
    }
    break;
  }
  case kStateMsg_Deactivate:
    SetDestPos(aim + CVector3f(-0.f, x938_, 0.f));
    break;
  }
}

void CDroneMP1::Retreat(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    xac0_ = 0;
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    StateMachineState().SetDelay(x930_);
    if (xb9c_ < 0.5f) {
      mMinAttackRange = xb98_;
    }
    break;
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        xac0_ = 1;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        xac0_ = 2;
      }
      break;
    case 2:
      xac0_ = 0;
      break;
    }
    BodyCtrl()->CommandMgr().DeliverTargetVector(
        (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized());
    if (x904_ <= 0.f) {
      x908_ = 0.333333f;
    }
    if (GameLogicMP1(mgr)
            .RayStaticIntersection(GetTranslation(), -GetTransform().GetColumn(2), 3.f,
                                   skFloorFilter)
            .IsValid()) {
      StateMachineState().SetDelay(0.f);
    }
    break;
  case kStateMsg_Deactivate:
    xb9c_ = 0.f;
    break;
  }
}

void CDroneMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    StateMachineState().SetDelay(x934_);
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal10);
    break;
  case kStateMsg_Update: {
    const CVector3f forward = GetTransform().GetColumn(2);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(forward, CVector3f::skZeroVector, 1.f));
    const CVector3f center = 0.5f * (GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) +
                                     GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    const CVector3f target = center - GetTranslation();
    if (((x93c_ < x938_ && target.GetY() > 0.f) || x93c_ > x938_) && target.IsNormalizable()) {
      const CVector3f move = dt * (target.AsNormalized() * x8b8_);
      const CVector3f impulse = GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), dt);
      ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
    }
    if (GameLogicMP1(mgr)
            .RayStaticIntersection(GetTranslation(), forward, 3.f, skFloorFilter)
            .IsValid()) {
      StateMachineState().SetDelay(0.f);
    }
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CDroneMP1::Flee(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    xac0_ = 0;
    xb8a_0_ = 0;
    if (GameLogicMP1(mgr)
            .RayStaticIntersection(GetTranslation(), -GetTransform().GetColumn(2), 4.f,
                                   skSolidFilter)
            .IsValid()) {
      if (Area()->Random().Float() < 0.5f) {
        xb8a_0_ = 1;
      } else {
        xb8a_0_ = 2;
      }
    }
    break;
  }
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        xac0_ = 1;
      } else {
        CBodyStateCmdMgrMP1& commands = BodyCtrl()->CommandMgr();
        switch (xb8a_0_) {
        case 0:
          commands.DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_BreakDodge));
          break;
        case 1:
          commands.DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Normal));
          break;
        case 2:
          commands.DeliverCmd(CBCStepCmdMP1(pas::kSD_Right, pas::kStep_Normal));
          break;
        }
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        xac0_ = 2;
      }
      break;
    case 2:
      break;
    }
    BodyCtrl()->CommandMgr().DeliverTargetVector(
        (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized());
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CDroneMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    xac0_ = 0;
    break;
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        xac0_ = 1;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_One));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        xac0_ = 2;
      }
      break;
    case 2:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    break;
  }
}

bool CDroneMP1::AnimOver(CStateManager& mgr, float p2) { return xac0_ == 2; }

void CDroneMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    xac0_ = 0;
    BodyCtrl()->BodyStateInfo().SetMaximumPitch(CMath::Deg2Rad(60.f));
    CScriptTeamAiMgrMP1* team =
        TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr));
    if (team && team->HasTeamAiRole(GetUniqueId())) {
      const bool added = team->StartRangedAttack(GetUniqueId());
      int state = 2;
      if (added) {
        state = 0;
      }
      xac0_ = state;
    } else {
      xac0_ = 0;
    }
    ++xb88_;
    xb8a_9_ = true;
    mMinAttackRange = xb94_;
    break;
  }
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        xac0_ = 1;
      } else {
        CBodyStateCmdMgrMP1& commands = BodyCtrl()->CommandMgr();
        commands.DeliverCmd(
            CBCProjectileAttackCmdMP1(xb8a_9_ ? pas::kS_One : pas::kS_Zero,
                                      GameLogicMP1(mgr).GetPlayer()->GetTranslation(), false));
      }
      break;
    case 1: {
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        xac0_ = 2;
      }
      const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
      const float height = target.GetY() - GetTranslation().GetY();
      if ((x93c_ < x938_ && height > 0.f) || x93c_ > x938_) {
        if (height > x8f4_ || height < -x8f4_) {
          float scale = __builtin_fabsf(height) > 4.f ? 1.f : 0.25f * __builtin_fabsf(height);
          const float speed = x8b8_;
          const CVector3f move = 1.f * (speed * CVector3f(-0.f, height < 0.f ? -scale : scale, 0.f));
          const CVector3f impulse =
              GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), 1.f);
          ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
        }
        if (x904_ <= 0.f) {
          if (height > 0.1f || height < -0.1f) {
            x908_ = 0.f;
          } else {
            x908_ = 0.333333f;
          }
        }
      } else {
        x908_ = 0.f;
      }
      break;
    }
    }
    BodyCtrl()->CommandMgr().DeliverTargetVector(
        (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized());
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->BodyStateInfo().SetMaximumPitch(0.f);
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (team->IsRangedAttacking(GetUniqueId())) {
        team->EndRangedAttack(GetUniqueId());
      }
    }
    x8f8_ = x8d0_;
    break;
  }
}

void CDroneMP1::Active(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    StateMachineState().SetDelay(x8c4_);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    x8a4_ = x8cc_;
    break;
  }
}
void CDroneMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    xac0_ = 0;
    mAttackOver = false;
    const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f direction = (aim - GetTranslation()).AsNormalized();
    const CVector3f target = CVector3f::Dot(direction, GetTransform().GetColumn(2)) < 0.8f
                                 ? GetTranslation() + 10.f * GetTransform().GetColumn(2)
                                 : aim;
    switch (Area()->Random().Next() % 4) {
    case 0: {
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersStart[0] = target + right - up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersEnd[0] = target - right + up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersStart[1] = target - right - up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersEnd[1] = target + right + up;
      }
      break;
    }
    case 1: {
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersStart[0] = target + right + up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersEnd[0] = target - right - up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersStart[1] = target - right + up;
      }
      {
        const CVector3f right = 3.f * -GetTransform().GetColumn(0);
        const CVector3f up = 4.f * GetTransform().GetColumn(1);
        mLasersEnd[1] = target + right - up;
      }
      break;
    }
    case 2: {
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersStart[0] = target - right - up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersEnd[0] = target + right + up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersStart[1] = target + right - up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersEnd[1] = target - right + up;
      }
      break;
    }
    case 3: {
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersStart[0] = target - right + up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersEnd[0] = target + right - up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersStart[1] = target + right + up;
      }
      {
        const CVector3f right = 4.f * -GetTransform().GetColumn(0);
        const CVector3f up = 3.f * GetTransform().GetColumn(1);
        mLasersEnd[1] = target - right - up;
      }
      break;
    }
    }
    mLasersTime[0] = 0.f;
    mLasersTime[1] = 0.f;
    xb8a_14_ = true;
    UpdateLaser(mgr, 0.f);
    mMinAttackRange = xb94_;
    break;
  }
  case kStateMsg_Update:
    switch (xac0_) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        xac0_ = 1;
      } else {
        CBodyStateCmdMgrMP1& commands = BodyCtrl()->CommandMgr();
        commands.DeliverCmd(CBCProjectileAttackCmdMP1(
            pas::kS_Two, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), false));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        xac0_ = 2;
      }
      break;
    }
    if (x904_ <= 0.f) {
      x908_ = 0.f;
    }
    break;
  case kStateMsg_Deactivate:
    mActiveLasers[0] = false;
    mActiveLasers[1] = false;
    SetLaserActive(mgr, 0, false);
    SetLaserActive(mgr, 1, false);
    SetVisorFlareEnabled(mgr, false);
    x8a4_ = x8c8_;
    xb8a_14_ = false;
    break;
  }
}

void CDroneMP1::PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation() + CVector3f(-0.f, x938_, 0.f);
    if (GetSearchPath()->Search(GetTranslation(), target) != CPathFindSearchMP1::kR_Success &&
        (GetSearchPath()->GetResult() == CPathFindSearchMP1::kR_NoDestPoint ||
         GetSearchPath()->GetResult() == CPathFindSearchMP1::kR_NoPath)) {
      if (GetSearchPath()->FindClosestReachablePoint(GetTranslation(), target) ==
          CPathFindSearchMP1::kR_Success) {
        GetSearchPath()->Search(GetTranslation(), target);
        SetDestPos(target);
      }
    }
    break;
  }
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CDroneMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f target = mDestPos;
    if (GetSearchPath()->Search(GetTranslation(), target) != CPathFindSearchMP1::kR_Success) {
      if (GetSearchPath()->GetResult() == CPathFindSearchMP1::kR_NoDestPoint ||
          GetSearchPath()->GetResult() == CPathFindSearchMP1::kR_NoPath) {
        if (GetSearchPath()->FindClosestReachablePoint(GetTranslation(), target) ==
            CPathFindSearchMP1::kR_Success) {
          GetSearchPath()->Search(GetTranslation(), target);
          SetDestPos(target);
        }
      } else if (GetSearchPath()->GetResult() == CPathFindSearchMP1::kR_NoSourcePoint &&
                 mBreadCrumb.HasPoint()) {
        GetSearchPath()->Search(mBreadCrumb.GetPoint(*this), target);
      }
    }
    if (mFlavor == kFT_One) {
      mVisible = true;
    }
    break;
  }
  case kStateMsg_Update: {
    CPatternedMP1::PathFind(mgr, msg, dt);
    CBodyStateCmdMgrMP1& commands = BodyCtrl()->CommandMgr();
    commands.BlendSteeringCmds();
    CVector3f move = commands.GetMoveVector();
    if (move.IsNormalizable()) {
      move.Normalize();
      commands.ClearLocomotionCmds();
      CVector3f impulse = RS14_ComposeImpulseVector(mgr, move, dt, 4.f);
      if (close_enough(impulse, CVector3f::skZeroVector, 0.0001f) && x93c_ < x938_) {
        impulse = RS14_ComposeImpulseVector(mgr, CVector3f::skUpVector, dt, x938_ - x93c_);
      }
      if (!close_enough(impulse, CVector3f::skZeroVector, 0.0001f)) {
        ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
      }
      const CVector3f target =
          (GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetTranslation())
              .AsNormalized();
      commands.DeliverCmd(
          CBCLocomotionCmdMP1(1.1920929e-07f * GetTransform().GetColumn(2), target, 1.f));
      commands.DeliverTargetVector(target);
      AvoidOtherAIs(mgr);
      if (x904_ <= 0.f) {
        x908_ = 0.333333f;
      }
    } else if (x904_ <= 0.f) {
      x908_ = 0.f;
    }
    break;
  }
  case kStateMsg_Deactivate:
    CPatternedMP1::PathFind(mgr, msg, dt);
    break;
  }
}

void CDroneMP1::TargetCover(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update: {
    const CVector3f move = 1.f * (x8b8_ * CVector3f(-0.f, 1.f, 0.f));
    const CVector3f velocity = GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), 1.f);
    ApplyImpulseWR(mgr, velocity, CAxisAngle::ZeroRotation());
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

bool CDroneMP1::Leash(CStateManager& mgr, float p2) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         mLeashRadius * mLeashRadius;
}

bool CDroneMP1::ShouldMove(CStateManager& mgr, float p2) { return x918_ <= 0.f; }

bool CDroneMP1::CoverCheck(CStateManager& mgr, float p2) {
  if (close_enough(x950_, CVector3f::skZeroVector, 0.0001f)) {
    return true;
  }
  const CVector3f diff = x944_ - GetTranslation();
  return CVector3f::Dot(x950_, diff) < 0.f || diff.MagSquared() < 0.25f;
}

void CDroneMP1::Cover(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    x950_ = CVector3f::skZeroVector;
    x944_ = GetTranslation();
    for (int i = 0; i < 4; ++i) {
      const float distance = (x920_ - x91c_) * Area()->Random().Float() + x91c_;
      const int random = Area()->Random().Next();
      CRelAngle angle = CRelAngle::FromRadians(0.f);
      if ((random >> 3) & 1) {
        const float minAngle = 90.f - x924_;
        const float maxAngle = 90.f + x928_;
        angle = CRelAngle::FromDegrees((maxAngle - minAngle) * Area()->Random().Float() + minAngle);
      } else {
        const float minAngle = 270.f - x928_;
        const float maxAngle = 270.f + x924_;
        angle = CRelAngle::FromDegrees((maxAngle - minAngle) * Area()->Random().Float() + minAngle);
      }
      const CVector3f& direction =
          (GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetTranslation())
              .AsNormalized();
      const CVector3f end =
          GetTranslation() + CQuaternion::YawRotation(angle).Transform(distance * direction);
      if (GameLogicMP1(mgr).LineOfSightTest(
              GetTranslation(), end, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)),
              this)) {
        x944_ = end;
        x950_ = end - GetTranslation();
        if (x950_.IsNormalizable()) {
          x950_.Normalize();
        }
        break;
      }
    }
    break;
  case kStateMsg_Update: {
    const CVector3f move = dt * (x92c_ * x950_);
    const CVector3f impulse = GetMoveToORImpulseWR(mgr, GetTransform().TransposeRotate(move), dt);
    ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
    const CVector3f target =
        (GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetTranslation()).AsNormalized();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(1.1920929e-07f * GetTransform().GetColumn(2), target, 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    x918_ = (x914_ - x910_) * Area()->Random().Float() + x910_;
    break;
  }
}

bool CDroneMP1::CanRenderUnsorted(const CStateManager& mgr) const {
  if (!close_enough(x8b0_, 0.f)) {
    return false;
  }
  return CPatternedMP1::CanRenderUnsorted(mgr);
}

void CDroneMP1::Burn(CStateManager& mgr, float p2, float p3) {}

void CDroneMP1::AvoidOtherAIs(CStateManager& mgr) {
  if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
    rstl::reserved_vector< TUniqueId, 1024 > nearList;
    BuildNearList(kMT_Character, kMT_Player, x8f0_, nearList, mgr);
    if (nearList.size() > 0) {
      CVector3f nearestPos = CVector3f::skZeroVector;
      float minDistance = 3.4028235e+38f;
      for (int i = 0; i < nearList.size(); ++i) {
        if (const CActorMP1* actor =
                static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(nearList[i]))) {
          const float distance = (actor->GetTranslation() - GetTranslation()).MagSquared();
          if (nearList[i] != GetUniqueId() && distance < minDistance) {
            nearestPos = actor->GetTranslation();
            minDistance = distance;
          }
        }
      }
      if (!(nearestPos == CVector3f::skZeroVector) && minDistance < x8f0_ * x8f0_) {
        const float side =
            CVector3f::Dot(-GetTransform().GetColumn(0), nearestPos - GetTranslation());
        if (side < -0.2f) {
          BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Right, pas::kStep_Normal));
        } else if (side > 0.2f) {
          BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Left, pas::kStep_Normal));
        }
      }
    }
  }
}

void CDroneMP1::SquadAdd(CStateManager& mgr) const {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      team->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Projectile, CTeamAiRoleMP1::kTAR_Melee,
                     CTeamAiRoleMP1::kTAR_Invalid);
    }
  }
}

void CDroneMP1::SquadRemove(CStateManager& mgr) const {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (team->IsPartOfTeam(GetUniqueId())) {
        team->QuitTeam(GetUniqueId());
      }
    }
  }
}

void CDroneMP1::UpdateThermal(CStateManager& mgr, float dt) {
  switch (xb8a_3_) {
  case 0:
    if (x8fc_ > 0.f) {
      xb8a_3_ = 2;
    }
    break;
  case 1:
    if (x8fc_ <= 0.f) {
      xb8a_3_ = 3;
    }
    break;
  case 2:
    x900_ += dt / skThermalFlashRampUpTime;
    if (x900_ >= 1.f) {
      x900_ = 1.f;
      xb8a_3_ = 1;
    }
    break;
  case 3:
    x900_ -= dt / skThermalFlashRampDownTime;
    if (x900_ <= 0.f) {
      x900_ = 0.f;
      xb8a_3_ = 0;
    }
    break;
  }
  if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal &&
      x900_ > 0.f) {
    GameLogicMP1(mgr).AddThermalColdScale2(x900_);
    GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(
        GameLogicMP1(mgr).GetPlayer()->GetOrbitTargetId(), CPlayerMP1::kOB_ActivateOrbitSource,
        mgr);
  }
  if (x8fc_ > 0.f) {
    x8fc_ -= dt;
  }
}

void CDroneMP1::UpdatePitchBend(float dt) {
  if (x904_ > 0.f) {
    x904_ -= dt;
  }
  CAudioHandle sound = GetTrackedEmitterHandle();
  const float step = dt / skPitchAdjustTime;
  x90c_ += CMath::Clamp(-step, x908_ - x90c_, step);
  if (sound.IsValid()) {
    sound.SetPitchBend(x90c_);
    sound.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(),
                               xb8a_15_ ? 1.f : 0.f);
  }
}

void CDroneMP1::UpdateCollisionSphere() {
  const CTransform4f xf(GetLctrTransform(rstl::string_l(CAnimDataMP1::skSkeletonRoot)));
  const float radius = static_cast< const CCollidableSphere& >(*mColSphere).GetSphere().GetRadius();
  mColSphere.reset(NEW CCollidableSphere(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      CSphere(xf.GetTranslation() - GetTranslation(), radius), CCollidableSphere::kTB_Unknown0));
}

CVector3f CDroneMP1::RS14_ComposeImpulseVector(CStateManager& mgr, const CVector3f& p2, float p3,
                                               float p4) const {
  const float speed = x8b8_;
  const float mass = GetMass(mgr);
  const CRayCastResultMP1 result =
      GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), p2, speed * p3 + p4, skFloorFilter);
  if (!result.IsValid()) {
    return mass * (speed * p2);
  }
  if (close_enough(p3, 0.f)) {
    return CVector3f::skZeroVector;
  }
  return mass * (CMath::FastMax(0.f, result.GetTime() - p4) / p3 * p2);
}

CPathFindSearchAdapterMP1* CDroneMP1::GetSearchPath() { return &mPathFind; }

int CDroneMP1::PathFindGetFlags() const { return 3; }
