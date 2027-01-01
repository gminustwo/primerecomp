#include "MetroidPrime/Enemies/CBabygothMP1.hpp"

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
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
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
#include "MetroidPrime/ScriptLoader/SLdrBabygothMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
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

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

const CVector3f CBabygothMP1::skChargingBounds(0.1f, 0.1f, 0.1f);

const CBabygothMP1::SSphereJointInfo CBabygothMP1::skSphereJointList[] = {
    {"L_knee", 1.2f}, {"R_knee", 1.2f},    {"LCTR_SHEMOUTH", 1.7f},
    {"Pelvis", 1.2f}, {"butt_LCTR", 0.9f},
};

const char* const CBabygothMP1::skpMouthDamageJoint = "LCTR_SHEMOUTH";
const char* const CBabygothMP1::skpShellDamageJoint1 = "Pelvis";
const char* const CBabygothMP1::skpShellDamageJoint2 = "butt_LCTR";

// From x3b0_ to mShellCrackSfx the names of the properties are off by one and more.
CBabygothDataMP1::CBabygothDataMP1(const SLdrBabygothMP1& properties)
: mFireballAttackTime(properties.mFireballAttackTime)
, mFireballAttackTimeVariance(properties.mFireballAttackTimeVariance)
, mFireballWeapon(properties.mFireballWeapon)
, mFireballDamage(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mFireballDamage))
, mAttackContactDamage(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mAttackContactDamage))
, mFireBreathWeapon(properties.x310_)
, mFireBreathRes(properties.x320_)
, x98_(properties.x330_)
, xa8_(properties.x340_)
, mFireBreathDamage(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mFireBreathDamage))
, mMouthVulnerabilities(
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mMouthVulnerabilities))
, mShellVulnerabilities(
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mShellVulnerabilities))
, x1b8_(properties.x3b0_)
, mNoShellModel(properties.x360_)
, mCrackOneModel(properties.x590_)
, mCrackTwoModel(properties.mShellHitPoints)
, mShellHitPoints(properties.mShellCrackSfx)
, mShellCrackSfx(properties.mIntermediateCrackParticle)
, mIntermediateCrackParticle(properties.mCrackOneParticle)
, mCrackOneParticle(properties.mCrackTwoParticle)
, mCrackTwoParticle(properties.mDestroyShellParticle)
, mDestroyShellParticle(properties.x3b0_)
, mCrackOneSfx(properties.mCrackOneSfx)
, mCrackTwoSfx(properties.mCrackTwoSfx)
, mDestroyShellSfx(properties.mDestroyShellSfx)
, mTimeUntilAttack(properties.mTimeUntilAttack)
, mAttackCooldownTime(properties.mAttackCooldownTime)
, mInterestTime(properties.mInterestTime)
, mFrozenState(properties.x3f0_, properties.x400_, properties.x410_, properties.x420_) {}

CBabygothMP1::CBabygothMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
                           const CActorParametersMP1& actParms, const CBabygothDataMP1& data)
: CPatternedMP1(kPA_Babygoth, kFT_Zero, info, xf, model, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Medium)
, mStateProg(-1)
, mShellState(kSCS_Default)
, mData(data)
, mTeamMgr(kInvalidUniqueId)
, mPathSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mApproachPathSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mPathFindMode(kPFM_Normal)
, mBackupDestPos(CVector3f::skZeroVector)
, mInitialFaceDir(CVector3f::skZeroVector)
, mInitialSpeed(mSpeed)
, mStepBackwardDist(0.f)
, mAttackTimeLeft(0.f)
, mAttackTimer(0.f)
, mAttackCooldownTimeLeft(0.f)
, mFireballAttackTimeLeft(0.f)
, mInterestTimer(0.f)
, mBodyHP(0.f)
, mTimeSinceTargetInFluid(1000.f)
, mLookTracking(*this, 70.f, 40.f, string_hashed_case_l("HeadAimGrid"),
                string_hashed_case_l("HeadAim.X"), string_hashed_case_l("HeadAim.Y"),
                string_hashed_case_l("neck_stabilizer_bind"), 1.f)
, mCollisionActorManager(nullptr)
, mIceProjectile(data.GetFireballResID(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                 data.GetFireballDamage())
, mFlameThrower(kInvalidUniqueId)
, mFlameThrowerDesc(
      data.GetFireBreathWeapon() == gkInvalidAssetId
          ? NParticleUtilsMP1::build_weapon_description_by_name("FlameThrower")
          : NParticleUtilsMP1::build_weapon_description(
                data.GetFireBreathWeapon(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mBodyVulnerability(pInfo.GetDamageVulnerability())
, mMouthLocator(CSegId())
, mMouthCollisionActor(kInvalidUniqueId)
, mShellHitPoints(data.GetShellHitPoints())
, mCrackOneParticle(NParticleUtilsMP1::build_gen_description(
      data.GetCrackOneParticle(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mCrackTwoParticle(NParticleUtilsMP1::build_gen_description(
      data.GetCrackTwoParticle(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mDestroyShellParticle(NParticleUtilsMP1::build_gen_description(
      data.GetDestroyShellParticle(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mIntermediateCrackParticle(data.GetIntermediateCrackParticle() == gkInvalidAssetId
                                 ? rstl::optional_object< TLockedToken< CGenDescription > >()
                                 : rstl::optional_object< TLockedToken< CGenDescription > >(
                                       NParticleUtilsMP1::build_gen_description(
                                           data.GetIntermediateCrackParticle(),
                                           GetOwnerGOC()->EntityGOC()->GetAreaAssetId())))
, mCrackSounds(TSoundAllocator(mCrackSoundMemory))
, mIsAlert(false)
, xa48_1_(false)
, mInProjectileAttack(false)
, xa48_3_(false)
, mPendingAttackContactDamage(false)
, mHasBeenEnraged(false)
, mHeardPlayerFire(false)
, mApproachNeedsPathSearch(true)
, mGettingUp(false)
, mShouldStepBackwards(false)
, mReadyForTeam(false)
, mLocomotionValid(false)
, mOnApproachPath(false)
, mObjectSpaceCollision(false) {
  mIceProjectile.Token().Lock();
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x82_0(false);
  KnockBackCtrl().SetLocomotionDuringElectrocution(true);
  KnockBackCtrl().SetEnableExplodeDeath(false);
  mStepBackwardDist = GetAnimationDistance(CPASAnimParmData(
                          pas::kAS_Step, CPASAnimParm::FromEnum(1), CPASAnimParm::FromEnum(0))) *
                      GetModelData()->GetScale().GetX();
  EnableDualRenderMode();
}

CBabygothMP1::~CBabygothMP1() {}

void CBabygothMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  PreventPlayerInterpenetration(mgr, dt);
  if (mReadyForTeam && !CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId())) {
    AddToTeam(mgr);
  }
  CPatternedMP1::Think(dt, mgr);
  if (GetBodyCtrl()->IsElectrocuting()) {
    mLookTracking.StopLookTracking();
  }
  UpdateAILogicTimers(dt);
  AnimationData()->PreRender(mgr);
  mLookTracking.UpdateLookTracking(mgr, dt);
  mCollisionActorManager->Update(dt, mgr,
                                 mObjectSpaceCollision ? CCollisionActorManagerMP1::kUO_ObjectSpace
                                                       : CCollisionActorManagerMP1::kUO_WorldSpace);
  mObjectSpaceCollision = true;
  UpdateHealthInfo(mgr);
  UpdateParticleEffects(dt, mgr);
  CheckShouldGetUp(mgr);
  CheckShouldWakeUp(mgr, dt);
  if (!IsAlive() && GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsDying()) {
    SetShootThrough(mgr);
  }

  if (GameLogicMP1(mgr).GetPlayer()->IsInFluid()) {
    mTimeSinceTargetInFluid = 0.f;
  } else {
    mTimeSinceTargetInFluid = CMath::FastMin(mTimeSinceTargetInFluid + dt, 1000.f);
  }

  while (!mCrackEffects.empty() &&
         GameLogicMP1(mgr).GetObjectById(mCrackEffects.front()) == nullptr) {
    mCrackEffects.pop();
  }
}

void CBabygothMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered: {
    if (!HasPatrolPath(mgr, 0.f)) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    }
    BodyCtrl()->Activate(mgr);
    SetupCollisionManager(mgr);
    CreateFlameThrower(mgr);
    const float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    const float speed =
        maxSpeed > 0.f
            ? GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk) / maxSpeed
            : 1.f;
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Clamped);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(0.f, speed);
    mMouthLocator = GetAnimationData()->GetLocatorSegId(rstl::string_l(skpMouthDamageJoint));
    break;
  }
  case kSM_Activate:
    mCollisionActorManager->SetActive(mgr, true);
    break;
  case kSM_Deactivate:
    mCollisionActorManager->SetActive(mgr, false);
    mObjectSpaceCollision = false;
    RemoveFromTeam(mgr);
    break;
  case kSM_Deleted:
    mCollisionActorManager->Destroy(mgr);
    if (mFlameThrower != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mFlameThrower);
      mFlameThrower = kInvalidUniqueId;
    }
    RemoveFromTeam(mgr);
    break;
  case kSM_Falling: {
    if (!GetBodyCtrl()->IsFrozen()) {
      const float weight = GetGravityConstant() * GetMass(mgr);
      SetConstantForceWR(mgr, CVector3f(-0.f, -weight, 0.f));
      mOnGround = false;
      RemoveMaterial(kMT_GroundCollider, mgr);
    }
    return;
  }
  case kSM_OnFloor:
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    mOnGround = true;
    AddMaterial(kMT_GroundCollider, mgr);
    return;
  case kSM_Alert:
    mIsAlert = true;
    break;
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathSearch.SetArea(logic->GetPathArea());
      mApproachPathSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    TrySetupModernPathFindSearch(mgr, mApproachPathSearch);
    if (mTeamMgr == kInvalidUniqueId) {
      mTeamMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
    }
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
          mIsAlert = true;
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
        if (weapon->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
          if (IsMouthCollisionActor(uid)) {
            TakeDamage(CVector3f::skZeroVector, 0.f);
          } else if (IsShellCollisionActor(uid)) {
            TakeDamage(CVector3f::skZeroVector, 0.f);
            if (mShellState != kSCS_Destroyed && mIntermediateCrackParticle.valid()) {
              CTransform4f xf = weapon->GetTransform();
              if (weapon->GetType() == kWT_Bomb || weapon->GetType() == kWT_PowerBomb) {
                const CVector3f offset =
                    CQuaternion::FromMatrix(GetTransform()).Transform(CVector3f(0.f, 2.75f, -0.5f));
                xf = GetTransform();
                xf.AddTranslation(offset);
              }
              xf.RotateLocalY(CRelAngle::FromRadians(CMath::skPi));

              // One at a time for who does it, and no more than there is room for.
              const TUniqueId source = actor->Get_x47c();
              bool playing = false;
              for (auto it = mCrackSounds.begin(); it != mCrackSounds.end();) {
                if (!it->second.IsValid() || !it->second.IsPlaying()) {
                  const auto gone = it;
                  ++it;
                  mCrackSounds.erase(gone);
                } else {
                  playing |= it->first == source;
                  ++it;
                }
              }
              if (!playing && mCrackSounds.size() != 10) {
                if (mCrackEffects.full()) {
                  const TUniqueId oldest = mCrackEffects.front();
                  mCrackEffects.pop();
                  GameLogicMP1(mgr).DeleteObjectRequest(oldest);
                }
                TUniqueId effect = kInvalidUniqueId;
                const CAudioHandle sound = StartCrackShellEffect(
                    mgr, *mIntermediateCrackParticle, xf, mData.GetShellCrackSfx(), false, effect);
                if (sound.IsValid()) {
                  mCrackSounds.insert(rstl::pair< TUniqueId, CAudioHandle >(source, sound));
                }
                if (effect != kInvalidUniqueId) {
                  mCrackEffects.push(effect);
                }
              }
            }
          }
          KnockBack(weapon->GetTransform().GetColumn(2), mgr, weapon->GetCurrentDamageInfo(),
                    weapon->GetCurrentDamageInfo().GetKnockBackPower(), true, false);
        }
      }
      mInterestTimer = 0.f;
      mIsAlert = true;
      GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    } else {
      ReDirectDamage(mgr, uid);
    }
    SetWasHit(true);
    break;
  case kSM_InvulnDamage:
    GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    SetWasHit(true);
    mInterestTimer = 0.f;
    mIsAlert = true;
    if (!TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      ReDirectDamage(mgr, uid);
    }
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorManager.get()) {
      mCollisionActorManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

const CDamageVulnerabilityMP1* CBabygothMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

const CDamageVulnerabilityMP1* CBabygothMP1::GetDamageVulnerability(TUniqueId, const CVector3f&,
                                                                    const CVector3f&,
                                                                    const CDamageInfoMP1&) const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

CVector3f CBabygothMP1::UpdateTeamPosition(const CStateManager&, const CTeamAiRoleMP1&,
                                           const CVector3f& aimPos) {
  CVector3f result = GetTranslation();
  CVector3f delta = GetTranslation() - aimPos;
  delta.SetY(0.f);
  if (delta.IsNormalizable()) {
    result = aimPos + delta.AsNormalized() * mMinAttackRange;
  }
  return result;
}

void CBabygothMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f xf = GetLctrTransform(node);
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    CVector3f targetPos = ProjectileInfo()->PredictInterceptPos(
        mgr, xf.GetTranslation(), aimPos, *GameLogicMP1(mgr).GetPlayer(), false, dt);
    const CVector3f forward = GetTransform().GetColumn(2);
    const CVector3f delta = targetPos - xf.GetTranslation();
    if (CVector3f::GetAngleDiff(forward, delta) > CMath::Deg2Rad(30.f)) {
      if (delta.IsNormalizable()) {
        const CVector3f direction =
            CVector3f::Slerp(forward, delta.AsNormalized(), CRelAngle::FromDegrees(30.f));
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
    handled = true;
    break;
  }
  case kUE_ScreenShake:
    handled = true;
    break;
  case kUE_BecomeShootThrough:
    SetShootThrough(mgr);
    handled = true;
    break;
  case kUE_DamageOn:
    if (mInProjectileAttack) {
      if (CFlameThrowerMP1* flame =
              static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrower))) {
        flame->Fire(GetTransform(), mgr, false);
      }
    }
    break;
  case kUE_DamageOff:
    if (mInProjectileAttack) {
      if (CFlameThrowerMP1* flame =
              static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrower))) {
        flame->Reset(mgr, false);
      }
    }
    break;
  case kUE_BeginAction:
    if (mInProjectileAttack) {
      mLookTracking.StartLookTracking(false);
    }
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

CVector3f CBabygothMP1::GetAimPosition(const CStateManager& mgr, float) const {
  if (GetBodyCtrl()->GetLocomotionType() == pas::kLT_Crouch || mShellIds.empty()) {
    return CPatternedMP1::GetAimPosition(mgr, 0.f);
  }
  CVector3f shellPos = CVector3f::skZeroVector;
  for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
    if (const CCollisionActorMP1* actor =
            TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(*it))) {
      shellPos += actor->GetTranslation() + actor->GetSphereRadius() * CVector3f::skUpVector;
    }
  }
  if (shellPos.IsNonZero()) {
    shellPos = shellPos / static_cast< float >(mShellIds.size());
  }
  CVector3f mouthPos = shellPos;
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mMouthCollisionActor))) {
    mouthPos.SetY(actor->GetTranslation().GetY());
  }
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f forward(front.GetX(), front.GetZ());
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const CVector2f direction(delta.GetX(), delta.GetZ());
  const float factor = CVector2f::GetAngleDiff(forward, direction) / CMath::skPi;
  return CVector3f::Lerp(mouthPos, shellPos, factor);
}

bool CBabygothMP1::TooClose(CStateManager& mgr, float) {
  const CAABox playerBounds = GameLogicMP1(mgr).GetPlayer()->GetBoundingBox();
  const CAABox bounds = GetCollisionPrimitive()->GetTransformedAABox(GetTransform());
  if (bounds.DoBoundsOverlap(playerBounds)) {
    mShouldStepBackwards = true;
    return true;
  }
  return false;
}

void CBabygothMP1::SetPathFindMode(EPathFindMode mode) { mPathFindMode = mode; }

bool CBabygothMP1::TargetRecentlyInFluid() const { return mTimeSinceTargetInFluid < 2.f; }

bool CBabygothMP1::LostInterest(CStateManager&, float) {
  return mInterestTimer >= mData.GetInterestTime();
}

bool CBabygothMP1::ShouldAttack(CStateManager& mgr, float) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (GetAreaId() == player.GetAreaId() && !player.GetFrozenState() && !TargetRecentlyInFluid() &&
      mAttackTimeLeft <= 0.f && mAttackCooldownTimeLeft <= 0.f) {
    const CVector3f aimPos = player.GetAimPosition(mgr, 0.f);
    const CVector3f delta = aimPos - GetTranslation();
    const float distance = delta.Magnitude();
    if (GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed() * mData.GetTimeUntilAttack() > distance &&
        !ShouldTurn(mgr, 25.f * (CMath::skPi / 180.f))) {
      const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
      const CVector3f mouthPos = mouthXf.GetTranslation();
      if (!IsPatternObstructed(mgr, mouthPos, aimPos)) {
        CScriptTeamAiMgrMP1* const team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr));
        if (team && team->IsPartOfTeam(GetUniqueId())) {
          return team->StartMeleeAttack(GetUniqueId());
        }
        return true;
      }
    }
  }
  return false;
}

bool CBabygothMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const float angle = arg == 0.f ? CMath::Deg2Rad(45.f) : arg;
  const float speed = GetAnimationData()->GetPlaybackRate();
  const CVector3f aimPos =
      GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, speed > 0.f ? 1.f / speed : 0.f);
  const CVector3f delta = aimPos - GetTranslation();
  const CVector2f direction(delta.GetX(), delta.GetZ());
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f forward(front.GetX(), front.GetZ());
  return CVector2f::GetAngleDiff(forward, direction) > angle;
}

void CBabygothMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate: {
    mInterestTimer = 0.f;
    mInProjectileAttack = true;
    mLocomotionValid = false;
    CScriptTeamAiMgrMP1* const team =
        TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr));
    if (team && team->HasTeamAiRole(GetUniqueId())) {
      mStateProg = team->StartRangedAttack(GetUniqueId()) ? 0 : 4;
    } else {
      mStateProg = 0;
    }
    break;
  }
  case kStateMsg_Update: {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 3;
        mSpeed = 2.f * mInitialSpeed;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCProjectileAttackCmdMP1(pas::kS_Two, aimPos, false));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mStateProg = 4;
      } else if (!GameLogicMP1(mgr).ObjectById(mFlameThrower)) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(aimPos - GetTranslation());
        mLookTracking.SetLookTrackingUseTargetLocation(true);
        mLookTracking.SetLookTrackingTargetLocation(aimPos);
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    UpdateAttackTimeLeft(mgr);
    if (CFlameThrowerMP1* flame =
            static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrower))) {
      flame->Reset(mgr, false);
    }
    mInProjectileAttack = false;
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    mLookTracking.StopLookTracking();
    mSpeed = mInitialSpeed;
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamMgr,
                                   GetUniqueId(), false);
    break;
  }
}

void CBabygothMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mInterestTimer = 0.f;
    mIsAlert = false;
    mReadyForTeam = true;
    mOnApproachPath = false;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mLookTracking.StartLookTracking(false);
    UpdateAttackPosition(mgr, mDestPos);
    mBackupDestPos = mDestPos;
    SetPathFindMode(kPFM_Normal);
    if (!TargetRecentlyInFluid()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    SetPathFindMode(kPFM_Normal);
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) &&
        mPathSearch.GetCurrentWaypoint() < mPathSearch.GetWaypoints().size() - 1) {
      CPatternedMP1::PathFind(mgr, msg, dt);
      mInterestTimer = 0.f;
      const CVector3f move = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
      if (move.IsNormalizable()) {
        const CVector3f arrival = mSteeringBehaviors.Arrival(
            *this, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), 15.f);
        const float magnitude = arrival.Magnitude();
        BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(magnitude * move.AsNormalized(), CVector3f::skZeroVector, 10.f));
      }
      ApplySeparationBehavior(mgr);
      const CVector3f forward = GetTransform().GetColumn(2);
      const CVector3f newMove = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
      if (CVector3f::Dot(forward, newMove) < 0.f && move.IsNormalizable()) {
        BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, newMove.AsNormalized(), 1.f));
      }
    } else {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      const CVector3f front = GetTransform().GetColumn(2);
      if (delta.IsNormalizable() &&
          CVector2f::GetAngleDiff(CVector2f(delta.GetX(), delta.GetZ()),
                                  CVector2f(front.GetX(), front.GetZ())) >= CMath::Deg2Rad(15.f)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    break;
  case kStateMsg_Deactivate:
    mLookTracking.StopLookTracking();
    break;
  }
}

void CBabygothMP1::Deactivate(CStateManager&, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 1;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 1: {
      const CVector3f delta = mLatestLeashPosition - GetTranslation();
      if (delta.MagSquared() <= 1.f) {
        mStateProg = 2;
      } else {
        const CVector3f arrival = mSteeringBehaviors.Arrival(*this, mLatestLeashPosition, 15.f);
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
      }
      break;
    }
    case 2: {
      const CVector3f front = GetTransform().GetColumn(2);
      if (CVector2f::GetAngleDiff(CVector2f(front.GetX(), front.GetZ()),
                                  CVector2f(mInitialFaceDir.GetX(), mInitialFaceDir.GetZ())) >
          5.f * (CMath::skPi / 180.f)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, mInitialFaceDir, 1.f));
      } else {
        mStateProg = 0;
      }
      break;
    }
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        mStateProg = 3;
        BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_One, CVector3f::skZeroVector));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 4;
      }
      break;
    }
    break;
  }
}

void CBabygothMP1::UpdateTouchBounds(CStateManager& mgr) {
  const CAABox bounds(CVector3f(-1.5f, 0.f, -1.5f), CVector3f(1.5f, 2.f, 1.5f));
  SetBoundingBox(mgr, bounds);
  const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      bounds);
  SetCollisionObject(mgr, object);
}

void CBabygothMP1::UpdateAttackPosition(CStateManager& mgr, CVector3f& attackPos) const {
  attackPos = GetTranslation();
  if (mAttackTimeLeft <= 0.f) {
    attackPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    CVector3f delta = GetTranslation() - attackPos;
    delta.SetY(0.f);
    if (delta.IsNormalizable()) {
      attackPos += delta.AsNormalized() * mMinAttackRange;
    }
  }
}

void CBabygothMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(5);
  AddSphereCollisionList(skSphereJointList, 5, joints);
  mCollisionActorManager.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  mCollisionActorManager->SetActive(mgr, GetActive());
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& joint =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId uid = joint.mActorId;
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      actor->SetDamageVulnerability(mData.GetMouthVulnerabilities());
      if (joint.mName == rstl::string_l(skpMouthDamageJoint)) {
        mMouthCollisionActor = uid;
      } else if (joint.mName == rstl::string_l(skpShellDamageJoint1) ||
                 joint.mName == rstl::string_l(skpShellDamageJoint2)) {
        mShellIds.push_back(uid);
        actor->SetWeaponCollisionResponseType(kWCR_Unknown74);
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

void CBabygothMP1::AddSphereCollisionList(
    const SSphereJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) const {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId id = animData.GetLocatorSegId(rstl::string_l(joints[i].name));
    if (id.IsValid()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          id, joints[i].radius, rstl::string_l(joints[i].name), 1000.f);
      list.push_back(desc);
    }
  }
}

bool CBabygothMP1::FindJointName(const rstl::string& name, const SJointInfo* joints,
                                 int count) const {
  for (int i = 0; i < count; ++i) {
    if (name == rstl::string_l(joints[i].from)) {
      return true;
    }
  }
  return false;
}

void CBabygothMP1::PreventPlayerInterpenetration(CStateManager& mgr, float dt) {
  if (GetBodyCtrl()->GetLocomotionType() != pas::kLT_Crouch &&
      GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Step) {
    const rstl::optional_object< CVector3f > deviation =
        mCollisionActorManager->GetCollisionActorOffsetFromLocatorPosition(mgr, mMouthLocator);
    if (deviation.valid()) {
      const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      const CAABox bounds = GetModelData()->GetBounds(GetTransform());
      const CAABox playerBounds = player.GetBoundingBox();
      if (bounds.DoBoundsOverlap(playerBounds)) {
        const float distance = deviation->Magnitude();
        const float threshold = 0.9f * GetModelData()->GetScale().GetX();
        if (distance > threshold) {
          const float penetration = distance - threshold;
          const CVector3f delta = GetTranslation() - player.GetTranslation();
          const float projection =
              CVector3f::Dot(delta, penetration * deviation->AsNormalized()) / delta.MagSquared();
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

void CBabygothMP1::UpdateHealthInfo(CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }
  if (mShellState != kSCS_Destroyed) {
    UpdateShellHealthInfo(mgr);
    return;
  }
  float damage = 0.f;
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
    damage = CMath::FastMax(damage, mBodyHP - actor->HealthInfo(mgr)->GetHP());
  }
  for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      damage = CMath::FastMax(damage, mBodyHP - actor->HealthInfo(mgr)->GetHP());
    }
  }
  const float hp = HealthInfo(mgr)->GetHP();
  HealthInfo(mgr)->SetHP(hp - damage);
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    mInProjectileAttack = true;
    mReadyForTeam = false;
    RemoveFromTeam(mgr);
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
  } else {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
      actor->HealthInfo(mgr)->SetHP(mBodyHP);
    }
    for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
        actor->HealthInfo(mgr)->SetHP(mBodyHP);
      }
    }
  }
}

void CBabygothMP1::UpdateShellHealthInfo(CStateManager& mgr) {
  if (!(mShellHitPoints > 0.f)) {
    return;
  }
  float damage = 0.f;
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
    damage = CMath::FastMax(damage, mData.GetShellHitPoints() - actor->HealthInfo(mgr)->GetHP());
  }
  for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      damage = CMath::FastMax(damage, mData.GetShellHitPoints() - actor->HealthInfo(mgr)->GetHP());
    }
  }
  mShellHitPoints -= damage;
  TUniqueId effect = kInvalidUniqueId;
  if (mShellHitPoints <= 0.f) {
    mShellState = kSCS_Destroyed;
    SwapSkinnedModel(mgr);
    StartCrackShellEffect(mgr, mDestroyShellParticle, GetTransform(), mData.GetDestroyShellSfx(),
                          false, effect);
    SetupShellDestroyedHealthInfo(mgr);
  } else if (mShellHitPoints < GetShellStateHP(kSCS_CrackTwo)) {
    if (mShellState != kSCS_CrackTwo) {
      StartCrackShellEffect(mgr, mCrackTwoParticle, GetTransform(), mData.GetCrackTwoSfx(), false,
                            effect);
      mShellState = kSCS_CrackTwo;
      AnimationData()->SetSkinnedModel(mData.GetCrackTwoModel());
    }
  } else if (mShellHitPoints < GetShellStateHP(kSCS_CrackOne) && mShellState != kSCS_CrackOne) {
    StartCrackShellEffect(mgr, mCrackOneParticle, GetTransform(), mData.GetCrackOneSfx(), false,
                          effect);
    mShellState = kSCS_CrackOne;
    AnimationData()->SetSkinnedModel(mData.GetCrackOneModel());
  }
  const float hp = mShellState != kSCS_Destroyed ? mData.GetShellHitPoints() : mBodyHP;
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
    actor->HealthInfo(mgr)->SetHP(hp);
  }
  for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      actor->HealthInfo(mgr)->SetHP(hp);
    }
  }
}

void CBabygothMP1::CreateFlameThrower(CStateManager& mgr) {
  if (mFlameThrower == kInvalidUniqueId) {
    const CFlameInfoMP1 info(6, 4, mData.GetFireBreathResId(), mData.GetX98(), mData.GetXa8(), 15,
                             0.0625f, 20.f, 1.f);
    mFlameThrower = CFlameThrowerMP1GOC::CreateFlameThrowerGameObject(
        mgr, mFlameThrowerDesc, rstl::string_l("IceSheegoth_Flame"), kWT_Plasma, info,
        CTransform4f::skIdentity, kMT_CollisionActor, mData.GetFireBreathDamage(), GetUniqueId(),
        GetOwnerGOC()->EntityGOC()->GetAreaId(), CWeaponMP1::kPA_None, mData.GetFrozenState(),
        0.5f);
  }
}

void CBabygothMP1::UpdateParticleEffects(float dt, CStateManager& mgr) const {
  if (CFlameThrowerMP1* flame =
          static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrower))) {
    if (flame->GetActive()) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l("LCTR_SHEMOUTH"));
      flame->UpdateFx(xf, dt, mgr);
    }
  }
}

EWeaponCollisionResponseTypes CBabygothMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                     const CVector3f& pos,
                                                                     const CVector3f& dir,
                                                                     const CWeaponModeMP1& mode,
                                                                     int attributes) const {
  if (mode.GetType() == kWT_Ice) {
    return kWCR_None;
  }
  if (mShellState != kSCS_Destroyed) {
    return kWCR_Unknown74;
  }
  return CPatternedMP1::GetCollisionResponseType(mgr, pos, dir, mode, attributes);
}

void CBabygothMP1::ProcessCharge(CStateManager& mgr, float dt) {
  switch (mStateProg) {
  case 0:
    mAttackTimer += dt;
    if (mAttackTimer < mData.GetTimeUntilAttack() && !GameLogicMP1(mgr).GetPlayer()->IsInFluid()) {
      if (!mPendingAttackContactDamage) {
        mStateProg = 3;
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_One));
      } else {
        const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
        const CVector3f delta =
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - mouthXf.GetTranslation();
        const CVector3f forward = GetTransform().GetColumn(2);
        if (CVector3f::Dot(forward, delta) > 0.f) {
          SetPathFindMode(kPFM_Normal);
          if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
            CPatternedMP1::PathFind(mgr, kStateMsg_Update, dt);
            ApplySeparationBehavior(mgr);
          } else {
            mStateProg = 4;
          }
        } else {
          mStateProg = 4;
        }
      }
    } else {
      mStateProg = 4;
    }
    break;
  case 3:
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_MeleeAttack) {
      mStateProg = 4;
    } else {
      mShouldStepBackwards = true;
    }
    break;
  }
}

void CBabygothMP1::CheckShouldGetUp(CStateManager& mgr) {
  if (IsAlive() && GetBodyCtrl()->GetFallState() != pas::kFS_Zero && !mGettingUp) {
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("GetUp"));
  }
}

void CBabygothMP1::SwapSkinnedModel(CStateManager& mgr) {
  AnimationData()->SetSkinnedModel(mData.GetNoShellModel());
  for (auto it = mShellIds.begin(); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      actor->SetWeaponCollisionResponseType(kWCR_Unknown42);
    }
  }
}

CAudioHandle CBabygothMP1::StartCrackShellEffect(CStateManager& mgr,
                                                 const TLockedToken< CGenDescription >& particle,
                                                 const CTransform4f& xf, CObjectId sfx,
                                                 bool nonEmitter, TUniqueId& id) {
  if (IsAlive()) {
    id = CExplosionMP1GOC::CreateExplosionGameObject(
        mgr, particle, *GetOwnerGOC()->EntityGOC()->GetArea(),
        rstl::string_l("Babygoth Shell Crack Fx"), xf, 0, GetModelData()->GetScale(), skWhite);
    if (id != kInvalidUniqueId) {
      if (nonEmitter) {
        return NMP1AudioUtils::CSfxManager::SfxStart(sfx, *GetOwnerGOC(), 0x7f, 0x40, false, 0x7f,
                                                     false, 0);
      }
      return NMP1AudioUtils::CSfxManager::AddEmitter(
          sfx, *GetOwnerGOC(), GetAudioEmitterTransform(), CVector3f::skUpVector, false, false,
          0x7f, GetAreaId().Value());
    }
  }
  return CAudioHandle::NullHandle();
}

void CBabygothMP1::AddToTeam(CStateManager& mgr) const {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (!team->IsPartOfTeam(GetUniqueId())) {
        team->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Melee, CTeamAiRoleMP1::kTAR_Projectile,
                       CTeamAiRoleMP1::kTAR_Invalid);
      }
    }
  }
}

void CBabygothMP1::RemoveFromTeam(CStateManager& mgr) const {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (team->IsPartOfTeam(GetUniqueId())) {
        team->QuitTeam(GetUniqueId());
      }
    }
  }
}

float CBabygothMP1::GetGravityConstant() const { return kGravityAccel * 10.f; }

CPathFindSearchAdapterMP1* CBabygothMP1::GetSearchPath() {
  return mPathFindMode == kPFM_Normal ? &mPathSearch : &mApproachPathSearch;
}

void* CBabygothMP1::TypesMatch(int type) const {
  if (type == kTI_CBabygothMP1) {
    return const_cast< CBabygothMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CBabygothMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

CProjectileInfoMP1* CBabygothMP1::ProjectileInfo() { return &mIceProjectile; }

void CBabygothMP1::KnockBack(const CVector3f& direction, CStateManager& mgr,
                             const CDamageInfoMP1& damage, float magnitude, bool direct,
                             const bool deferred) {
  KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_Hurled, mShellState == kSCS_Destroyed);
  CPatternedMP1::KnockBack(direction, mgr, damage, magnitude, direct, deferred);
  if (IsAlive()) {
    if (KnockBackCtrl().GetActiveParms().mAnimReaction == CKnockBackMgrMP1::kAR_Hurled) {
      mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("GetUp"));
    }
  }
}

void CBabygothMP1::Shock(CStateManager& mgr, float duration, float damage) {
  if (!mShellIds.empty()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mShellIds[0]))) {
      const CWeaponModeMP1 weapon(kWT_Wave);
      switch (actor->GetDamageVulnerability()->GetVulnerability(weapon,
                                                                CDamageVulnerabilityMP1::kRD_No)) {
      case kVN_Weak:
        BodyCtrl()->SetElectrocuting(mgr, 1.5f * duration);
        mPendingShockDamage = 1.5f * damage;
        break;
      case kVN_Normal:
        BodyCtrl()->SetElectrocuting(mgr, duration);
        mPendingShockDamage = damage;
        break;
      }
    }
  }
}

void CBabygothMP1::TakeDamage(const CVector3f&, float) {
  if (IsAlive()) {
    mDamageCooldownTimer = skDamageHitTime;
  }
}

bool CBabygothMP1::Listen(const CVector3f& origin, EListenNoiseType noiseType) {
  bool heard = false;
  if (IsAlive() && noiseType == kLNT_PlayerFire) {
    const CVector3f delta = origin - GetTranslation();
    if (delta.MagSquared() < 1600.f) {
      mHeardPlayerFire = heard = true;
    }
  }
  const bool result = heard;
  return result;
}

bool CBabygothMP1::AggressionCheck(CStateManager&, float) {
  if (IsAlive() && !mHasBeenEnraged && mShellState == kSCS_Destroyed) {
    return true;
  }
  return false;
}

bool CBabygothMP1::InMaxRange(CStateManager& mgr, float) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         (1.5f * mMaxAttackRange) * (1.5f * mMaxAttackRange);
}

bool CBabygothMP1::ShotAt(CStateManager&, float) { return GetWasHit(); }

bool CBabygothMP1::OffLine(CStateManager& mgr, float) {
  SetPathFindMode(kPFM_Normal);
  return PathShagged(mgr, 0.f);
}

bool CBabygothMP1::LineOfSight(CStateManager& mgr, float) {
  const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
  const CVector3f mouthPos = mouthXf.GetTranslation();
  return !IsPatternObstructed(mgr, mouthPos, aimPos);
}

bool CBabygothMP1::Leash(CStateManager& mgr, float) {
  const CVector3f delta = mLatestLeashPosition - GetTranslation();
  if (delta.MagSquared() > mLeashRadius * mLeashRadius) {
    const CVector3f playerDelta =
        GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    return playerDelta.MagSquared() > mPlayerLeashRadius * mPlayerLeashRadius &&
           mCurPlayerLeashTime > mPlayerLeashTime;
  }
  return false;
}

bool CBabygothMP1::ShouldSpecialAttack(CStateManager& mgr, float) {
  if (GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId() && mFireballAttackTimeLeft <= 0.f) {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
    const CVector3f mouthPos = mouthXf.GetTranslation();
    const CVector3f delta = aimPos - mouthPos;
    if (delta.MagSquared() >= mMaxAttackRange * mMaxAttackRange &&
        !ShouldTurn(mgr, 25.f * (CMath::skPi / 180.f)) && !IsPatternObstructed(mgr, mouthPos, aimPos)) {
      return true;
    }
  }
  return false;
}

bool CBabygothMP1::ShouldFire(CStateManager& mgr, float) {
  if (GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId() && mAttackTimeLeft <= 0.f) {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CTransform4f mouthXf = GetLctrTransform(mMouthLocator);
    const CVector3f mouthPos = mouthXf.GetTranslation();
    const CVector3f delta = aimPos - mouthPos;
    if (delta.MagSquared() <= mMaxAttackRange * mMaxAttackRange &&
        !ShouldTurn(mgr, CMath::Deg2Rad(30.f))) {
      return !IsPatternObstructed(mgr, mouthPos, aimPos);
    }
  }
  return false;
}

bool CBabygothMP1::InPosition(CStateManager&, float) {
  const CVector3f delta = mBackupDestPos - GetTranslation();
  return delta.MagSquared() < 9.f;
}

bool CBabygothMP1::InDetectionRange(CStateManager& mgr, float arg) {
  bool result = mIsAlert;
  if (!result) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    const float scale = arg > 0.f ? arg : 1.f;
    const float range = scale * mDetectionRange;
    if (delta.MagSquared() < range * range) {
      if (mDetectionHeightRange > 0.f) {
        return delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange;
      }
      return true;
    }
  }
  return result;
}

bool CBabygothMP1::SpotPlayer(CStateManager& mgr, float arg) {
  return mIsAlert ? mIsAlert : CPatternedMP1::SpotPlayer(mgr, arg);
}

bool CBabygothMP1::AnimOver(CStateManager&, float) { return mStateProg == 4; }

void CBabygothMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    xa48_1_ = mPendingAttackContactDamage = true;
    mInterestTimer = 0.f;
    mShouldStepBackwards = false;
    mDestPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, msg, dt);
    mAttackTimer = 0.f;
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(1.f, 1.f);
    ExtendTouchBounds(mgr, skChargingBounds);
    break;
  case kStateMsg_Update:
    ProcessCharge(mgr, dt);
    break;
  case kStateMsg_Deactivate: {
    UpdateAttackTimeLeft(mgr);
    xa48_1_ = mPendingAttackContactDamage = false;
    mAttackCooldownTimeLeft = mData.GetAttackCooldownTime();
    mAttackTimer = 0.f;
    const float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    const float speed =
        maxSpeed > 0.f
            ? GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk) / maxSpeed
            : 1.f;
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Clamped);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(0.f, speed);
    ExtendTouchBounds(mgr, CVector3f::skZeroVector);
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mTeamMgr, GetUniqueId(),
                                   true);
    break;
  }
  }
}

void CBabygothMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate: {
    xa48_3_ = true;
    mInterestTimer = 0.f;
    mLocomotionValid = false;
    CScriptTeamAiMgrMP1* const teamMgr =
        TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr));
    if (teamMgr && teamMgr->HasTeamAiRole(GetUniqueId())) {
      const bool added = teamMgr->StartRangedAttack(GetUniqueId());
      int state = 4;
      if (added) {
        state = 0;
      }
      mStateProg = state;
    } else {
      mStateProg = 0;
    }
    break;
  }
  case kStateMsg_Update: {
    const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 3;
        mSpeed = 2.f * mInitialSpeed;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCProjectileAttackCmdMP1(pas::kS_One, target, false));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mStateProg = 4;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    UpdateAttackTimeLeft(mgr);
    xa48_3_ = false;
    mSpeed = mInitialSpeed;
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamMgr,
                                   GetUniqueId(), false);
    break;
  }
}

void CBabygothMP1::Approach(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mLookTracking.StartLookTracking(false);
    UpdateAttackPosition(mgr, mDestPos);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
    if (!mLocomotionValid) {
      BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    }
    mApproachNeedsPathSearch = true;
    mOnApproachPath = true;
    break;
  case kStateMsg_Update:
    SetPathFindMode(kPFM_Approach);
    if (mApproachNeedsPathSearch) {
      mDestPos = mBackupDestPos;
      if (mApproachPathSearch.FindClosestReachablePoint(GetTranslation(), mDestPos) ==
          CPathFindSearchMP1::kR_Success) {
        const CVector3f delta = mDestPos - GetTranslation();
        if (delta.MagSquared() < 10.f) {
          mDestPos = GetTranslation();
        }
        mBackupDestPos = mDestPos;
        CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
        if (!mLocomotionValid) {
          BodyCtrl()->CommandMgr().ClearLocomotionCmds();
        }
      }
      mApproachNeedsPathSearch = false;
    }
    mLocomotionValid &= !IsOtherCharacterNearPathDest(mgr);
    if (mLocomotionValid && GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) &&
        mApproachPathSearch.GetCurrentWaypoint() < mApproachPathSearch.GetWaypoints().size() - 1) {
      CPatternedMP1::PathFind(mgr, msg, dt);
      ApplySeparationBehavior(mgr);
    } else {
      const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      if (ShouldTurn(mgr, 25.f * (CMath::skPi / 180.f)) && delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    mLocomotionValid = true;
    break;
  case kStateMsg_Deactivate:
    mLookTracking.StopLookTracking();
    SetPathFindMode(kPFM_Normal);
    break;
  }
}

void CBabygothMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  if (msg == kStateMsg_Update) {
    ApplySeparationBehavior(mgr);
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

void CBabygothMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mReadyForTeam = false;
    RemoveFromTeam(mgr);
    SetWasHit(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (HasPatrolPath(mgr, 0.f)) {
      CPatternedMP1::Patrol(mgr, msg, dt);
      UpdateDest(mgr);
    } else {
      SetDestPos(mLatestLeashPosition);
    }
    mBackupDestPos = mDestPos;
    if (GetSearchPath() != nullptr) {
      SetPathFindMode(kPFM_Normal);
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
      SetPathFindMode(kPFM_Normal);
      CPatternedMP1::PathFind(mgr, msg, dt);
      ApplySeparationBehavior(mgr);
    } else {
      const CVector3f arrival = mSteeringBehaviors.Arrival(*this, mBackupDestPos, 9.f);
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
    }
    break;
  }
}

void CBabygothMP1::Generate(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    mInitialFaceDir = GetTransform().GetColumn(2);
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
        mStateProg = 3;
        SendScriptMsgs(kSS_Attack, mgr, kSM_None);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 4;
      }
      break;
    }
    break;
  }
}

void CBabygothMP1::Crouch(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                   CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    mHeardPlayerFire = mIsAlert = false;
    SetWasHit(false);
    mInterestTimer = 0.f;
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    AddMaterial(kMT_Orbit, kMT_Target, mgr);
    break;
  }
}

void CBabygothMP1::Taunt(CStateManager&, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_One));
    mStateProg = 3;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Taunt) {
      mStateProg = 4;
    }
    break;
  }
}

void CBabygothMP1::FollowPattern(CStateManager& mgr, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate: {
    int state = 4;
    if (mShouldStepBackwards) {
      state = 0;
    }
    mStateProg = state;
    mShouldStepBackwards = false;
    mLookTracking.StartLookTracking(false);
    break;
  }
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      mStateProg = 3;
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Step) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
      } else {
        mStateProg = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mLookTracking.StopLookTracking();
    SetPathFindMode(kPFM_Normal);
    break;
  }
}

void CBabygothMP1::Enraged(CStateManager&, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    mHasBeenEnraged = true;
    mStateProg = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Generate) {
        mStateProg = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Three, CVector3f::skZeroVector));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 4;
      }
      break;
    }
    break;
  }
}

void CBabygothMP1::GetUp(CStateManager&, EStateMsg msg, float) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    mGettingUp = true;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Getup) {
        mStateProg = 3;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      }
      break;
    case 3:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() != pas::kAS_Getup) {
        mStateProg = 4;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mGettingUp = false;
    break;
  }
}

void CBabygothMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mLookTracking.StartLookTracking(false);
    UpdateAttackPosition(mgr, mDestPos);
    SetPathFindMode(kPFM_Normal);
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, dt);
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    break;
  case kStateMsg_Update:
    if (ShouldTurn(mgr, 25.f * (CMath::skPi / 180.f))) {
      const float speed = GetAnimationData()->GetPlaybackRate();
      const CVector3f aimPos =
          GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, speed > 0.f ? 1.f / speed : 0.f);
      CVector3f delta = aimPos - GetTranslation();
      delta.SetY(0.f);
      if (delta.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
      }
    }
    break;
  case kStateMsg_Deactivate:
    mLookTracking.StopLookTracking();
    break;
  }
}

void CBabygothMP1::ApplyContactDamage(TUniqueId uid, CStateManager& mgr) {
  if (const CCollisionActorMP1* actor =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
    if (HealthInfo(mgr)->GetHP() > 0.f) {
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        if (mPendingAttackContactDamage) {
          GameLogicMP1(mgr).ApplyDamage(
              mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
              mData.GetAttackContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
              NStateManagerLogicDefaults::default_knockback_dir(),
              rstl::optional_object< CVector3f >(), true);
          mPendingAttackContactDamage = false;
          mCurDamageRemTime = mDamageWaitTime;
        } else if (mCurDamageRemTime <= 0.f) {
          GameLogicMP1(mgr).ApplyDamage(
              mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
              GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
              NStateManagerLogicDefaults::default_knockback_dir(),
              rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
      }
    }
  }
}

bool CBabygothMP1::IsMouthCollisionActor(const TUniqueId& uid) const {
  return uid == mMouthCollisionActor;
}

bool CBabygothMP1::IsShellCollisionActor(const TUniqueId& uid) const {
  for (auto it = (mShellIds.begin()); it != mShellIds.end(); ++it) {
    if (*it == uid) {
      return true;
    }
  }
  return false;
}

void CBabygothMP1::ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds) const {
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId uid = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      actor->SetExtendedTouchBounds(bounds);
    }
  }
}

void CBabygothMP1::SetupHealthInfo(CStateManager& mgr) {
  const CHealthInfoMP1& health = *HealthInfo(mgr);
  mBodyHP = health.GetHP();
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
    actor->HealthInfo(mgr)->SetHP(mData.GetShellHitPoints());
  }
  for (auto it = (mShellIds.begin()); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      *actor->HealthInfo(mgr) =
          CHealthInfoMP1(mData.GetShellHitPoints(), health.GetKnockBackResistance());
      actor->SetDamageVulnerability(mData.GetShellDamageVulnerability());
    }
  }
  mShellHitPoints = mData.GetShellHitPoints();
}

void CBabygothMP1::SetupShellDestroyedHealthInfo(CStateManager& mgr) {
  const CHealthInfoMP1& health = *HealthInfo(mgr);
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mMouthCollisionActor))) {
    *actor->HealthInfo(mgr) = health;
    actor->SetDamageVulnerability(mBodyVulnerability);
  }
  for (auto it = (mShellIds.begin()); it != mShellIds.end(); ++it) {
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      *actor->HealthInfo(mgr) = health;
      actor->SetDamageVulnerability(mBodyVulnerability);
    }
  }
}

void CBabygothMP1::UpdateAttackTimeLeft(CStateManager& mgr) {
  const float scale = mShellState == kSCS_Destroyed ? 0.6f : 1.f;
  mAttackTimeLeft = scale * (mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime);
  mFireballAttackTimeLeft = scale * (Area()->Random().Float() * mData.GetFireballAttackVariance() +
                                     mData.GetFireballAttackTime());
}

void CBabygothMP1::UpdateAILogicTimers(float dt) {
  const float scale = mOnApproachPath ? 2.f : 1.f;
  if (mAttackTimeLeft > 0.f) {
    mAttackTimeLeft -= dt * scale;
  }
  if (mFireballAttackTimeLeft > 0.f) {
    mFireballAttackTimeLeft -= dt * scale;
  }
  if (mAttackCooldownTimeLeft > 0.f) {
    mAttackCooldownTimeLeft -= dt;
  }
  if (mInterestTimer < mData.GetInterestTime()) {
    mInterestTimer += dt;
  }
}

bool CBabygothMP1::IsOtherCharacterNearPathDest(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        const CVector3f delta = mBackupDestPos - ai->GetTranslation();
        if (delta.MagSquared() <= 10.f) {
          return true;
        }
      }
    }
  }
  return false;
}

void CBabygothMP1::ApplySeparationBehavior(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        const CVector3f separation =
            mSteeringBehaviors.Separation(*this, ai->GetTranslation(), 15.f);
        if (separation.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
        }
      }
    }
  }
}

bool CBabygothMP1::CheckShouldWakeUp(CStateManager& mgr, float dt) {
  if (mHeardPlayerFire) {
    mIsAlert = GetWasHit() || Area()->Random().Float() < 0.5f * dt;
    return mIsAlert;
  }
  return false;
}

float CBabygothMP1::GetShellStateHP(EShellCrackState state) const {
  float hp = 0.f;
  switch (state) {
  case kSCS_Default:
    hp = mData.GetShellHitPoints();
    break;
  case kSCS_CrackOne:
    hp = (2.f / 3.f) * mData.GetShellHitPoints();
    break;
  case kSCS_CrackTwo:
    hp = (1.f / 3.f) * mData.GetShellHitPoints();
    break;
  case kSCS_Destroyed:
    hp = 0.f;
    break;
  }
  return hp;
}

void CBabygothMP1::SetShootThrough(CStateManager& mgr) const {
  for (uint i = 0; i < mCollisionActorManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc =
        mCollisionActorManager->GetCollisionDescFromIndex(i);
    const TUniqueId uid = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
}

void CBabygothMP1::ReDirectDamage(CStateManager& mgr, TUniqueId uid) {
  if (const CWeaponMP1* weapon =
          TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
    if (!mShellIds.empty()) {
      CDamageInfoMP1 damage = weapon->GetCurrentDamageInfo();
      damage.SetRadius(0.f);
      GameLogicMP1(mgr).ApplyDamage(mgr, uid, mShellIds[0], weapon->GetOwnerId(), damage,
                                    NStateManagerLogicDefaults::default_damage_filter(),
                                    NStateManagerLogicDefaults::default_knockback_dir(),
                                    rstl::optional_object< CVector3f >(), true);
    }
  }
}

bool CBabygothMP1::IsListening() const { return true; }
