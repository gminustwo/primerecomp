#include "MetroidPrime/Enemies/CIceSheegothMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/CFlameThrowerMP1GOC.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceSheegothMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CAuxWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const CVector3f CIceSheegothMP1::skChargingBounds(2.f, 2.f, 2.f);

const CIceSheegothMP1::SJointInfo CIceSheegothMP1::skLeftLegJointList[] = {
    {"L_hip", "L_knee", 0.4f, 0.75f},
    {"L_ankle", "L_Toe_3", 0.4f, 0.75f},
};

const CIceSheegothMP1::SJointInfo CIceSheegothMP1::skRightLegJointList[] = {
    {"R_hip", "R_knee", 0.4f, 0.75f},
    {"R_ankle", "R_Toe_3", 0.4f, 0.75f},
};

const CIceSheegothMP1::SSphereJointInfo CIceSheegothMP1::skSphereJointList[] = {
    {"Jaw_end_LCTR", 0.55f},   {"Pelvis", 1.1f},     {"LCTR_SHEMOUTH", 1.1f}, {"butt_LCTR", 0.7f},
    {"Ice_Shards_LCTR", 1.2f}, {"GillL_LCTR", 0.6f}, {"GillR_LCTR", 0.6f},
};

const char* const CIceSheegothMP1::skpIceShardsLCTR = "Ice_Shards_LCTR";
const char* const CIceSheegothMP1::skpMouthDamageJoint = "LCTR_SHEMOUTH";
const char* const CIceSheegothMP1::skpLowerJawLCTR = "Jaw_end_LCTR";
const char* const CIceSheegothMP1::skpLeftGillLCTR = "GillL_LCTR";
const char* const CIceSheegothMP1::skpRightGillLCTR = "GillR_LCTR";

CIceSheegothDataMP1::CIceSheegothDataMP1(const SLdrIceSheegothMP1& properties)
: x0_(properties.x5d0_ * (CMath::skPi / 180.f))
, x4_(properties.x5d4_ * (CMath::skPi / 180.f))
, x8_(NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mVector))
, x14_(properties.x5d8_)
, x18_(NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.x3fc_))
, x80_(NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.x470_))
, xe8_(NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.x4e4_))
, x150_(properties.x30c_)
, x154_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x558_))
, x170_(properties.x5dc_)
, x174_(properties.x5e0_)
, x178_(properties.x31c_)
, mFireBreathResId(properties.x32c_)
, x33c_(properties.x33c_)
, x34c_(properties.x34c_)
, mFireBreathDamage(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mFireBreathDamage))
, x19c_(properties.x35c_)
, x1a0_(properties.x36c_)
, x1a4_(properties.x37c_)
, x1a8_(properties.x38c_)
, x1ac_(properties.x39c_)
, x1b0_(properties.x5e4_)
, x1b4_(properties.x5e8_)
, x1b8_(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x5a8_))
, x1d4_(properties.x3ac_)
, x1d8_(properties.x5ec_)
, x1dc_(properties.x5f0_)
, mMaxInterestTime(properties.mMaxInterestTime)
, mFrozenState(properties.x3bc_, properties.x3cc_, properties.x3dc_, properties.x3ec_)
, x1f0_24_(properties.x5f8_)
, x1f0_25_(properties.x5f9_)
, x2ec_2_(properties.x5fa_) {}

CIceSheegothMP1::CIceSheegothMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                 const CTransform4f& xf, const CModelDataMP1& model,
                                 const CPatternedInfoMP1& pInfo,
                                 const CActorParametersMP1& actParms,
                                 const SLdrIceSheegothMP1& properties)
: CPatternedMP1(kPA_IceSheegoth, kFT_Zero, info, xf, model, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Large)
, mExternalData(mgr)
, mState(-1)
, mData(properties)
, mPathSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mApproachSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mPathFindMode(kPFM_Normal)
, mLastDest(CVector3f::skZeroVector)
, x938_(CVector3f::skZeroVector)
, x944_(1.f)
, x948_(1.f)
, x94c_(mSpeed)
, x950_(0.f)
, mAttackTimeLeft(0.f)
, x958_(0.f)
, x95c_(0.f)
, x960_(0.f)
, mInterestTimer(0.f)
, x96c_(2.f)
, mMaxHp(0.f)
, x974_(mData.GetX174())
, x978_(0.f)
, x97c_(0.f)
, x980_(CVector3f::skZeroVector)
, mMouthVulnerability(pInfo.GetDamageVulnerability())
, mCollisionActorManager(nullptr)
, mProjectileInfo(mData.GetX150(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), mData.GetX154())
, mFlameThrowerId(kInvalidUniqueId)
, xa84_(mData.GetX178() == gkInvalidAssetId
            ? NParticleUtilsMP1::build_weapon_description_by_name("FlameThrower")
            : NParticleUtilsMP1::build_weapon_description(
                  mData.GetX178(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xa8c_(NParticleUtilsMP1::build_gen_description(mData.GetX1a0(),
                                                 GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xa98_(NParticleUtilsMP1::elementgen_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), xa8c_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mExternalData.mData)))
, xaa0_(NParticleUtilsMP1::build_gen_description(mData.GetX1a4(),
                                                 GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xaac_(NParticleUtilsMP1::elementgen_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), xaa0_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mExternalData.mData)))
, xab4_(NParticleUtilsMP1::build_gen_description(mData.GetX1a8(),
                                                 GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xabc_(NParticleUtilsMP1::elementgen_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), xab4_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mExternalData.mData)))
, xac8_(NParticleUtilsMP1::electric_build_description(mData.GetX1ac(),
                                                      GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xad4_(static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), xac8_,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mExternalData.mData))))
, xadc_(NParticleUtilsMP1::build_gen_description(mData.GetX19c(),
                                                 GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, xae8_(nullptr)
, mMouthLocator(CSegId())
, mIceShardsCollider(kInvalidUniqueId)
, mMouthCollider(kInvalidUniqueId)
, mHeadAimAnim(-1)
, mHeadAimX(-1)
, mHeadAimY(-1)
, mNeckNode(-1)
, mHeadYaw(0.f)
, mHeadPitch(0.f)
, mHeadTracking(false)
, mHeadTrackingStops(false)
, mShotAt(false)
, xb28_1_(false)
, xb28_2_(false)
, xb28_3_(false)
, xb28_4_(false)
, xb28_5_(false)
, xb28_6_(false)
, xb28_7_(false)
, xb29_0_(false)
, xb29_1_(false)
, xb29_2_(false)
, xb29_3_(false)
, xb29_4_(false)
, mScanned(false) {
  mProjectileInfo.Token().Lock();
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x82_0(false);
  KnockBackCtrl().SetEnableExplodeDeath(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  const CVector3f scale = GetModelData()->GetScale();
  x950_ = scale.GetX() * GetAnimationDistance(CPASAnimParmData(
                             pas::kAS_Step, CPASAnimParm::FromEnum(1), CPASAnimParm::FromEnum(0)));
  if (xa98_.get() && xaac_.get() && xabc_.get() && xad4_.get()) {
    NParticleUtilsMP1::elementgen_set_global_scale(*xa98_, scale);
    NParticleUtilsMP1::elementgen_set_global_scale(*xaac_, scale);
    NParticleUtilsMP1::elementgen_set_global_scale(*xabc_, scale);
    xad4_->SetGlobalScale(scale);
  }
  BodyCtrl()->BodyStateInfo().SetLocoAnimChangeAtEndOfAnimOnly(true);
  EnableDualRenderMode();
  mEnergyAttractor = true;
}

void CIceSheegothMP1::SetPathFindMode(CIceSheegothMP1::EPathFindMode mode) {
  mPathFindMode = mode;
}

void CIceSheegothMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  CPatternedMP1::Think(dt, mgr);
  AttractProjectiles(mgr);
  UpdateAILogicTimers(dt);
  UpdateAimTarget(mgr);

  if (!IsAlive()) {
    x974_ = CMath::NeonMax(x974_ - mData.GetX170() * dt, 0.f);
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsDying()) {
      SetShootThrough(mgr);
    }
  }

  if (x974_ > 0.f &&
      mgr.AreaManager()->GetCurrentAreaId() != GetOwnerGOC()->EntityGOC()->GetAreaId()) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (delta.MagSquared() >= 3600.f) {
      x974_ = 0.f;
    }
  }

  x96c_ -= dt;
  if (x96c_ < 0.f) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveReactionCmdMP1(pas::kART_Four, 1.f, false));
    x96c_ = 3.f * Area()->Random().Float() + 2.f;
  }

  AnimationData()->PreRender(mgr);
  UpdateHeadTracking(dt, mgr);
  mCollisionActorManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  PreventPlayerInterpenetration(mgr, dt);
  UpdateHealthInfo(mgr);
  UpdateSteeringBlendSpeed(dt);
  UpdateParticleEffects(dt, mgr);
  SetPatternedHot(mDamageCooldownTimer > 0.f);
}

// The game has this twice in AcceptScriptMsg; the name is a guess.
inline void CIceSheegothMP1::StartAbsorbEffect(CStateManager& mgr) {
  if (!xae8_.get() || xae8_->IsSystemDeletable()) {
    CGameArea* const area = GetOwnerGOC()->EntityGOC()->GetArea();
    xae8_ = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        area->GetSceneProxy(), xadc_,
        NParticleUtilsMP1::build_params(mgr, *area, this, mExternalData.mData)));
  }
}

void CIceSheegothMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered: {
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    if (!HasPatrolPath(mgr, 0.f)) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    }
    BodyCtrl()->Activate(mgr);
    SetupCollisionManager(mgr);
    CreateFlameThrower(mgr);
    const float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    if (maxSpeed > 0.f) {
      x944_ = x948_ =
          (0.9f * GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk)) / maxSpeed;
    }
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    mMouthLocator = GetAnimationData()->GetLocatorSegId(rstl::string_l(skpMouthDamageJoint));
    break;
  }
  case kSM_Activate:
    mCollisionActorManager->SetActive(mgr, true);
    break;
  case kSM_Deactivate:
    mCollisionActorManager->SetActive(mgr, false);
    break;
  case kSM_Deleted:
    mCollisionActorManager->Destroy(mgr);
    if (mFlameThrowerId != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mFlameThrowerId);
      mFlameThrowerId = kInvalidUniqueId;
    }
    if (mCrackleSfx.IsValid()) {
      mCrackleSfx.Stop();
      mCrackleSfx.SetNull();
    }
    break;
  case kSM_Start:
    mShotAt = true;
    break;
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathSearch.SetArea(logic->GetPathArea());
      mApproachSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    TrySetupModernPathFindSearch(mgr, mApproachSearch);
    UpdateTouchBounds(mgr);
    break;
  }
  case kSM_Touched:
    ApplyContactDamage(uid, mgr);
    if (const CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (const CWeaponMP1* weapon =
              TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
        if (weapon->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
          mShotAt = true;
        }
      }
    }
    break;
  case kSM_Damage:
    if (const CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (const CWeaponMP1* weapon =
              TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
        if (uid == mIceShardsCollider && !xb28_3_) {
          AbsorbEnergy(weapon->GetCurrentDamageInfo().GetDamage(), mgr);
          StartAbsorbEffect(mgr);
        } else {
          TakeDamage(CVector3f::skZeroVector, 0.f);
          if (IsGillCollisionActor(*actor)) {
            x97c_ = 0.2f;
            x980_ = weapon->GetTransform().GetColumn(2);
          }
        }
      }
      mInterestTimer = 0.f;
      mShotAt = true;
      GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    } else {
      ReDirectDamage(mgr, uid);
    }
    break;
  case kSM_InvulnDamage:
    if (uid == mIceShardsCollider && !xb28_3_) {
      if (const CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        const TUniqueId touched = actor->GetLastTouchedObject();
        if (const CWeaponMP1* weapon =
                TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
          AbsorbEnergy(weapon->GetCurrentDamageInfo().GetDamage(), mgr);
          StartAbsorbEffect(mgr);
        }
      }
    }
    GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    mShotAt = true;
    mInterestTimer = 0.f;
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorManager.get()) {
      mCollisionActorManager->ProcessAIUpdateDisabled(mgr);
    }
    if (x974_ > 0.f) {
      x974_ = 0.f;
    }
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

void CIceSheegothMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  CPatternedMP1::AddToRenderer(frustum, mgr);
  switch (GameLogicMP1(mgr).GetThermalFlag()) {
  case 1:
  case 2: {
    const rstl::optional_object< CAABox > frost =
        xae8_.get() ? NParticleUtilsMP1::elementgen_get_bounds(*xae8_)
                    : rstl::optional_object< CAABox >();
    const rstl::optional_object< CAABox > low =
        xa98_.get() ? NParticleUtilsMP1::elementgen_get_bounds(*xa98_)
                    : rstl::optional_object< CAABox >();
    const rstl::optional_object< CAABox > medium =
        xaac_.get() ? NParticleUtilsMP1::elementgen_get_bounds(*xaac_)
                    : rstl::optional_object< CAABox >();
    const rstl::optional_object< CAABox > high =
        xabc_.get() ? NParticleUtilsMP1::elementgen_get_bounds(*xabc_)
                    : rstl::optional_object< CAABox >();
    const CAABoxOptional electric = xad4_.get() ? xad4_->GetBounds() : CAABoxOptional();
    const CAABoxOptional electricExtra = xad4_.get() ? xad4_->GetBounds() : CAABoxOptional();
    CAABox bounds = CAABox::skInvertedBox;
    if (frost.valid()) {
      bounds.AccumulateBounds(frost->GetMinPoint());
      bounds.AccumulateBounds(frost->GetMaxPoint());
    }
    if (electricExtra.valid()) {
      bounds.AccumulateBounds((*electricExtra).GetMinPoint());
      bounds.AccumulateBounds((*electricExtra).GetMaxPoint());
    }
    if (low.valid()) {
      bounds.AccumulateBounds(low->GetMinPoint());
      bounds.AccumulateBounds(low->GetMaxPoint());
    }
    if (medium.valid()) {
      bounds.AccumulateBounds(medium->GetMinPoint());
      bounds.AccumulateBounds(medium->GetMaxPoint());
    }
    if (high.valid()) {
      bounds.AccumulateBounds(high->GetMinPoint());
      bounds.AccumulateBounds(high->GetMaxPoint());
    }
    if (electric.valid()) {
      bounds.AccumulateBounds((*electric).GetMinPoint());
      bounds.AccumulateBounds((*electric).GetMaxPoint());
    }
    if (frustum.BoxInFrustumPlanes(bounds)) {
      if (xae8_.get()) {
        GameLogicMP1(mgr).AddParticleGen(*xae8_, 0.f);
      }
      GameLogicMP1(mgr).AddParticleGen(*xa98_, 0.f);
      GameLogicMP1(mgr).AddParticleGen(*xaac_, 0.f);
      GameLogicMP1(mgr).AddParticleGen(*xabc_, 0.f);
      GameLogicMP1(mgr).AddParticleGen(*xad4_, 0.f);
    }
    break;
  }
  }
}

void CIceSheegothMP1::StartHeadTracking() {
  if (mHeadTracking) {
    mHeadTrackingStops = false;
    return;
  }
  if (mHeadAimAnim == -1) {
    const rstl::optional_object< int > anim =
        Character()->GetInfo()->GetAnimIdByNameHash(string_hashed_case_l("HeadAimGrid").GetHash());
    if (anim.valid()) {
      mHeadAimAnim = *anim;
    }
  }
  if (mHeadAimX == -1) {
    mHeadAimX =
        Character()->GetNodeIdByName(string_hashed_case_l("HeadAim.X"), NAnim::EAttrSpace(3));
  }
  if (mHeadAimY == -1) {
    mHeadAimY =
        Character()->GetNodeIdByName(string_hashed_case_l("HeadAim.Y"), NAnim::EAttrSpace(3));
  }
  if (mNeckNode == -1) {
    mNeckNode = Character()->GetNodeIdByName(string_hashed_case_l("neck_stabilizer_bind"),
                                             NAnim::EAttrSpace(3));
  }
  if (mHeadAimAnim != -1) {
    const CAnimPlaybackParms parms(mHeadAimAnim, true);
    Character()->PlayAnimation(parms);
    mHeadTracking = true;
    mHeadTrackingStops = false;
  }
}

void CIceSheegothMP1::StopHeadTracking() {
  if (mHeadTracking) {
    mHeadTrackingStops = true;
  }
}

// A step of at most speed from angle to target. The game inlines it; the name is a guess.
static inline float step_angle(float angle, float target, float speed) {
  const float delta = target - angle;
  return __builtin_fabsf(delta) <= speed ? target : angle + (target > angle ? speed : -speed);
}

void CIceSheegothMP1::UpdateHeadTracking(float dt, CStateManager& mgr) {
  if (!mHeadTracking || mHeadAimX == -1 || mHeadAimY == -1) {
    return;
  }
  const float speed = 60.f * dt;
  if (mHeadTrackingStops) {
    const float yaw = mHeadYaw;
    const bool yawDone = __builtin_fabsf(yaw) <= speed;
    mHeadYaw = yawDone ? 0.f : yaw + (yaw > 0.f ? -speed : speed);
    const float pitch = mHeadPitch;
    if (__builtin_fabsf(pitch) <= speed) {
      mHeadPitch = 0.f;
      if (yawDone) {
        Character()->StopAnim(CAnimStopParms(mHeadAimAnim, CAnimStopParms::kS_1));
        mHeadTracking = false;
        mHeadTrackingStops = false;
      }
    } else {
      mHeadPitch = pitch + (pitch > 0.f ? -speed : speed);
    }
  } else {
    const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    const CTransform4f toNeck = mNeckNode != -1 ? Character()->GetTransform(mNeckNode).GetInverse()
                                                : GetTransform().GetInverse();
    const CVector3f target = toNeck * player->GetTranslation();
    const float yaw = float(atan2(target.GetX(), target.GetZ())) * -57.295776f;
    const float pitch = float(atan2(target.GetY(), target.GetZ())) * 57.295776f;
    mHeadYaw = step_angle(mHeadYaw, yaw, speed);
    mHeadPitch = step_angle(mHeadPitch, pitch, speed);
    Character()->SetReal32Value(mHeadAimX, mHeadYaw);
    Character()->SetReal32Value(mHeadAimY, mHeadPitch);
  }
}

void CIceSheegothMP1::UpdateTouchBounds(CStateManager& mgr) {
  x978_ = 1.75f * GetModelData()->GetScale().GetX();
  const CAABox box(CVector3f(-x978_, 0.f, -x978_), CVector3f(x978_, 2.f * x978_, x978_));
  SetBoundingBox(mgr, box);
  const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      box);
  SetCollisionObject(mgr, object);
  mPathSearch.SetRadius(x978_);
  mPathSearch.SetHeight(x978_);
  mPathSearch.SetMaxSearchRadiusOutsideRegion(20.f);
  mApproachSearch.SetRadius(x978_);
  mApproachSearch.SetHeight(x978_);
  mApproachSearch.SetMaxSearchRadiusOutsideRegion(20.f);
}

void CIceSheegothMP1::ProcessStompGround(CStateManager& mgr) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f delta = GetTranslation() - player.GetTranslation();
  const float distance = delta.Magnitude();
  const float magnitude = 0.5f + -0.01f * distance;
  if (magnitude > 0.f && player.GetSurfaceRestraint() != CPlayerMP1::kSR_Air &&
      !player.IsInsideFluid()) {
    bool applyImpulse = true;
    if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
      if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() ==
          GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId()) {
        GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
            mgr,
            CCameraShakeDataMP1::HardHorizShakeDistance(0.5f, magnitude, 50.f, GetTranslation()),
            true, true);
      }
      applyImpulse = xb28_4_;
    }
    if (applyImpulse) {
      const float intensity = xb28_4_ ? 40.f : 25.f;
      const CVector3f upward = magnitude * intensity * CVector3f(0.f, 1.f, 0.f);
      CVector3f lateral = CVector3f::skZeroVector;
      if (distance > x978_) {
        const CVector3f horizontal(delta.GetX(), 0.f, delta.GetZ());
        if (xb28_4_ && horizontal.IsNormalizable()) {
          lateral = magnitude * (12.5f * horizontal.AsNormalized());
        }
      }
      const CVector3f velocity = upward + lateral;
      player.ApplyImpulseWR(mgr, player.GetMass(mgr) * velocity, CAxisAngle::ZeroRotation());
      player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
  }
  if (xb28_4_) {
    AbsorbEnergy(0.25f * mData.GetX170(), mgr);
  }
}

void CIceSheegothMP1::ApplyContactDamage(TUniqueId id, CStateManager& mgr) {
  if (const CCollisionActorMP1* actor =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
    if (HealthInfo(mgr)->GetHP() > 0.f) {
      bool bite = false;
      if (xb28_5_) {
        if (xb28_1_) {
          bite = IsMouthCollisionActor(*actor);
        } else if (xb28_4_) {
          bite = true;
        }
      }
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        if (bite) {
          GameLogicMP1(mgr).ApplyDamage(
              mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
              mData.GetX1b8(), NStateManagerLogicDefaults::default_damage_filter(),
              NStateManagerLogicDefaults::default_knockback_dir(),
              rstl::optional_object< CVector3f >(), true);
          xb28_5_ = false;
          mCurDamageRemTime = mDamageWaitTime;
        } else if (mCurDamageRemTime <= 0.f) {
          GameLogicMP1(mgr).ApplyDamage(
              mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
              GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
              NStateManagerLogicDefaults::default_knockback_dir(),
              rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
        if (GetBodyCtrl()->GetLocomotionType() == pas::kLT_Crouch) {
          mShotAt = true;
        }
      }
    }
  }
}

void CIceSheegothMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(11);
  AddSphereCollisionList(skSphereJointList, 7, joints);
  AddCollisionList(skLeftLegJointList, 2, joints);
  AddCollisionList(skRightLegJointList, 2, joints);
  mCollisionActorManager.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, true));
  mCollisionActorManager->SetActive(mgr, GetActive());
  mCollisionActorManager->AddMaterialList(mgr, CMaterialListMP1(kMT_CameraPassthrough));
  xb04_.clear();
  mGillColliders.clear();
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& joint =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = joint.mActorId;
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
      if (joint.mName == rstl::string_l(skpMouthDamageJoint)) {
        mMouthCollider = id;
        actor->SetDamageVulnerability(mMouthVulnerability);
      } else if (joint.mName == rstl::string_l(skpLowerJawLCTR)) {
        actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sPassThruVulnerability);
      } else if (joint.mName == rstl::string_l(skpIceShardsLCTR)) {
        mIceShardsCollider = id;
        actor->SetWeaponCollisionResponseType(kWCR_None);
      } else if (joint.mName == rstl::string_l(skpLeftGillLCTR) ||
                 joint.mName == rstl::string_l(skpRightGillLCTR)) {
        mGillColliders.push_back(id);
      } else {
        xb04_.push_back(id);
        actor->SetDamageVulnerability(mData.GetX80());
      }
    }
  }
  SetupHealthInfo(mgr);
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                             CMaterialListMP1(kMT_Solid),
                             CMaterialListMP1(kMT_CollisionActor, kMT_AIPassthrough, kMT_Player)));
  AddMaterial(kMT_ProjectilePassthrough, mgr);
  mCollisionActorManager->AddMaterialList(mgr,
                                          CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
}

bool CIceSheegothMP1::FindJointName(const rstl::string& name, const SJointInfo* joints,
                                    int count) const {
  for (int i = 0; i < count; ++i) {
    if (name == rstl::string_l(joints[i].from)) {
      return true;
    }
  }
  return false;
}

void CIceSheegothMP1::CreateFlameThrower(CStateManager& mgr) {
  if (mFlameThrowerId == kInvalidUniqueId) {
    const CFlameInfoMP1 info(6, 4, mData.GetFireBreathResId(), mData.GetX33c(), mData.GetX34c(), 15,
                             0.0625f, 20.f, 1.f);
    mFlameThrowerId = CFlameThrowerMP1GOC::CreateFlameThrowerGameObject(
        mgr, xa84_, rstl::string_l("IceSheegoth_Flame"), kWT_Plasma, info, CTransform4f::skIdentity,
        kMT_CollisionActor, mData.GetFireBreathDamage(), GetUniqueId(),
        GetOwnerGOC()->EntityGOC()->GetAreaId(), CWeaponMP1::kPA_None, mData.GetFrozenState(),
        0.5f);
  }
}

void CIceSheegothMP1::UpdateParticleEffects(float dt, CStateManager& mgr) {
  if (CFlameThrowerMP1* flame =
          static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
    if (flame->GetActive()) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l("LCTR_SHEMOUTH"));
      flame->UpdateFx(xf, dt, mgr);
    }
  }
  if (!xa98_.get() || !xaac_.get() || !xabc_.get() || !xad4_.get()) {
    return;
  }
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mIceShardsCollider))) {
    const float threshold = (1.f / 3.f) * mData.GetX170();
    const float energy = x974_;
    if (energy >= 3.f * threshold) {
      xa98_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xaac_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xabc_->SetParticleEmission(true, CParticleGen::kR_Yes);
      xad4_->SetParticleEmission(true, CParticleGen::kR_Yes);
    } else if (energy >= 2.f * threshold) {
      xa98_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xaac_->SetParticleEmission(true, CParticleGen::kR_Yes);
      xabc_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xad4_->SetParticleEmission(false, CParticleGen::kR_Yes);
    } else if (energy > 0.f) {
      xa98_->SetParticleEmission(true, CParticleGen::kR_Yes);
      xaac_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xabc_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xad4_->SetParticleEmission(false, CParticleGen::kR_Yes);
    } else {
      xa98_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xaac_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xabc_->SetParticleEmission(false, CParticleGen::kR_Yes);
      xad4_->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    NParticleUtilsMP1::elementgen_set_orientation(*xa98_, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*xa98_, actor->GetTranslation());
    NParticleUtilsMP1::elementgen_set_orientation(*xaac_, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*xaac_, actor->GetTranslation());
    NParticleUtilsMP1::elementgen_set_orientation(*xabc_, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*xabc_, actor->GetTranslation());
    xad4_->SetOrientation(GetTransform().GetRotation());
    xad4_->SetGlobalTranslation(GetTranslation());
    if (xae8_.get()) {
      xae8_->SetParticleEmission(true, CParticleGen::kR_Yes);
      NParticleUtilsMP1::elementgen_set_orientation(*xae8_, GetTransform().GetRotation());
      NParticleUtilsMP1::elementgen_set_global_translation(*xae8_, GetTranslation());
      NParticleUtilsMP1::elementgen_set_global_scale(*xae8_, GetModelData()->GetScale());
      xae8_->Update(dt, NParticle::TUpdateFlags(1));
    }
  } else {
    xa98_->SetParticleEmission(false, CParticleGen::kR_Yes);
    xaac_->SetParticleEmission(false, CParticleGen::kR_Yes);
    xabc_->SetParticleEmission(false, CParticleGen::kR_Yes);
    xad4_->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
  xa98_->Update(dt, NParticle::TUpdateFlags(1));
  xaac_->Update(dt, NParticle::TUpdateFlags(1));
  xabc_->Update(dt, NParticle::TUpdateFlags(1));
  xad4_->Update(dt, NParticle::TUpdateFlags(1));
  if (x974_ >= 2.f * ((1.f / 3.f) * mData.GetX170())) {
    if (!mCrackleSfx.IsValid()) {
      mCrackleSfx = NMP1AudioUtils::CSfxManager::AddEmitter(
          mData.GetX1d4(), *GetOwnerGOC(), GetAudioEmitterTransform(), CVector3f::skZeroVector,
          false, true, 0x7f, 0);
    } else {
      mCrackleSfx.SetTransform(GetAudioEmitterTransform());
    }
  } else if (mCrackleSfx.IsValid()) {
    mCrackleSfx.Stop();
    mCrackleSfx.SetNull();
  }
}

EWeaponCollisionResponseTypes CIceSheegothMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                        const CVector3f& pos,
                                                                        const CVector3f& dir,
                                                                        const CWeaponModeMP1& mode,
                                                                        int attributes) const {
  if (mode.GetType() == kWT_Ice) {
    return kWCR_None;
  }
  return CPatternedMP1::GetCollisionResponseType(mgr, pos, dir, mode, attributes);
}

void CIceSheegothMP1::UpdateAimTarget(const CStateManager& mgr) {
  if (!mScanned) {
    if (const CScannableObjectInfoMP1* scan = GetScannableObjectInfo()) {
      if (close_enough(
              1.f,
              GameLogicMP1(mgr).GetPlayerState()->GetScanFraction(scan->GetScannableObjectId()),
              0.00001f)) {
        mScanned = true;
      }
    }
  }
}

void CIceSheegothMP1::PreventPlayerInterpenetration(CStateManager& mgr, float dt) {
  if (GetBodyCtrl()->GetLocomotionType() != pas::kLT_Crouch && IsOnGround()) {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
      const CAABox bounds = GetModelData()->GetBounds(GetTransform());
      const CAABox playerBounds = player.GetBoundingBox();
      if (bounds.DoBoundsOverlap(playerBounds)) {
        const float threshold = 0.6f * GetModelData()->GetScale().GetX();
        float maxDistance = 0.f;
        CVector3f maxDeviation = CVector3f::skZeroVector;
        const CVector3f predicted = PredictMotion(mgr, dt).GetTranslation();
        for (auto it = xb1c_.begin(); it != xb1c_.end(); ++it) {
          const rstl::optional_object< CVector3f > deviation =
              mCollisionActorManager->GetCollisionActorOffsetFromLocatorPosition(mgr, *it);
          if (deviation.valid()) {
            const CVector3f delta = *deviation + predicted;
            const float distance = delta.Magnitude();
            if (distance > maxDistance) {
              maxDeviation = delta;
              maxDistance = distance;
            }
          }
        }
        if (maxDistance > threshold) {
          const float penetration = maxDistance - threshold;
          const CVector3f delta = GetTranslation() - player.GetTranslation();
          const float projection =
              CVector3f::Dot(delta, penetration * maxDeviation.AsNormalized()) / delta.MagSquared();
          CVector3f direction = GetTransform().TransposeRotate(delta * projection);
          if (direction.MagSquared() > 0.2f * 0.2f) {
            direction = 0.2f * direction.AsNormalized();
          }
          const CVector3f impulse = GetMoveToORImpulseWR(mgr, direction, dt);
          ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
        }
      }
    }
  }
}

CPathFindSearchAdapterMP1* CIceSheegothMP1::GetSearchPath() {
  return mPathFindMode == kPFM_Normal ? &mPathSearch : &mApproachSearch;
}

CIceSheegothMP1::~CIceSheegothMP1() {}

void* CIceSheegothMP1::TypesMatch(int type) const {
  if (type == kTI_CIceSheegothMP1) {
    return const_cast< CIceSheegothMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CIceSheegothMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

void CIceSheegothMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f xf = GetLctrTransform(node);
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    CVector3f targetPos = ProjectileInfo()->PredictInterceptPos(
        mgr, xf.GetTranslation(), aimPos, *GameLogicMP1(mgr).GetPlayer(), true, dt);
    const CVector3f forward = GetTransform().GetColumn(2);
    const CVector3f delta = targetPos - xf.GetTranslation();
    if (CVector3f::GetAngleDiff(forward, delta) > CMath::Deg2Rad(60.f)) {
      if (delta.IsNormalizable()) {
        const CVector3f direction =
            CVector3f::Slerp(forward, delta.AsNormalized(), CRelAngle::FromDegrees(60.f));
        targetPos = xf.GetTranslation() + direction * delta.Magnitude();
      } else {
        targetPos = xf.GetTranslation() + xf.GetColumn(2) * delta.Magnitude();
      }
    }
    const CTransform4f launchXf =
        CTransform4f::LookAt(xf.GetTranslation(), targetPos, CVector3f::skUpVector, 1.9073486e-06f);
    LaunchProjectile(launchXf, mgr, 4, CWeaponMP1::kPA_None, false,
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false);
    const float consumed = (1.f / 3.f) * mData.GetX170();
    x974_ = CMath::NeonMax(x974_ - consumed, 0.f);
    if (xb28_3_ && !ShouldSpecialAttack(mgr, 0.f)) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    }
    handled = true;
    break;
  }
  case kUE_ScreenShake:
    ProcessStompGround(mgr);
    handled = true;
    break;
  case kUE_BecomeShootThrough:
    SetShootThrough(mgr);
    handled = true;
    break;
  case kUE_DamageOn:
    if (xb28_2_) {
      if (CFlameThrowerMP1* flame =
              static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
        flame->Fire(GetTransform(), mgr, false);
      }
    }
    break;
  case kUE_DamageOff:
    if (xb28_2_) {
      if (CFlameThrowerMP1* flame =
              static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
        flame->Reset(mgr, false);
      }
    }
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

CVector3f CIceSheegothMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (GetBodyCtrl()->GetLocomotionType() != pas::kLT_Crouch) {
    if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
      CVector3f pos = CVector3f::skZeroVector;
      for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
        if (const CCollisionActorMP1* actor =
                TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
          pos += actor->GetTranslation();
        }
      }
      if (pos.IsNonZero()) {
        pos *= 1.f / static_cast< float >(mGillColliders.size());
        return pos;
      }
    } else if (mScanned || GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) ==
                               CPlayerStateMP1::kPV_Scan) {
      if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
              GameLogicMP1(mgr).GetObjectById(mMouthCollider))) {
        return actor->GetTranslation();
      }
    } else if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
                   GameLogicMP1(mgr).GetObjectById(mIceShardsCollider))) {
      return actor->GetTranslation();
    }
  }
  return CPatternedMP1::GetAimPosition(mgr, dt);
}

const CDamageVulnerabilityMP1* CIceSheegothMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

const CDamageVulnerabilityMP1*
CIceSheegothMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2, const CVector3f& p3,
                                        const CDamageInfoMP1& p4) const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

bool CIceSheegothMP1::InMaxRange(CStateManager& mgr, float arg) {
  if (mData.GetX1f0_24()) {
    return true;
  }
  return CPatternedMP1::InMaxRange(mgr, arg);
}

bool CIceSheegothMP1::ShotAt(CStateManager& mgr, float p2) { return GetWasHit(); }

bool CIceSheegothMP1::TooClose(CStateManager& mgr, float p2) {
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    return delta.GetY() < 0.f && delta.MagSquared() < x978_;
  }
  return false;
}

bool CIceSheegothMP1::OffLine(CStateManager& mgr, float p2) {
  SetPathFindMode(kPFM_Normal);
  return PathShagged(mgr, 0.f);
}

bool CIceSheegothMP1::LostInterest(CStateManager& mgr, float p2) {
  return mInterestTimer >= mData.GetMaxInterestTime();
}

bool CIceSheegothMP1::Leash(CStateManager& mgr, float p2) {
  const CVector3f delta = mLatestLeashPosition - GetTranslation();
  if (delta.MagSquared() > mLeashRadius * mLeashRadius) {
    const CVector3f playerDelta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    return playerDelta.MagSquared() > mPlayerLeashRadius * mPlayerLeashRadius &&
           mCurPlayerLeashTime > mPlayerLeashTime;
  }
  return false;
}

bool CIceSheegothMP1::ShouldAttack(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (GetAreaId() == player.GetAreaId() && !mData.GetX1f0_24() && !player.GetFrozenState()) {
    const CVector3f aim = player.GetAimPosition(mgr, 0.f);
    const CVector3f delta = aim - GetTranslation();
    const float distanceSquared = delta.MagSquared();
    if ((mAttackTimeLeft <= 0.f && x960_ <= 0.f) ||
        distanceSquared <= mMinAttackRange * mMinAttackRange) {
      const float range = BodyCtrl()->GetBodyStateInfo().GetMaxSpeed() * mData.GetX1d8();
      if (range * range > distanceSquared && !ShouldTurn(mgr, CMath::Deg2Rad(15.f))) {
        const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
        const CVector3f mouth = mouthXf.GetTranslation();
        return !IsPatternObstructed(mgr, mouth, aim);
      }
    }
  }
  return false;
}

bool CIceSheegothMP1::ShouldSpecialAttack(CStateManager& mgr, float p2) {
  if (GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId() && mAttackTimeLeft <= 0.f &&
      x974_ >= (1.f / 3.f) * mData.GetX170() && AllowSpecialAttackByChance()) {
    const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
    const CVector3f mouth = mouthXf.GetTranslation();
    const CVector3f delta = aim - mouth;
    if (delta.MagSquared() >= mMinAttackRange * mMinAttackRange &&
        !ShouldTurn(mgr, CMath::Deg2Rad(15.f)) && !IsPatternObstructed(mgr, mouth, aim)) {
      return true;
    }
  }
  return false;
}

bool CIceSheegothMP1::ShouldDoubleSnap(CStateManager& mgr, float p2) {
  if (GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId() && x958_ <= 0.f) {
    SetPathFindMode(kPFM_Approach);
    const CVector3f delta = mLastDest - GetTranslation();
    return PathShagged(mgr, 0.f) ||
           mApproachSearch.GetCurrentWaypoint() >= mApproachSearch.GetWaypoints().size() - 1 ||
           delta.MagSquared() < 81.f;
  }
  return false;
}

bool CIceSheegothMP1::ShouldFire(CStateManager& mgr, float p2) {
  if (GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId() && mAttackTimeLeft <= 0.f) {
    const CVector3f pos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
    const CVector3f mouth = mouthXf.GetTranslation();
    const CVector3f delta = pos - mouth;
    const CVector3f& translation = GetTranslation();
    const float playerHeight = pos.GetY() - translation.GetY();
    const float mouthHeight = mouth.GetY() - translation.GetY();
    if (delta.MagSquared() <= mMaxAttackRange * mMaxAttackRange &&
        __builtin_fabsf(playerHeight) < mouthHeight && !ShouldTurn(mgr, CMath::Deg2Rad(15.f))) {
      return !IsPatternObstructed(mgr, mouth, pos);
    }
  }
  return false;
}

bool CIceSheegothMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const float angle = arg == 0.f ? CMath::Deg2Rad(45.f) : arg;
  const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  const CVector3f& delta = aim - GetTranslation();
  const CVector2f target(delta.GetX(), delta.GetZ());
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f forward(front.GetX(), front.GetZ());
  return CVector2f::GetAngleDiff(forward, target) > angle;
}

bool CIceSheegothMP1::ShouldFlinch(CStateManager& mgr, float p2) { return xb29_1_ && x97c_ > 0.f; }

bool CIceSheegothMP1::AggressionCheck(CStateManager& mgr, float p2) {
  if (IsAlive() && !xb28_6_ && IsEnraged(mgr)) {
    return true;
  }
  return false;
}

bool CIceSheegothMP1::InPosition(CStateManager& mgr, float p2) {
  const CVector3f delta = mLastDest - GetTranslation();
  return delta.MagSquared() < 81.f;
}

bool CIceSheegothMP1::InDetectionRange(CStateManager& mgr, float arg) {
  const bool spotted = mShotAt;
  if (!spotted) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    const float factor = arg > 0.f ? arg : 1.f;
    const float range = factor * mDetectionRange;
    if (delta.MagSquared() < range * range) {
      if (mDetectionHeightRange > 0.f) {
        return delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange;
      }
      return true;
    }
  }
  return spotted;
}

bool CIceSheegothMP1::SpotPlayer(CStateManager& mgr, float arg) {
  const bool spotted = mShotAt;
  return spotted ? spotted : CPatternedMP1::SpotPlayer(mgr, arg);
}

bool CIceSheegothMP1::AnimOver(CStateManager& mgr, float p2) { return mState == 4; }

void CIceSheegothMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  CPatternedMP1::Patrol(mgr, msg, arg);
}

void CIceSheegothMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb28_2_ = true;
    xb29_1_ = true;
    xb29_3_ = false;
    mInterestTimer = 0.f;
    EnableGillDamage(mgr, true);
    break;
  case kStateMsg_Update: {
    const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mState = 3;
        mSpeed = 2.f * x94c_;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCProjectileAttackCmdMP1(pas::kS_Two, target, false));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mState = 4;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    mSpeed = x94c_;
    if (!IsEnraged(mgr)) {
      mAttackTimeLeft = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    }
    if (CFlameThrowerMP1* flame =
            static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
      flame->Reset(mgr, false);
    }
    EnableGillDamage(mgr, false);
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    xb29_1_ = false;
    xb28_2_ = false;
    break;
  }
}

void CIceSheegothMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb28_5_ = xb28_1_ = true;
    mDestPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, msg, dt);
    ExtendTouchBounds(mgr, skChargingBounds);
    x95c_ = 0.f;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      x95c_ += dt;
      if (x95c_ < mData.GetX1d8()) {
        if (!xb28_5_) {
          mState = 3;
          xb28_5_ = true;
          const pas::ESeverity severity =
              GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() ==
                      CPlayerMP1::kMS_Morphed
                  ? pas::kS_Two
                  : pas::kS_One;
          BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(severity));
        } else {
          const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
          const CVector3f delta =
              GameLogicMP1(mgr).GetPlayer()->GetTranslation() - mouthXf.GetTranslation();
          const CVector3f forward = GetTransform().GetColumn(2);
          if (CVector3f::Dot(forward, delta) > 0.f) {
            SetPathFindMode(kPFM_Normal);
            if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
              CPatternedMP1::PathFind(mgr, msg, dt);
            } else {
              mState = 4;
            }
          } else {
            mState = 4;
          }
        }
      } else {
        mState = 4;
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mState = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    if (!IsEnraged(mgr)) {
      mAttackTimeLeft = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    }
    ExtendTouchBounds(mgr, CVector3f::skZeroVector);
    xb28_1_ = xb28_5_ = false;
    x960_ = mData.GetX1dc();
    x95c_ = 0.f;
    break;
  }
  mInterestTimer = 0.f;
}

void CIceSheegothMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    mInterestTimer = 0.f;
    xb28_3_ = true;
    xb29_3_ = false;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_LoopAttack) {
        mState = 3;
        mSpeed = 2.f * x94c_;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopAttackCmdMP1(pas::kLAT_Zero, true));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_LoopAttack) {
        mState = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    if (!IsEnraged(mgr)) {
      mAttackTimeLeft = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    }
    xb28_3_ = false;
    mSpeed = x94c_;
    break;
  }
}

void CIceSheegothMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb28_4_ = xb28_5_ = true;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mState = 3;
      } else if (IsOnGround()) {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Zero));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mState = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    if (!IsEnraged(mgr) || !TooClose(mgr, 0.f)) {
      x958_ = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    }
    xb28_4_ = xb28_5_ = false;
    break;
  }
}

void CIceSheegothMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mShotAt = false;
    xb29_4_ = false;
    mInterestTimer = 0.f;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    StartHeadTracking();
    UpdateAttackPosition(mgr, mDestPos);
    SetPathFindMode(kPFM_Normal);
    if (!mData.GetX1f0_24()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update: {
    SetPathFindMode(kPFM_Normal);
    if (!mData.GetX1f0_24() && GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) &&
        mPathSearch.GetCurrentWaypoint() < mPathSearch.GetWaypoints().size() - 1) {
      CPatternedMP1::PathFind(mgr, msg, dt);
      mInterestTimer = 0.f;
      const CVector3f forward = GetTransform().GetColumn(2);
      const CVector3f move = BodyCtrl()->CommandMgr().GetMoveVector();
      if (CVector3f::Dot(forward, move) < 0.f && move.IsNormalizable()) {
        BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, move.AsNormalized(), 1.f));
      }
    } else {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      if (PredictShouldTurn(mgr, CMath::Deg2Rad(15.f)) && delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    const float speedScale =
        BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Turn ? 2.f : 1.f;
    mSpeed = speedScale * x94c_;
    break;
  }
  case kStateMsg_Deactivate:
    StopHeadTracking();
    mSpeed = x94c_;
    break;
  }
}

void CIceSheegothMP1::Approach(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    StartHeadTracking();
    UpdateAttackPosition(mgr, mDestPos);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
    if (!xb29_3_) {
      BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    }
    xb29_0_ = !mData.GetX1f0_24();
    xb29_4_ = true;
    mLastDest = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    mLastDest.SetY(GetTranslation().GetY());
    break;
  case kStateMsg_Update: {
    SetPathFindMode(kPFM_Approach);
    if (xb29_0_) {
      mDestPos = mLastDest;
      if (mApproachSearch.FindClosestReachablePoint(GetTranslation(), mDestPos) ==
          CPathFindSearchMP1::kR_Success) {
        const CVector3f delta = mDestPos - GetTranslation();
        if (delta.MagSquared() < 81.f) {
          mDestPos = GetTranslation();
        }
        mLastDest = mDestPos;
        CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
        if (!xb29_3_) {
          BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        }
      }
      xb29_0_ = false;
    }
    if (xb29_3_ && GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) &&
        mApproachSearch.GetCurrentWaypoint() < mApproachSearch.GetWaypoints().size() - 1) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      if (PredictShouldTurn(mgr, CMath::Deg2Rad(15.f)) && delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    xb29_3_ = true;
    const float speedScale =
        GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Turn ? 2.f : 1.f;
    mSpeed = speedScale * x94c_;
    break;
  }
  case kStateMsg_Deactivate:
    StopHeadTracking();
    SetPathFindMode(kPFM_Normal);
    mSpeed = x94c_;
    break;
  }
}

void CIceSheegothMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SetWasHit(false);
    if (HasPatrolPath(mgr, 0.f)) {
      CPatternedMP1::Patrol(mgr, msg, dt);
      UpdateDest(mgr);
    } else {
      SetDestPos(mLatestLeashPosition);
    }
    mLastDest = mDestPos;
    const CVector3f arrival = mSteeringBehaviors.Arrival(*this, mLastDest, 15.f);
    if (GetSearchPath() != nullptr) {
      SetPathFindMode(kPFM_Normal);
      CPatternedMP1::PathFind(mgr, msg, dt);
      const CVector3f move = BodyCtrl()->CommandMgr().GetMoveVector();
      if (move.IsNormalizable()) {
        BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        const float speed = arrival.Magnitude();
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(speed * move.AsNormalized(), CVector3f::skZeroVector, 1.f));
      }
    } else {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
    }
    break;
  }
  case kStateMsg_Update: {
    const CVector3f arrival = mSteeringBehaviors.Arrival(*this, mLastDest, 15.f);
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
      SetPathFindMode(kPFM_Normal);
      CPatternedMP1::PathFind(mgr, msg, dt);
      const CVector3f move = BodyCtrl()->CommandMgr().GetMoveVector();
      if (move.IsNormalizable()) {
        BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        const float speed = arrival.Magnitude();
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(speed * move.AsNormalized(), CVector3f::skZeroVector, 1.f));
      }
    } else {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
    }
    break;
  }
  }
}

void CIceSheegothMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    x938_ = GetTransform().GetColumn(2);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
        mState = 3;
        SendScriptMsgs(kSS_Attack, mgr, kSM_None);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(mData.GetX1f0_25() ? pas::kGType_Eight : pas::kGType_Zero, -1));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mState = 4;
      }
      break;
    }
    break;
  }
  mInterestTimer = 0.f;
}

void CIceSheegothMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 1;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 1: {
      const CVector3f& home = mLatestLeashPosition;
      const CVector3f delta = home - GetTranslation();
      if (delta.MagSquared() <= 1.f) {
        mState = 2;
      } else {
        const CVector3f arrival = mSteeringBehaviors.Arrival(*this, home, 15.f);
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
      }
      break;
    }
    case 2: {
      const CVector3f forward = GetTransform().GetColumn(2);
      if (CVector3f::GetAngleDiff(forward, x938_) > 5.f * (CMath::skPi / 180.f)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, x938_, 1.f));
      } else {
        mState = 0;
      }
      break;
    }
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        mState = 3;
        BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_One, -1));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mState = 4;
      }
      break;
    }
    break;
  }
}

void CIceSheegothMP1::Crouch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                   CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    mInterestTimer = mData.GetMaxInterestTime();
    SetWasHit(false);
    break;
  case kStateMsg_Deactivate:
    AddMaterial(kMT_Orbit, kMT_Target, mgr);
    break;
  }
}

void CIceSheegothMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb29_1_ = true;
    EnableMouthDamage(mgr, true);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Taunt) {
        mState = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_Zero));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Taunt) {
        mState = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    EnableMouthDamage(mgr, false);
    xb29_1_ = false;
    break;
  }
}

void CIceSheegothMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb28_6_ = true;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        mState = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_Three, -1));
      }
      break;
    case 3:
      if (BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mState = 4;
      }
      break;
    }
    break;
  }
}

void CIceSheegothMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    StartHeadTracking();
    UpdateAttackPosition(mgr, mDestPos);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    break;
  case kStateMsg_Update:
    if (PredictShouldTurn(mgr, CMath::Deg2Rad(15.f))) {
      const float speed = GetAnimationData()->GetPlaybackRate();
      const CVector3f aim =
          GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, speed > 0.f ? 1.25f / speed : 0.f);
      CVector3f delta = aim - GetTranslation();
      delta.SetY(0.f);
      if (delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    {
      const float speedScale =
          BodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Turn ? 2.f : 1.f;
      mSpeed = speedScale * x94c_;
    }
    break;
  case kStateMsg_Deactivate:
    StopHeadTracking();
    mSpeed = x94c_;
    break;
  }
}

void CIceSheegothMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    xb29_1_ = true;
    EnableGillDamage(mgr, true);
    EnableMouthDamage(mgr, true);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_KnockBack) {
        mState = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(x980_, pas::kS_One));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_KnockBack) {
        mState = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    EnableGillDamage(mgr, true);
    EnableMouthDamage(mgr, true);
    xb29_1_ = false;
    break;
  }
}

bool CIceSheegothMP1::IsEnraged(CStateManager& mgr) const {
  const CHealthInfoMP1* info = GetHealthInfo(mgr);
  if (info != nullptr) {
    return info->GetHP() < 0.3f * mMaxHp;
  }
  return false;
}

void CIceSheegothMP1::AttractProjectiles(CStateManager& mgr) {
  if (IsAlive()) {
    const float radius = mData.GetX14();
    const CVector3f pos = GetTranslation();
    const CVector3f max = pos + CVector3f(radius, radius, radius);
    CVector3f min = pos;
    min -= CVector3f(radius, radius, radius);
    const CAABox projBox((CVector3f(min)), CVector3f(max));
    const CMaterialFilterMP1 projFilter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile));
    rstl::reserved_vector< TUniqueId, 1024 > projNearList;
    GameLogicMP1(mgr).BuildNearList(projNearList, projBox, projFilter, nullptr);
    if (!projNearList.empty()) {
      const CVector3f attractionPos = GetEnergyAttractionPos(mgr);
      const CAABox charBox((CVector3f(min)), CVector3f(max));
      const CMaterialFilterMP1 charFilter =
          CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
      rstl::reserved_vector< TUniqueId, 1024 > charNearList;
      GameLogicMP1(mgr).BuildNearList(charNearList, charBox, charFilter, nullptr);
      for (auto it = projNearList.begin(); it != projNearList.end(); ++it) {
        if (CGameProjectileMP1* const projectile =
                TCastToPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
          if (ShouldAttractProjectile(*projectile, mgr)) {
            const CVector3f delta = attractionPos - projectile->GetTranslation();
            CProjectileWeaponMP1& weapon = projectile->Projectile();
            if (projectile->GetVelocity().IsNormalizable() &&
                weapon.GetVelocity().IsNormalizable() &&
                IsClosestSheegoth(mgr, charNearList, projectile->GetTranslation())) {
              const float dist = delta.Magnitude();
              const CVector3f b = projectile->GetTranslation() +
                                  (0.5f * dist) * projectile->GetTransform().GetColumn(2);
              const CVector3f c = attractionPos + CVector3f(-0.f, dist * 0.4f * 0.4f, 0.f);
              CVector3f p1 =
                  CMath::GetBezierPoint(projectile->GetTranslation(), b, c, attractionPos, 0.333f);
              const CVector3f p2 =
                  CMath::GetBezierPoint(projectile->GetTranslation(), b, c, attractionPos, 0.666f);
              const float length1 = (p1 - projectile->GetTranslation()).Magnitude();
              const float length2 = (p2 - p1).Magnitude();
              const float length = length1 + length2 + (attractionPos - p2).Magnitude();
              const float step = projectile->GetVelocity().Magnitude();
              const CVector3f p3 = CMath::GetBezierPoint(projectile->GetTranslation(), b, c,
                                                         attractionPos, step / length);
              const CVector3f look = p3 - projectile->GetTranslation();
              if (look.IsNormalizable()) {
                CTransform4f xf(CTransform4f::LookAt(CVector3f::skZeroVector, look,
                                                     CVector3f::skUpVector, 1.9073486e-06f));
                xf.Orthonormalize();
                weapon.SetWorldSpaceOrientation(xf);
                const CVector3f& oldVelocity = weapon.GetVelocity();
                const CVector3f direction = weapon.GetVelocity().AsNormalized();
                const CVector3f velocity = oldVelocity * (1.f - 0.6f) + direction * 0.8f * 0.6f;
                weapon.SetVelocity(velocity);
              }
            }
          }
        }
      }
    }
  }
}

bool CIceSheegothMP1::IsClosestSheegoth(CStateManager& mgr,
                                        const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                                        const CVector3f& pos) const {
  CVector3f delta = pos - GetTranslation();
  const float distanceSquared = delta.MagSquared();
  for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
    const CIceSheegothMP1* sheegoth =
        TCastToConstPtr< CIceSheegothMP1 >(GameLogicMP1(mgr).GetObjectById(*it));
    if (sheegoth && sheegoth->GetUniqueId() != GetUniqueId()) {
      delta = pos - sheegoth->GetTranslation();
      if (delta.MagSquared() < distanceSquared) {
        return false;
      }
    }
  }
  return true;
}

bool CIceSheegothMP1::ShouldAttractProjectile(const CGameProjectileMP1& projectile,
                                              const CStateManager& mgr) const {
  const EWeaponType type = projectile.GetType();
  const bool canAttract =
      type != kWT_Missile && type != kWT_Plasma &&
      (!projectile.GetCurrentDamageInfo().GetWeaponMode().IsComboed() || type != kWT_Power);
  const CActorMP1* owner =
      static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(projectile.GetOwnerId()));
  if (canAttract && owner) {
    if (!TCastToPtr< CIceSheegothMP1 >(const_cast< CActorMP1* >(owner)) &&
        projectile.GetAreaId() == GetAreaId()) {
      const CVector3f attractionPos = GetTranslation() + GetTransform().Rotate(mData.GetX8());
      const CVector3f delta = projectile.GetTranslation() - owner->GetTranslation();
      if (type == kWT_Wave && !projectile.GetCurrentDamageInfo().GetWeaponMode().IsCharged() &&
          !projectile.GetCurrentDamageInfo().GetWeaponMode().IsComboed() &&
          delta.MagSquared() < 100.f) {
        return false;
      }
      const CVector3f toProjectile = projectile.GetTranslation() - attractionPos;
      const CVector3f target(toProjectile.GetX(), 0.f, toProjectile.GetZ());
      const CVector3f forward = GetTransform().GetColumn(2);
      if (CVector3f::GetAngleDiff(forward, target) < mData.GetX4() ||
          CVector3f::GetAngleDiff(-forward, target) < mData.GetX0()) {
        return !mData.GetX2ec_2() ||
               !(CVector3f::Dot(toProjectile, projectile.GetVelocity()) > 0.f);
      }
    }
  }
  return false;
}

CVector3f CIceSheegothMP1::GetEnergyAttractionPos(CStateManager& mgr) const {
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mIceShardsCollider))) {
    return actor->GetTranslation();
  }
  return GetTranslation();
}

void CIceSheegothMP1::UpdateAILogicTimers(float dt) {
  const float scale = xb29_4_ ? 2.f : 1.f;
  if (mAttackTimeLeft > 0.f) {
    mAttackTimeLeft -= scale * dt;
  }
  if (x960_ > 0.f) {
    x960_ -= dt;
  }
  if (x97c_ > 0.f) {
    x97c_ -= dt;
  }
  if (x958_ > 0.f) {
    x958_ -= dt;
  }
  if (mInterestTimer < mData.GetMaxInterestTime()) {
    mInterestTimer += dt;
  }
}

void CIceSheegothMP1::UpdateAttackPosition(CStateManager& mgr, CVector3f& pos) {
  pos = GetTranslation();
  if (mAttackTimeLeft <= 0.f) {
    pos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f delta = GetTranslation() - pos;
    if (delta.IsNormalizable()) {
      const float range = mMinAttackRange;
      pos += range * delta.AsNormalized();
    }
  }
}

void CIceSheegothMP1::AddCollisionList(const CIceSheegothMP1::SJointInfo* joints, int count,
                                       rstl::vector< SJointCollisionDescriptionMP1 >& out) {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId from = animData.GetLocatorSegId(rstl::string_l(joints[i].from));
    const CSegId to = animData.GetLocatorSegId(rstl::string_l(joints[i].to));
    if (from.IsValid() && to.IsValid()) {
      const SJointCollisionDescriptionMP1 desc =
          SJointCollisionDescriptionMP1::SphereSubdivideCollision(
              from, to, joints[i].radius, joints[i].separation,
              SJointCollisionDescriptionMP1::kOT_One, rstl::string_l(joints[i].from), 1000.f);
      out.push_back(desc);
    }
  }
}

void CIceSheegothMP1::AddSphereCollisionList(const CIceSheegothMP1::SSphereJointInfo* joints,
                                             int count,
                                             rstl::vector< SJointCollisionDescriptionMP1 >& out) {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId id = animData.GetLocatorSegId(rstl::string_l(joints[i].name));
    if (id.IsValid()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          id, joints[i].radius, rstl::string_l(joints[i].name), 1000.f);
      out.push_back(desc);
      xb1c_.push_back(id);
    }
  }
}

bool CIceSheegothMP1::IsMouthCollisionActor(const CCollisionActorMP1& actor) const {
  return actor.GetUniqueId() == mMouthCollider;
}

bool CIceSheegothMP1::IsGillCollisionActor(const CCollisionActorMP1& actor) const {
  for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
    if (*it == actor.GetUniqueId()) {
      return true;
    }
  }
  return false;
}

void CIceSheegothMP1::ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds) {
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& joint =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = joint.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->SetExtendedTouchBounds(bounds);
    }
  }
}

void CIceSheegothMP1::SetupHealthInfo(CStateManager& mgr) {
  CHealthInfoMP1* health = HealthInfo(mgr);
  mMaxHp = health->GetHP();
  for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      *actor->HealthInfo(mgr) = *health;
    }
  }
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollider))) {
    *actor->HealthInfo(mgr) = *health;
  }
  for (auto it = (xb04_.begin()); it != xb04_.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      *actor->HealthInfo(mgr) = *health;
    }
  }
}

void CIceSheegothMP1::UpdateHealthInfo(CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }
  float damage = 0.f;
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollider))) {
    damage = CMath::FastMax(damage, mMaxHp - actor->HealthInfo(mgr)->GetHP());
  }
  for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      damage = CMath::FastMax(damage, 4.f * (mMaxHp - actor->HealthInfo(mgr)->GetHP()));
    }
  }
  for (auto it = (xb04_.begin()); it != xb04_.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      damage = CMath::FastMax(damage, mMaxHp - actor->HealthInfo(mgr)->GetHP());
    }
  }
  const float hp = HealthInfo(mgr)->GetHP();
  HealthInfo(mgr)->SetHP(hp - damage);
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    xb28_2_ = true;
  } else {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollider))) {
      actor->HealthInfo(mgr)->SetHP(mMaxHp);
    }
    for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
        actor->HealthInfo(mgr)->SetHP(mMaxHp);
      }
    }
    for (auto it = (xb04_.begin()); it != xb04_.end(); ++it) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
        actor->HealthInfo(mgr)->SetHP(mMaxHp);
      }
    }
  }
}

void CIceSheegothMP1::UpdateSteeringBlendSpeed(float dt) {
  const float target = x95c_ > 0.f ? 1.f : x944_;
  if (target > x948_) {
    x948_ = rstl::min_val(target, x948_ + 2.f * dt);
  } else if (target < x948_) {
    x948_ = rstl::max_val(x948_ - 2.f * dt, target);
  }
  BodyCtrl()->CommandMgr().SetSteeringSpeedRange(x948_, x948_);
}

bool CIceSheegothMP1::PredictShouldTurn(const CStateManager& mgr, float minAngle) const {
  const float speed = GetAnimationData()->GetPlaybackRate();
  const CVector3f aim =
      GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, speed > 0.f ? 1.25f / speed : 0.f);
  const CVector3f& delta = aim - GetTranslation();
  const CVector2f target(delta.GetX(), delta.GetZ());
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f forward(front.GetX(), front.GetZ());
  return CVector2f::GetAngleDiff(forward, target) > minAngle;
}

bool CIceSheegothMP1::AllowSpecialAttackByChance() const {
  if (xb28_3_) {
    return true;
  }
  return xb29_2_;
}

void CIceSheegothMP1::AbsorbEnergy(float damage, CStateManager& mgr) {
  x974_ = CMath::Clamp(0.f, x974_ + damage, mData.GetX170());
  float threshold = (1.f / 3.f) * mData.GetX170();
  if (threshold > 0.f) {
    const float chance = x974_ / (3.f * threshold);
    xb29_2_ = Area()->Random().Float() <= chance;
  } else {
    xb29_2_ = true;
  }
}

void CIceSheegothMP1::SetShootThrough(CStateManager& mgr) {
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& joint =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = joint.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
}

void CIceSheegothMP1::EnableGillDamage(CStateManager& mgr, bool enabled) {
  const CDamageVulnerabilityMP1 vulnerability =
      enabled ? mData.GetX18() : CDamageVulnerabilityMP1::sImmuneVulnerability;
  for (auto it = (mGillColliders.begin()); it != mGillColliders.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      actor->SetDamageVulnerability(vulnerability);
    }
  }
}

void CIceSheegothMP1::EnableMouthDamage(CStateManager& mgr, bool enabled) {
  const CDamageVulnerabilityMP1 vulnerability = enabled ? mData.GetXe8() : mMouthVulnerability;
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollider))) {
    actor->SetDamageVulnerability(vulnerability);
  }
}

void CIceSheegothMP1::ReDirectDamage(CStateManager& mgr, TUniqueId id) {
  if (const CWeaponMP1* weapon =
          TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
    CDamageInfoMP1 damage = weapon->GetCurrentDamageInfo();
    damage.SetRadius(0.f);
    GameLogicMP1(mgr).ApplyDamage(mgr, id, mMouthCollider, weapon->GetOwnerId(), damage,
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
  }
}

CAABox CIceSheegothMP1::GetSortingBounds(const CStateManager& mgr) const {
  const CAABox bounds = CActorMP1::GetSortingBounds(mgr);
  const CVector3f center = bounds.GetCenterPoint();
  const CVector3f offset = 0.125f * (bounds.GetMaxPoint() - bounds.GetMinPoint());
  return CAABox(center - offset, center + offset);
}

float CIceSheegothMP1::GetGravityConstant() const { return kGravityAccel * 10.f; }

CProjectileInfoMP1* CIceSheegothMP1::ProjectileInfo() { return &mProjectileInfo; }
