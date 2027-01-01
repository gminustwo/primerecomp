#include "MetroidPrime/Enemies/CElitePirateMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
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
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CElitePirateGrenadeLauncherMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/COmegaPirateMP1GOC.hpp"
#include "MetroidPrime/Components/CShockWaveMP1GOC.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/Enemies/CElitePirateGrenadeLauncherMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElitePirateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOmegaPirateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const CElitePirateMP1::SJointInfo CElitePirateMP1::skLeftArmJointList[3] = {
    {"L_shoulder", "L_elbow", 1.f, 1.5f},
    {"L_elbow", "L_wrist", 0.9f, 1.3f},
    {"L_knee", "L_ankle", 0.9f, 1.3f},
};

const CElitePirateMP1::SJointInfo CElitePirateMP1::skRightArmJointList[3] = {
    {"R_shoulder", "R_elbow", 1.f, 1.5f},
    {"R_elbow", "R_wrist", 0.9f, 1.3f},
    {"R_knee", "R_ankle", 0.9f, 1.3f},
};

const CElitePirateMP1::SSphereJointInfo CElitePirateMP1::skSphereJointList[7] = {
    {"Head_1", 1.2f}, {"L_Palm_LCTR", 1.5f}, {"R_Palm_LCTR", 1.5f}, {"Spine_1", 1.5f},
    {"Collar", 1.2f}, {"L_ball", 0.8f},      {"R_ball", 0.8f},
};

const char* const CElitePirateMP1::skpHeadLCTR = "Head_1";

const char* const CElitePirateMP1::skpLauncherLCTR = "grenadeLauncher_LCTR";
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const char* const skpOmegaLauncherLCTR = "omega_l_grenadeLauncher_LCTR";

const char* const CElitePirateMP1::skpRightClawLCTR = "R_Palm_LCTR";

const char* const CElitePirateMP1::skpLeftClawLCTR = "L_Palm_LCTR";

const char* const CElitePirateMP1::skpGrenadeLauncherLCTR = "grenadeLauncher_LCTR";

const CVector3f CElitePirateMP1::skExtendedClawBounds(2.f, 2.f, 2.f);

const CVector3f CElitePirateMP1::skLocalShieldBounds(4.f, 2.f, 4.f);

CElitePirateDataMP1::CElitePirateDataMP1(const SLdrElitePirateMP1& properties)
: mTauntInterval(properties.mTauntInterval)
, mTauntVariance(properties.mTauntVariance)
, x8_(properties.x570_)
, xc_(properties.x574_)
, mAttackChance(properties.mAttackChance)
, mShotAtTime(properties.mShotAtTime)
, mShotAtTimeVariance(properties.mShotAtTimeVariance)
, mProjectileAttractionRadius(properties.mProjectileAttractionRadius)
, mEnergyAbsorbParticleDescId(properties.mEnergyAbsorbParticleDescId)
, mEnergyAbsorbSfxId(properties.mEnergyAbsorbSfxId)
, mLauncherActParams(NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mLauncherActParams))
, mLauncherAnimParams(NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mLauncherAnimParams))
, mLauncherParticleGenDescId(properties.mLauncherParticleGenDescId)
, mLauncherSfxId(properties.mLauncherSfxId)
, mGrenadeModelId(properties.mGrenadeModelId)
, mGrenadeDamageInfo(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mGrenadeDamageInfo))
, mLauncherHp(properties.mLauncherHp)
, mGrenadeElementGenDescId1(properties.mGrenadeElementGenDescId1)
, mGrenadeElementGenDescId2(properties.mGrenadeElementGenDescId2)
, mGrenadeElementGenDescId3(properties.mGrenadeElementGenDescId3)
, mGrenadeElementGenDescId4(properties.mGrenadeElementGenDescId4)
, mGrenadeVelocityInfo(properties.mGrenadeMass, properties.mGrenadeSpeed)
, mGrenadeTrajectoryInfo(properties.mGrenadeVelocityMin, properties.mGrenadeVelocityMax,
                         CRelAngle::FromDegrees(properties.mGrenadeAngleMin).AsRadians(),
                         CRelAngle::FromDegrees(properties.mGrenadeAngleMax).AsRadians())
, mGrenadeNumBounces(properties.mGrenadeNumBounces)
, mGrenadeBounceSfxId(properties.mGrenadeBounceSfxId)
, mGrenadeExplodeSfxId(properties.mGrenadeExplodeSfxId)
, mShockwaveParticleDescId(properties.mShockwaveParticleDescId)
, mShockwaveDamageInfo(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mShockwaveDamageInfo))
, x250_(properties.mShockwaveWeaponDescId)
, mShockwaveElectricDescId(properties.mShockwaveElectrocuteSfxId)
, mShockwaveElectric2DescId(properties.x410_)
, mCanCallForBackup(properties.mCanCallForBackup)
, mFastWhenAttractingEnergy(properties.mFastWhenAttractingEnergy) {}

CElitePirateDataMP1::CElitePirateDataMP1(const SLdrOmegaPirateMP1& properties)
: mTauntInterval(properties.mTauntInterval)
, mTauntVariance(properties.mTauntVariance)
, x8_(properties.x5d0_)
, xc_(properties.x5d4_)
, mAttackChance(properties.mAttackChance)
, mShotAtTime(properties.mShotAtTime)
, mShotAtTimeVariance(properties.mShotAtTimeVariance)
, mProjectileAttractionRadius(properties.mProjectileAttractionRadius)
, mEnergyAbsorbParticleDescId(properties.mEnergyAbsorbParticleDescId)
, mEnergyAbsorbSfxId(properties.mEnergyAbsorbSfxId)
, mLauncherActParams(NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mLauncherActParams))
, mLauncherAnimParams(NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mLauncherAnimParams))
, mLauncherParticleGenDescId(properties.mLauncherParticleGenDescId)
, mLauncherSfxId(properties.mLauncherSfxId)
, mGrenadeModelId(properties.mGrenadeModelId)
, mGrenadeDamageInfo(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mGrenadeDamageInfo))
, mLauncherHp(properties.mLauncherHp)
, mGrenadeElementGenDescId1(properties.mGrenadeElementGenDescId1)
, mGrenadeElementGenDescId2(properties.mGrenadeElementGenDescId2)
, mGrenadeElementGenDescId3(properties.mGrenadeElementGenDescId3)
, mGrenadeElementGenDescId4(properties.mGrenadeElementGenDescId4)
, mGrenadeVelocityInfo(properties.mGrenadeMass, properties.mGrenadeSpeed)
, mGrenadeTrajectoryInfo(properties.mGrenadeVelocityMin, properties.mGrenadeVelocityMax,
                         CRelAngle::FromDegrees(properties.mGrenadeAngleMin).AsRadians(),
                         CRelAngle::FromDegrees(properties.mGrenadeAngleMax).AsRadians())
, mGrenadeNumBounces(properties.mGrenadeNumBounces)
, mGrenadeBounceSfxId(properties.mGrenadeBounceSfxId)
, mGrenadeExplodeSfxId(properties.mGrenadeExplodeSfxId)
, mShockwaveParticleDescId(properties.mShockwaveParticleDescId)
, mShockwaveDamageInfo(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mShockwaveDamageInfo))
, x250_(properties.mShockwaveWeaponDescId)
, mShockwaveElectricDescId(properties.mShockwaveElectrocuteSfxId)
, mShockwaveElectric2DescId(properties.x410_)
, mCanCallForBackup(properties.mCanCallForBackup)
, mFastWhenAttractingEnergy(properties.mFastWhenAttractingEnergy) {}

CElitePirateMP1::CElitePirateMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                 const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                                 const CActorParametersMP1& actParms,
                                 const CElitePirateDataMP1& data)
: CPatternedMP1(kPA_ElitePirate, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Large)
, mState(kState_Invalid)
, mVulnerability(pInfo.GetDamageVulnerability())
, mCollisionActorMgr(nullptr)
, mData(data)
, mLookTracking(*this, 25.f, 45.f, string_hashed_case_l("HeadTrackGrid"),
                string_hashed_case_l("HeadTrackGrid.X"), string_hashed_case_l("HeadTrackGrid.Y"),
                string_hashed_case_l("neck_stabilizer_bind"), 1.f)
, mCollisionActorMgrHead(nullptr)
, mEnergyAbsorbDesc(data.GetEnergyAbsorbParticleDescId() != gkInvalidAssetId
                        ? rstl::optional_object< TLockedToken< CGenDescription > >(
                              NParticleUtilsMP1::build_gen_description(
                                  data.GetEnergyAbsorbParticleDescId(),
                                  GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
                        : rstl::optional_object< TLockedToken< CGenDescription > >())
, mCollisionHeadId(kInvalidUniqueId)
, mLauncherId(kInvalidUniqueId)
, mEnergyAttractorId(kInvalidUniqueId)
, mShieldId(kInvalidUniqueId)
, mInitialSpeed(mSpeed)
, mSteeringSpeed(1.f)
, mPathShaggedTime(0.f)
, mEnergyAbsorbCooldown(0.f)
, xbcc_(1.f)
, mHp(0.f)
, mAttackTimer(0.f)
, mTauntTimer(0.f)
, mShotAtTimer(0.f)
, mAbsorbUpdateTimer(0.f)
, mCurrAnimId(-1)
, mActiveMaterialSet(0)
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mTargetDestPos(CVector3f::skZeroVector)
, mBreadCrumbs(5.f)
, mDamageOn(false)
, mAttackingRightClaw(false)
, mAttackingLeftClaw(false)
, mShotAt(false)
, mAlert(false)
, mShockWaveAnim(false)
, mCalledForBackup(false)
, mRunning(false)
, mOnPath(false)
, mOmegaLauncher(false)
, mStopAttraction(false) {
  KnockBackCtrl().SetEnableFreeze(false);
  KnockBackCtrl().Set_x82_0(false);
  KnockBackCtrl().SetEnableBurnDeath(false);
  KnockBackCtrl().SetEnableExplodeDeath(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  if (CSimpleShadowMP1* shadow = Shadow()) {
    const CVector3f center = GetBaseBoundingBox().GetCenterPoint();
    shadow->SetOverrideLocalAnchorSamplePoint(&center);
  }
}

CElitePirateMP1::~CElitePirateMP1() {}

void* CElitePirateMP1::TypesMatch(int type) const {
  if (type == kTI_CElitePirateMP1) {
    return const_cast< CElitePirateMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CElitePirateMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CPatternedMP1::Think(dt, mgr);
  if (!GetBodyCtrl()->IsFrozen()) {
    mLookTracking.UpdateLookTracking(mgr, dt);
  }
  if (IsUsingBaseCollisionActors()) {
    mCollisionActorMgrHead->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  }
  mCollisionActorMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  if (IsBlocking() && mData.IsFastWhenAttractingEnergy()) {
    mSpeed = 2.f * mInitialSpeed;
  } else {
    mSpeed = mInitialSpeed;
  }
  UpdateAILogicTimers(dt);
  UpdateBreadCrumbTrail();
  UpdateGrenadeLauncher(mgr, mLauncherId,
                        rstl::string_l(mOmegaLauncher ? skpOmegaLauncherLCTR : skpLauncherLCTR));
  UpdateHealthInfo(mgr);
  mEnergyAttractor = IsBlocking();
  if (mStopAttraction) {
    if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() ==
        pas::kAS_AdditiveReaction) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
    }
    BodyCtrl()->CommandMgr().ClearCmd(kBSC_AdditiveReaction);
    SetShieldActive(mgr, false);
    mStopAttraction = false;
  }
}

bool CElitePirateMP1::IsBlocking() const {
  return GetBodyCtrl()->GetLocomotionType() == pas::kLT_Crouch &&
         GetBodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack &&
         (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Locomotion ||
          GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Turn);
}

void CElitePirateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered: {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
        GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
        GetBoundingBox());
    SetCollisionObject(mgr, object);
    BodyCtrl()->Activate(mgr);
    SetupCollisionManager(mgr);
    mLauncherId = CreateGrenadeLauncher(mgr);
    if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mLauncherId)) {
      entity->SetActive(GetActive());
    }
    const float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
    if (maxSpeed > 0.f) {
      mSteeringSpeed =
          (0.99f * GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk)) / maxSpeed;
    }
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(mSteeringSpeed, mSteeringSpeed);
    if (!IsElitePirate() &&
        Character()->GetNodeId(rstl::string_l(skpOmegaLauncherLCTR), NAnim::kAS_Any) != -1) {
      mOmegaLauncher = true;
    }
    return;
  }
  case kSM_Activate:
    if (IsUsingBaseCollisionActors()) {
      mCollisionActorMgrHead->SetActive(mgr, true);
    }
    if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mLauncherId)) {
      entity->SetActive(true);
    }
    break;
  case kSM_Deactivate:
    if (IsUsingBaseCollisionActors()) {
      mCollisionActorMgrHead->SetActive(mgr, false);
    }
    SetShieldActive(mgr, false);
    if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mLauncherId)) {
      entity->SetActive(false);
    }
    break;
  case kSM_Deleted:
    if (IsUsingBaseCollisionActors()) {
      mCollisionActorMgrHead->Destroy(mgr);
    }
    mCollisionActorMgr->Destroy(mgr);
    GameLogicMP1(mgr).DeleteObjectRequest(mLauncherId);
    break;
  case kSM_Alert:
    mAlert = true;
    break;
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathFindSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    UpdateTouchBounds(mgr);
    break;
  }
  case kSM_Touched: {
    if (!(HealthInfo(mgr)->GetHP() > 0.f)) {
      break;
    }
    const CCollisionActorMP1* const actor =
        TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid));
    if (actor) {
      const TUniqueId touchedUid = actor->GetLastTouchedObject();
      if (touchedUid == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        if (mDamageOn) {
          if ((mAttackingRightClaw && IsArmClawCollider(uid, mCollisionRJointIds)) ||
              (mAttackingLeftClaw && IsArmClawCollider(uid, mCollisionLJointIds))) {
            GameLogicMP1(mgr).ApplyDamage(
                mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
                NStateManagerLogicDefaults::default_knockback_dir(),
                rstl::optional_object< CVector3f >(), true);
            mCurDamageRemTime = mDamageWaitTime;
            mDamageOn = false;
          }
        } else if (mCurDamageRemTime <= 0.f) {
          CDamageInfoMP1 info = GetContactDamage();
          info.SetDamage(0.5f * info.GetDamage());
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(),
                                        GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                                        info, NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(),
                                        rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
      } else if (TCastToConstPtr< CGameProjectileMP1 >(
                     GameLogicMP1(mgr).GetObjectById(touchedUid))) {
        SetShotAt(true, mgr);
      }
    } else if (uid == mLauncherId && mLauncherId != kInvalidUniqueId) {
      SetShotAt(true, mgr);
    }
    break;
  }
  case kSM_Damage: {
    CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid));
    if (actor) {
      const TUniqueId touchedUid = actor->GetLastTouchedObject();
      if (const CGameProjectileMP1* projectile =
              TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(touchedUid))) {
        if (uid == mCollisionHeadId) {
          mDamageCooldownTimer = skDamageHitTime;
          KnockBack(projectile->GetVelocity(), mgr, projectile->GetCurrentDamageInfo(),
                    projectile->GetCurrentDamageInfo().GetKnockBackPower(), true, false);
          CPatternedMP1::AcceptScriptMsg(msg, touchedUid, mgr);
        } else if (uid == mEnergyAttractorId && mEnergyAbsorbDesc.valid()) {
          StartAbsorbEnergyEffects(mgr,
                                   projectile->GetTransform().WithTranslation(actor->Get_x1b8()));
        }
        SetShotAt(true, mgr);
      }
    } else if (uid == mLauncherId && mLauncherId != kInvalidUniqueId) {
      DeliverGrenadeLauncherKnockBackCmd();
      if (IsAlive()) {
        SendScriptMsgs(kSS_CameraPath, mgr, kSM_None);
      }
    } else {
      ReDirectDamage(mgr, uid);
    }
    return;
  }
  case kSM_InvulnDamage:
    SetShotAt(true, mgr);
    if (!TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      ReDirectDamage(mgr, uid);
    }
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgrHead.get()) {
      mCollisionActorMgrHead->ProcessAIUpdateDisabled(mgr);
    }
    if (mCollisionActorMgr.get()) {
      mCollisionActorMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

void CElitePirateMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
}

void CElitePirateMP1::KnockBack(const CVector3f& dir, CStateManager& mgr,
                                const CDamageInfoMP1& info, float magnitude, bool direct,
                                bool inDeferred) {
  if (AllowKnockBack(info)) {
    CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, inDeferred);
    if (info.GetWeaponMode().IsComboed() && info.GetWeaponMode().GetType() == kWT_Ice) {
      const CVector3f pos(0.f, 0.f, 0.f);
      const CUnitVector3f localDir(GetTransform().TransposeRotate(dir));
      Freeze(mgr, pos, localDir, 1.5f);
    }
  }
}

CVector3f CElitePirateMP1::GetAimPosition(const CStateManager& mgr, float p2) const {
  const CPlayerStateMP1* playerState = GameLogicMP1(mgr).GetPlayerState();
  if (mCollisionActorMgr->GetActive() && playerState->GetIsFiringComboBeam() &&
      playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Wave) {
    if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).GetObjectById(mEnergyAttractorId))) {
      return actor->GetTranslation();
    }
  }
  return GetOrbitPosition(mgr);
}

CVector3f CElitePirateMP1::GetOrbitPosition(const CStateManager& mgr) const {
  if (mLauncherId != kInvalidUniqueId &&
      GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
    if (const CActorMP1* actor =
            static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(mLauncherId))) {
      return GetGrenadeLaunchPos(*actor);
    }
  }
  if (IsUsingBaseCollisionActors()) {
    if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).GetObjectById(mCollisionHeadId))) {
      return actor->GetTranslation();
    }
  }
  return GetLctrTransform(rstl::string_l("lockon_target_LCTR")).GetTranslation();
}

void CElitePirateMP1::TakeDamage(const CVector3f& p1, float p2) {}

const CDamageVulnerabilityMP1* CElitePirateMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

const CDamageVulnerabilityMP1*

CElitePirateMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2, const CVector3f& p3,
                                        const CDamageInfoMP1& p4) const {
  return &CDamageVulnerabilityMP1::sPassThruVulnerability;
}

void CElitePirateMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  switch (type) {
  case kUE_Projectile:
    if (mLauncherId != kInvalidUniqueId) {
      if (CEntityMP1* launcher = GameLogicMP1(mgr).ObjectById(mLauncherId)) {
        GameLogicMP1(mgr).DeliverScriptMsg(launcher, GetUniqueId(), kSM_Action);
      }
    }
    break;
  case kUE_BeginAction: {
    const CTransform4f locator(GetLctrTransform(node));
    const CVector3f delta = locator.GetTranslation() - GetTranslation();
    const CVector3f front = GetTransform().GetColumn(2);
    const float dot = CVector3f::Dot(delta, front);
    CVector3f position = GetTranslation() + dot * front;
    position.SetY(GetTranslation().GetY());
    const CTransform4f xf(CTransform4f::Translate(position));
    CShockWaveMP1GOC::CreateShockWaveGameObject(
        true, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), rstl::string_l("Shock Wave"), xf,
        GetUniqueId(), GetShockWaveInfo(), IsElitePirate() ? 2.f : 1.3f,
        IsElitePirate() ? 0.4f : 0.5f, mData.GetX250(), CObjectId::Invalid());
    GetOwnerGOC()->QueueScriptMsgs(COmegaPirateMP1GOC::GetShockWaveAttackScriptEvent(), mgr);
    break;
  }
  case kUE_DamageOn:
    mDamageOn = true;
    break;
  case kUE_DamageOff:
    mDamageOn = false;
    break;
  case kUE_ScreenShake:
    ProcessStompGround(mgr);
    break;
  case kUE_BecomeShootThrough:
    if (IsUsingBaseCollisionActors()) {
      for (uint i = 0; i < mCollisionActorMgrHead->GetNumCollisionActors(); ++i) {
        const SJointCollisionDescriptionMP1& desc =
            mCollisionActorMgrHead->GetCollisionDescFromIndex(i);
        if (CCollisionActorMP1* actor =
                TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(desc.mActorId))) {
          actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
        }
      }
    }
    break;
  case EUserEventType(0x1b):
    SetCanGrenadeLauncherTrackPlayer(mgr, node.GetValue() != 1);
    break;
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

bool CElitePirateMP1::SpotPlayer(CStateManager& mgr, float arg) {
  if (mAlert) {
    return true;
  }
  return CPatternedMP1::SpotPlayer(mgr, arg);
}

bool CElitePirateMP1::InDetectionRange(CStateManager& mgr, float arg) {
  if (mAlert) {
    return true;
  }
  return CPatternedMP1::InDetectionRange(mgr, arg);
}

bool CElitePirateMP1::ShouldTurn(CStateManager& mgr, float p2) {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f dist(delta.GetX(), delta.GetZ());
  const CVector2f forward(front.GetX(), front.GetZ());
  return CVector2f::GetAngleDiff(forward, dist) > CRelAngle::FromDegrees(15.f).AsRadians();
}

bool CElitePirateMP1::ShouldTaunt(CStateManager& mgr, float p2) { return mTauntTimer <= 0.f; }

bool CElitePirateMP1::ShouldFire(CStateManager& mgr, float p2) {
  return ShouldFireLauncher(mgr, mLauncherId);
}

bool CElitePirateMP1::ShouldFireLauncher(CStateManager& mgr, TUniqueId uid) {
  if (mAttackTimer <= 0.f && uid != kInvalidUniqueId) {
    if (const CActorMP1* actor =
            static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(uid))) {
      const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
      const CVector3f delta = aim - GetTranslation();
      if (delta.MagSquared() >= mMinAttackRange * mMinAttackRange && !ShouldTurn(mgr, 0.f)) {
        const CVector3f origin = GetGrenadeLaunchPos(*actor);
        if (!IsPatternObstructed(mgr, origin, aim)) {
          float angle = mData.GetGrenadeTrajectoryInfo().GetAngleMin();
          float velocity = mData.GetGrenadeTrajectoryInfo().GetVelocityMin();
          const CEPGrenadeLaunchParmsMP1 parms = mData.GetGrenadeTrajectoryInfo();
          const CVector3f target = CElitePirateGrenadeLauncherMP1::PredictTargetPosition(mgr);
          CElitePirateGrenadeLauncherMP1::ComputeLaunchSpeedAndAngle(target, origin, parms, angle,
                                                                     velocity);
          const float cosine = CMath::FastCosR(angle);
          const CVector3f direction(-0.f, CMath::FastSinR(angle), cosine);
          const CVector3f destination = origin + 7.5f * GetTransform().Rotate(direction);
          return !IsPatternObstructed(mgr, origin, destination);
        }
      }
    }
  }
  return false;
}

bool CElitePirateMP1::ShouldAttack(CStateManager& mgr, float p2) {
  const CVector3f dist = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (dist.MagSquared() <= mMinAttackRange * mMinAttackRange) {
    return !ShouldTurn(mgr, 0.f);
  }
  return false;
}

bool CElitePirateMP1::ShouldSpecialAttack(CStateManager& mgr, float p2) {
  if (mAttackTimer <= 0.f && GetAreaId() == GameLogicMP1(mgr).GetPlayer()->GetAreaId()) {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f dist = aimPos - GetTranslation();
    const float magSquared = dist.MagSquared();
    if (magSquared >= mMinAttackRange * mMinAttackRange &&
        magSquared <= mMaxAttackRange * mMaxAttackRange) {
      return __builtin_fabsf(dist.GetY()) < 3.f;
    }
  }
  return false;
}

bool CElitePirateMP1::ShouldCallForBackup(CStateManager& mgr, float arg) {
  return ShouldCallForBackupForLauncher(mgr, arg, mLauncherId);
}

bool CElitePirateMP1::ShouldCallForBackupForLauncher(CStateManager& mgr, float p2,
                                                     TUniqueId uid) const {
  if (!mCalledForBackup && uid == kInvalidUniqueId && mData.CanCallForBackup()) {
    return mPathShaggedTime >= 3.f;
  }
  return false;
}

bool CElitePirateMP1::ShotAt(CStateManager& mgr, float p2) { return mShotAt; }

bool CElitePirateMP1::InPosition(CStateManager& mgr, float p2) {
  const CVector3f dist = mTargetDestPos - GetTranslation();
  return dist.MagSquared() < 25.f;
}

bool CElitePirateMP1::TooClose(CStateManager& mgr, float p2) {
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const CVector3f dist = GetTranslation() - playerPos;
  return dist.MagSquared() < mMinAttackRange * mMinAttackRange;
}

bool CElitePirateMP1::AggressionCheck(CStateManager& mgr, float arg) {
  if (mLauncherId == kInvalidUniqueId && !PathShagged(mgr, arg)) {
    if (!mRunning) {
      const CVector3f dist = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      return dist.MagSquared() > mMaxAttackRange * mMaxAttackRange * 4.f;
    }
    return true;
  }
  return false;
}

bool CElitePirateMP1::AnimOver(CStateManager& mgr, float p2) { return mState == kState_Over; }

void CElitePirateMP1::Run(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mRunning = true;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(1.f, 1.f);
    mLookTracking.StartLookTracking(false);
    UpdatePathDestination(mgr);
    CPatternedMP1::PathFind(mgr, msg, dt);
    break;
  case kStateMsg_Update:
    if (!PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      const CVector3f move =
          mBreadCrumbs.FollowBreadCrumbTrail(GetTranslation(), GetTransform().GetColumn(2));
      if (move.IsNonZero()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      } else if (ShouldTurn(mgr, 0.f)) {
        const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(
            mgr, 0.5f * GetAnimationData()->GetPlaybackRate());
        const CVector3f face = aim - GetTranslation();
        if (face.IsNormalizable()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(CVector3f::skZeroVector, face.AsNormalized(), 1.f));
        }
      }
    }
    break;
  case kStateMsg_Deactivate:
    mRunning = false;
    mLookTracking.StopLookTracking();
    BodyCtrl()->CommandMgr().SetSteeringSpeedRange(mSteeringSpeed, mSteeringSpeed);
    break;
  }
}

void CElitePirateMP1::Halt(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mOnPath = false;
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(CMaterialListMP1(kMT_Wall, kMT_Ceiling, kMT_Character));
    SetMaterialFilter(mgr, filter);
    break;
  }
  case kStateMsg_Deactivate: {
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Remove(CMaterialListMP1(kMT_Wall, kMT_Ceiling, kMT_Character));
    SetMaterialFilter(mgr, filter);
    break;
  }
  }
}

void CElitePirateMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mOnPath = true;
    mAlert = false;
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mLookTracking.StartLookTracking(false);
    UpdatePathDestination(mgr);
    CPatternedMP1::PathFind(mgr, msg, dt);
    mTauntTimer = mData.GetTauntInterval() + Area()->Random().Float() * mData.GetTauntVariance();
    if (TooClose(mgr, 0.f) || CPatternedMP1::PathOver(mgr, 0.f)) {
      BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    }
    break;
  case kStateMsg_Update:
    if (mTauntTimer > 0.f) {
      mTauntTimer -= dt;
    }
    if (!TooClose(mgr, 0.f) && !PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
      break;
    }
    if (PathShagged(mgr, 0.f)) {
      const CVector3f move =
          mBreadCrumbs.FollowBreadCrumbTrail(GetTranslation(), GetTransform().GetColumn(2));
      if (move.IsNonZero()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
        break;
      }
    }
    if (ShouldTurn(mgr, 0.f)) {
      const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(
          mgr, 0.5f * GetAnimationData()->GetPlaybackRate());
      const CVector3f face = aim - GetTranslation();
      if (face.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, face.AsNormalized(), 1.f));
      }
    }
    break;
  case kStateMsg_Deactivate:
    mLookTracking.StopLookTracking();
    break;
  }
}

void CElitePirateMP1::Taunt(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_Zero));
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mState = kState_Over;
      } else {
        const CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
        BodyCtrl()->CommandMgr().DeliverTargetVector(toPlayer);
      }
      break;
    }
    break;
  }
}

void CElitePirateMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (HasPatrolPath(mgr, 0.f)) {
      CPatternedMP1::Patrol(mgr, msg, dt);
      UpdateDest(mgr);
    } else {
      SetDestPos(mLatestLeashPosition);
    }
    mTargetDestPos = mDestPos;
    if (GetSearchPath()) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    if (!PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
          mSteeringBehaviors.Arrival(*this, mTargetDestPos, 25.f), CVector3f::skZeroVector, 1.f));
    }
    break;
  case kStateMsg_Deactivate:
    mAlert = false;
    break;
  }
}

void CElitePirateMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mHitByPlayerProjectile = false;
    mOnPath = false;
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

void CElitePirateMP1::Generate(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_One;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_One:
      if (ShouldTurn(mgr, 0.f)) {
        const CVector3f face = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
        if (face.IsNormalizable()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(CVector3f::skZeroVector, face.AsNormalized(), 1.f));
        }
      } else {
        mState = kState_Zero;
      }
      break;
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector, false, true));
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    SetShotAt(false, mgr);
    ActivateGrenadeLauncher(mgr, true);
    break;
  }
}

void CElitePirateMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update: {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_One, playerPos, false));
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mState = kState_Over;
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(playerPos - GetTranslation());
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    UpdateAttackTimeLeft(mgr);
    break;
  }
}

void CElitePirateMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    break;
  case kStateMsg_Update: {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mState = kState_Two;
        mShockWaveAnim = true;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_Two, playerPos, false));
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mState = kState_Over;
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(playerPos - GetTranslation());
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    UpdateAttackTimeLeft(mgr);
    mShockWaveAnim = false;
    break;
  }
}

void CElitePirateMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    ExtendTouchBounds(mgr, mCollisionRJointIds, skExtendedClawBounds);
    mActiveMaterialSet = 1;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mState = kState_One;
        mAttackingRightClaw = true;
        mCurrAnimId = GetBodyCtrl()->GetCurrentAnimId();
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_One));
      }
      break;
    case kState_One:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mState = kState_Over;
      } else if (mCurrAnimId != GetBodyCtrl()->GetCurrentAnimId()) {
        mState = kState_Two;
        mAttackingRightClaw = false;
        mAttackingLeftClaw = true;
        ExtendTouchBounds(mgr, mCollisionRJointIds, CVector3f::skZeroVector);
        ExtendTouchBounds(mgr, mCollisionLJointIds, skExtendedClawBounds);
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
        if (ShouldAttack(mgr, 0.f)) {
          BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Two));
        }
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mState = kState_Over;
      } else {
        BodyCtrl()->CommandMgr().DeliverTargetVector(
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    UpdateAttackTimeLeft(mgr);
    mAttackingRightClaw = mAttackingLeftClaw = mDamageOn = false;
    mCurrAnimId = -1;
    ExtendTouchBounds(mgr, mCollisionRJointIds, CVector3f::skZeroVector);
    ExtendTouchBounds(mgr, mCollisionLJointIds, CVector3f::skZeroVector);
    mActiveMaterialSet = 0;
    break;
  }
}

void CElitePirateMP1::Cover(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    if (IsUsingBaseCollisionActors()) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mCollisionHeadId))) {
        actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sImmuneVulnerability);
      }
    }
    mLookTracking.StartLookTracking(false);
    UpdatePathDestination(mgr);
    CPatternedMP1::PathFind(mgr, msg, dt);
    if (TooClose(mgr, 0.f) || CPatternedMP1::PathOver(mgr, 0.f)) {
      BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    }
    mStopAttraction = false;
    break;
  case kStateMsg_Update:
    if (mShotAt) {
      mShotAtTimer -= dt;
      if (mShotAtTimer <= 0.f) {
        mShotAt = false;
      }
    }
    mPathShaggedTime = PathShagged(mgr, 0.f) ? mPathShaggedTime + dt : 0.f;
    if (!TooClose(mgr, 0.f) && !PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else if (PathShagged(mgr, 0.f)) {
      const CVector3f move =
          mBreadCrumbs.FollowBreadCrumbTrail(GetTranslation(), GetTransform().GetColumn(2));
      if (move.IsNonZero()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
      }
    } else if (ShouldTurn(mgr, 0.f)) {
      const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(
          mgr, 0.5f * GetAnimationData()->GetPlaybackRate());
      const CVector3f face = aim - GetTranslation();
      if (face.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, face.AsNormalized(), 1.f));
      }
    }
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack) {
      if (IsShieldActive()) {
        SetShieldActive(mgr, false);
      }
    } else {
      if (!IsShieldActive()) {
        SetShieldActive(mgr, true);
      }
      AttractProjectiles(mgr);
      UpdateBlockPose(dt, mgr);
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mLookTracking.StopLookTracking();
    if (IsUsingBaseCollisionActors()) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mCollisionHeadId))) {
        actor->SetDamageVulnerability(mVulnerability);
      }
    }
    mStopAttraction = true;
    break;
  }
}

void CElitePirateMP1::CallForBackup(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kState_Zero;
    mCalledForBackup = true;
    SetShotAt(false, mgr);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kState_Zero:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = kState_Two;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Five, CVector3f::skZeroVector));
      }
      break;
    case kState_Two:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = kState_Over;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    break;
  }
}

void CElitePirateMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(13);
  AddCollisionList(skLeftArmJointList, 3, joints);
  AddCollisionList(skRightArmJointList, 3, joints);
  AddSphereCollisionList(skSphereJointList, 7, joints);
  if (IsUsingBaseCollisionActors()) {
    mCollisionActorMgrHead.reset(
        NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, true));
    mCollisionActorMgrHead->SetActive(mgr, GetActive());
  }
  mCollisionRJointIds.clear();
  mCollisionLJointIds.clear();
  const CSegId segId = GetAnimationData()->GetLocatorSegId(rstl::string_l(skpLeftClawLCTR));
  const SJointCollisionDescriptionMP1 shield = SJointCollisionDescriptionMP1::OBBCollision(
      segId, skLocalShieldBounds, CVector3f::skZeroVector, rstl::string_l("Shield"), 10.f);
  joints.clear();
  joints.push_back(shield);
  mCollisionActorMgr.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  SetupCollisionActorInfo(mgr);
  SetupHealthInfo(mgr);
  CMaterialListMP1 exclude(kMT_CollisionActor, kMT_AIPassthrough, kMT_Player);
  exclude.Add(kMT_Platform);
  SetMaterialFilter(mgr,
                    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), exclude));
  AddMaterial(kMT_ProjectilePassthrough, mgr);
}

void CElitePirateMP1::SetupCollisionActorInfo(CStateManager& mgr) {
  const CDamageVulnerabilityMP1 vulnerability(kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                              kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                              kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
                                              kVN_Deflect, kVN_Deflect, kVN_Deflect, kDT_Ricochet);
  if (IsUsingBaseCollisionActors()) {
    for (uint i = 0; i < mCollisionActorMgrHead->GetNumCollisionActors(); ++i) {
      const SJointCollisionDescriptionMP1& desc =
          mCollisionActorMgrHead->GetCollisionDescFromIndex(i);
      const TUniqueId uid = desc.mActorId;
      if (CCollisionActorMP1* const actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        if (desc.mName == rstl::string_l(skpHeadLCTR)) {
          mCollisionHeadId = uid;
        } else if (IsArmClawCollider(desc.mName, skpRightClawLCTR, skRightArmJointList, 3)) {
          mCollisionRJointIds.push_back(uid);
        } else if (IsArmClawCollider(desc.mName, skpLeftClawLCTR, skLeftArmJointList, 3)) {
          mCollisionLJointIds.push_back(uid);
        }
        if (desc.mName == rstl::string_l(skpLeftClawLCTR)) {
          mShieldId = uid;
        }
        if (uid != mCollisionHeadId) {
          actor->SetDamageVulnerability(vulnerability);
        }
      }
    }
    mCollisionActorMgrHead->AddMaterialList(
        mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough, kMT_Immovable));
  }
  mEnergyAttractorId = mCollisionActorMgr->GetCollisionDescFromIndex(0).mActorId;
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mEnergyAttractorId))) {
    actor->SetWeaponCollisionResponseType(kWCR_None);
  }
  mCollisionActorMgr->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
}

void CElitePirateMP1::AddCollisionList(const CElitePirateMP1::SJointInfo* joints, int count,
                                       rstl::vector< SJointCollisionDescriptionMP1 >& list) const {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId from = animData.GetLocatorSegId(rstl::string_l(joints[i].mFrom));
    const CSegId to = animData.GetLocatorSegId(rstl::string_l(joints[i].mTo));
    if (from.IsValid() && to.IsValid()) {
      const SJointCollisionDescriptionMP1 desc =
          SJointCollisionDescriptionMP1::SphereSubdivideCollision(
              from, to, joints[i].mRadius, joints[i].mSeparation,
              SJointCollisionDescriptionMP1::kOT_One, rstl::string_l(joints[i].mFrom), 10.f);
      list.push_back(desc);
    }
  }
}

void CElitePirateMP1::AddSphereCollisionList(
    const CElitePirateMP1::SSphereJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) const {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId id = animData.GetLocatorSegId(rstl::string_l(joints[i].mName));
    if (id.IsValid()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          id, joints[i].mRadius, rstl::string_l(joints[i].mName), 10.f);
      list.push_back(desc);
    }
  }
}

bool CElitePirateMP1::IsArmClawCollider(TUniqueId uid,
                                        const rstl::reserved_vector< TUniqueId, 7 >& ids) const {
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    if (*it == uid) {
      return true;
    }
  }
  return false;
}

bool CElitePirateMP1::IsArmClawCollider(const rstl::string& name, const char* locator,
                                        const CElitePirateMP1::SJointInfo* joints,
                                        int count) const {
  if (name == rstl::string_l(locator)) {
    return true;
  }
  for (int i = 0; i < count; ++i) {
    if (name == rstl::string_l(joints[i].mFrom)) {
      return true;
    }
  }
  return false;
}

void CElitePirateMP1::ExtendTouchBounds(CStateManager& mgr,
                                        const rstl::reserved_vector< TUniqueId, 7 >& ids,
                                        const CVector3f& bounds) const {
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
      actor->SetExtendedTouchBounds(bounds);
    }
  }
}

void CElitePirateMP1::UpdateTouchBounds(CStateManager& mgr) {
  const float scale = 1.5f * GetModelData()->GetScale().GetX();
  const float heightScale = IsElitePirate() ? 5.f : 1.f;
  const CAABox box(CVector3f(-scale, 0.f, -scale), CVector3f(scale, scale * heightScale, scale));
  SetBoundingBox(mgr, box);
  const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
      GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
      box);
  SetCollisionObject(mgr, object);
  mPathFindSearch.SetRadius(scale);
  mPathFindSearch.SetHeight(3.f * scale);
}

bool CElitePirateMP1::IsShieldActive() const { return mCollisionActorMgr->GetActive(); }

void CElitePirateMP1::SetupHealthInfo(CStateManager& mgr) {
  const CHealthInfoMP1* health = HealthInfo(mgr);
  mHp = health->GetHP();
  if (IsUsingBaseCollisionActors()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mCollisionHeadId))) {
      *actor->HealthInfo(mgr) = *health;
      actor->SetDamageVulnerability(mVulnerability);
    }
  }
  SetupHealthInfoForLauncher(mgr, mLauncherId);
}

void CElitePirateMP1::SetupHealthInfoForLauncher(CStateManager& mgr, TUniqueId uid) const {
  const CHealthInfoMP1* health = GetHealthInfo(mgr);
  if (uid != kInvalidUniqueId) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      *actor->HealthInfo(mgr) =
          CHealthInfoMP1(mData.GetLauncherHP(), health->GetKnockBackResistance());
      actor->SetDamageVulnerability(mVulnerability);
    }
  }
}

void CElitePirateMP1::UpdateHealthInfo(CStateManager& mgr) {
  const float hp = HealthInfo(mgr)->GetHP();
  if (IsUsingBaseCollisionActors()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mCollisionHeadId))) {
      const float damage = hp - actor->HealthInfo(mgr)->GetHP();
      HealthInfo(mgr)->SetHP(hp - damage);
      *actor->HealthInfo(mgr) = *HealthInfo(mgr);
    }
  }
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
  }
}

void CElitePirateMP1::UpdateAILogicTimers(float dt) {
  if (mAttackTimer > 0.f) {
    mAttackTimer -= dt;
  }
  if (mEnergyAbsorbCooldown > 0.f) {
    mEnergyAbsorbCooldown -= dt;
  }
}

TUniqueId CElitePirateMP1::CreateGrenadeLauncher(CStateManager& mgr) const {
  const CAnimationParametersMP1& params = mData.GetLauncherAnimParams();
  if (params.GetACSFile() == gkInvalidAssetId) {
    return kInvalidUniqueId;
  }
  const CAnimResMPT animRes(params.GetACSFile(), CScale3f(GetModelData()->GetScale()),
                            params.GetCharacter(), params.GetInitialAnimation(), true);
  const CBouncyGrenadeDataMP1 grenadeData(
      mData.GetGrenadeVelocityInfo(), mData.GetGrenadeDamageInfo(),
      mData.GetGrenadeElementGenDescId1(), mData.GetGrenadeElementGenDescId2(),
      mData.GetGrenadeElementGenDescId3(), mData.GetGrenadeElementGenDescId4(),
      mData.GetGrenadeNumBounces(), mData.GetGrenadeBounceSfxId(), mData.GetGrenadeExplodeSfxId(),
      !IsElitePirate());
  const CEPGrenadeLauncherDataMP1 data(grenadeData, mData.GetGrenadeModelId(),
                                       mData.GetLauncherParticleGenDescId(),
                                       mData.GetLauncherSfxId(), mData.GetGrenadeTrajectoryInfo());
  return CElitePirateGrenadeLauncherMP1RuntimeGOC::CreateElitePirateGrenadeLauncherGameObject(
      true, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), GetTransform(), animRes,
      CHealthInfoMP1(mData.GetLauncherHP(), 10.f), mVulnerability, mData.GetLauncherActParams(),
      GetUniqueId(), data, 0.f);
}

void CElitePirateMP1::UpdateGrenadeLauncher(CStateManager& mgr, TUniqueId& uid,
                                            const rstl::string& locator) const {
  if (uid != kInvalidUniqueId) {
    if (CActorMP1* actor = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(uid))) {
      actor->SetTransform(CTransform4f(GetLctrTransform(locator)));
    } else {
      uid = kInvalidUniqueId;
    }
  }
}

void CElitePirateMP1::ActivateGrenadeLauncher(CStateManager& mgr, bool active) {
  ActivateGrenadeLauncherById(mgr, active, mLauncherId);
}

void CElitePirateMP1::ActivateGrenadeLauncherById(CStateManager& mgr, bool active,
                                                  TUniqueId uid) const {
  if (uid != kInvalidUniqueId) {
    if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(uid)) {
      GameLogicMP1(mgr).DeliverScriptMsg(entity, GetUniqueId(), active ? kSM_Start : kSM_Stop);
    }
  }
}

CVector3f CElitePirateMP1::GetGrenadeLaunchPos(const CActorMP1& actor) const {
  const CTransform4f locator = actor.GetLocatorTransform(rstl::string_l("lockon_target_LCTR"));
  const CVector3f position =
      actor.GetTranslation() + actor.GetTransform().Rotate(locator.GetTranslation());
  return position;
}

void CElitePirateMP1::UpdateBreadCrumbTrail() {
  const CVector3f pos = GetTranslation();
  if (mPathFindSearch.OnPath(pos) == CPathFindSearchMP1::kR_Success) {
    mBreadCrumbs.Clear();
  }
  mBreadCrumbs.DropBreadCrumb(pos);
}

void CElitePirateMP1::UpdatePathDestination(CStateManager& mgr) {
  mTargetDestPos = GetTranslation();
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const CVector3f dist = GetTranslation() - playerPos;
  const float minRangeSquared = mMinAttackRange * mMinAttackRange;
  if (dist.IsNormalizable() && dist.MagSquared() > minRangeSquared) {
    const CVector3f& dest = playerPos + dist.AsNormalized() * mMinAttackRange;
    mDestPos = dest;
    mTargetDestPos = mDestPos;
  }
}

void CElitePirateMP1::UpdateAttackTimeLeft(CStateManager& mgr) {
  if (Area()->Random().Float() > mData.GetAttackChance()) {
    mAttackTimer = mAverageAttackTime + mAttackTimeVariation * Area()->Random().Float();
  }
}

void CElitePirateMP1::ProcessStompGround(CStateManager& mgr) const {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f delta = GetTranslation() - player.GetTranslation();
  const float distance = delta.Magnitude();
  const float scale = mShockWaveAnim ? 1.f : 0.25f;
  const float magnitude =
      scale * (GetModelData()->GetScale().GetX() * 1.7320508f) + distance * -0.005f;
  if (magnitude > 0.f && player.GetSurfaceRestraint() != CPlayerMP1::kSR_Air &&
      !player.IsInsideFluid()) {
    if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      const float intensity = mShockWaveAnim ? 20.f : 10.f;
      const CVector3f impulse = player.GetMass(mgr) * (intensity * CVector3f(0.f, 1.f, 0.f));
      player.ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
      player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    } else if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() ==
               GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId()) {
      GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
          mgr, CCameraShakeDataMP1::HardVertShake(0.5f, magnitude), true, true);
    }
  }
}

void CElitePirateMP1::StartAbsorbEnergyEffects(CStateManager& mgr, const CTransform4f& xf) {
  if (mEnergyAbsorbCooldown <= 0.f) {
    const TUniqueId uid = CExplosionMP1GOC::CreateExplosionGameObject(
        mgr, *mEnergyAbsorbDesc, *GetOwnerGOC()->EntityGOC()->GetArea(),
        rstl::string_l("Absorb energy Fx"), xf, 0, GetModelData()->GetScale(), skWhite);
    if (uid != kInvalidUniqueId) {
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.GetEnergyAbsorbSfxId(), *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skUpVector,
                                              false, false, 0x7f, GetAreaId().Value());
      mEnergyAbsorbCooldown = 0.25f;
    }
  }
}

void CElitePirateMP1::AttractProjectiles(CStateManager& mgr) {
  if (IsAlive()) {
    if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).GetObjectById(mEnergyAttractorId))) {
      const CVector3f actorPos = actor->GetTranslation();
      const float radius = mData.GetProjectileAttractionRadius();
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
        const CAABox charBox((CVector3f(min)), CVector3f(max));
        const CMaterialFilterMP1 charFilter =
            CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character));
        rstl::reserved_vector< TUniqueId, 1024 > charNearList;
        GameLogicMP1(mgr).BuildNearList(charNearList, charBox, charFilter, nullptr);
        for (auto it = projNearList.begin(); it != projNearList.end(); ++it) {
          if (CGameProjectileMP1* const projectile =
                  TCastToPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).ObjectById(*it))) {
            if (projectile->GetType() != kWT_Missile &&
                projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
                projectile->GetAreaId() == GetAreaId()) {
              const CVector3f actorProjDist = actorPos - projectile->GetTranslation();
              if (CVector3f::Dot(GetTransform().GetColumn(2), actorProjDist) < 0.f) {
                CProjectileWeaponMP1& weapon = projectile->Projectile();
                if (projectile->GetVelocity().IsNormalizable() &&
                    weapon.GetVelocity().IsNormalizable() &&
                    IsClosestEnergyAttractor(mgr, charNearList, projectile->GetTranslation())) {
                  const float dist = actorProjDist.Magnitude();
                  const CVector3f b = projectile->GetTranslation() +
                                      (0.5f * dist) * projectile->GetTransform().GetColumn(2);
                  const CVector3f c = actorPos + CVector3f(-0.f, dist * 0.4f * 0.4f, 0.f);
                  CVector3f p1 =
                      CMath::GetBezierPoint(projectile->GetTranslation(), b, c, actorPos, 0.333f);
                  const CVector3f p2 =
                      CMath::GetBezierPoint(projectile->GetTranslation(), b, c, actorPos, 0.666f);
                  const float length1 = (p1 - projectile->GetTranslation()).Magnitude();
                  const float length2 = (p2 - p1).Magnitude();
                  const float length = length1 + length2 + (actorPos - p2).Magnitude();
                  const float step = projectile->GetVelocity().Magnitude();
                  const CVector3f p3 = CMath::GetBezierPoint(projectile->GetTranslation(), b, c,
                                                             actorPos, step / length);
                  const CVector3f look = p3 - projectile->GetTranslation();
                  if (look.IsNormalizable()) {
                    CTransform4f xf(CTransform4f::LookAt(CVector3f::skZeroVector, look,
                                                         CVector3f::skUpVector, 1.9073486e-06f));
                    xf.Orthonormalize();
                    weapon.SetWorldSpaceOrientation(xf);
                    const CVector3f& oldVelocity = weapon.GetVelocity();
                    const CVector3f direction = weapon.GetVelocity().AsNormalized();
                    const CVector3f velocity =
                        oldVelocity * (1.f - 0.6f) + direction * 0.8f * 0.6f;
                    weapon.SetVelocity(velocity);
                  }
                }
              }
              SetShotAt(true, mgr);
            }
          }
        }
      }
    }
  }
}

void CElitePirateMP1::UpdateBlockPose(float dt, CStateManager& mgr) {
  if (mShotAt && !GetBodyCtrl()->IsFrozen()) {
    mAbsorbUpdateTimer += dt;
    if (mAbsorbUpdateTimer >= 3.f) {
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Turn ||
          !GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsMoving()) {
        bool playerAbove = false;
        if (IsUsingBaseCollisionActors()) {
          if (const CCollisionActorMP1* head = TCastToConstPtr< CCollisionActorMP1 >(
                  GameLogicMP1(mgr).GetObjectById(mCollisionHeadId))) {
            const float headY = head->GetTranslation().GetY();
            const float height = headY - GetTranslation().GetY();
            playerAbove =
                headY + height * -0.5f <= GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY();
          }
        }
        const pas::EAdditiveReactionType type =
            playerAbove || TooClose(mgr, 0.f) ? pas::kART_Seven : pas::kART_Five;
        BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveReactionCmdMP1(type, 1.f, false, true));
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCAdditiveReactionCmdMP1(pas::kART_Six, 1.f, false, true));
      }
      mAbsorbUpdateTimer = 0.f;
    }
  }
}

bool CElitePirateMP1::IsClosestEnergyAttractor(
    CStateManager& mgr, const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
    const CVector3f& pos) const {
  const float dist = (pos - GetTranslation()).MagSquared();
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (const TUniqueId& id : nearList) {
    if (const CPatternedMP1* actor =
            TCastToConstPtr< CPatternedMP1 >(logic.GetObjectById(id))) {
      if (actor->GetUniqueId() != GetUniqueId() && actor->IsEnergyAttractor()) {
        const CVector3f otherDelta = pos - actor->GetTranslation();
        if (otherDelta.MagSquared() < dist) {
          return false;
        }
      }
    }
  }
  return true;
}

void CElitePirateMP1::SetShotAt(bool shotAt, CStateManager& mgr) {
  if (IsElitePirate() && mHp > 0.f && shotAt) {
    if (HealthInfo(mgr)->GetHP() / mHp <= xbcc_) {
      xbcc_ -= 0.2f;
      mShotAt = true;
    }
  } else {
    mShotAt = shotAt;
  }
  if (mShotAt) {
    mShotAtTimer = Area()->Random().Float() * mData.GetShotAtTimeVariance() + mData.GetShotAtTime();
  } else {
    mShotAtTimer = 0.f;
  }
}

void CElitePirateMP1::ReDirectDamage(CStateManager& mgr, TUniqueId uid) const {
  if (IsUsingBaseCollisionActors()) {
    if (const CWeaponMP1* weapon =
            TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      CDamageInfoMP1 damage = weapon->GetCurrentDamageInfo();
      damage.SetRadius(0.f);
      GameLogicMP1(mgr).ApplyDamage(mgr, uid, mCollisionHeadId, weapon->GetOwnerId(), damage,
                                    NStateManagerLogicDefaults::default_damage_filter(),
                                    NStateManagerLogicDefaults::default_knockback_dir(),
                                    rstl::optional_object< CVector3f >(), true);
    }
  }
}

bool CElitePirateMP1::AllowKnockBack(const CDamageInfoMP1& info) const {
  if (IsAlive() && !info.GetWeaponMode().IsComboed() &&
      info.GetWeaponMode().GetType() == kWT_Plasma) {
    return false;
  }
  return true;
}

CPathFindSearchAdapterMP1* CElitePirateMP1::GetSearchPath() { return &mPathFindSearch; }

bool CElitePirateMP1::IsUsingBaseCollisionActors() const { return true; }

bool CElitePirateMP1::IsElitePirate() const { return true; }

CShockWaveInfoMP1 CElitePirateMP1::GetShockWaveInfo() const {
  return CShockWaveInfoMP1(mData.GetShockwaveParticleDescId(), mData.GetShockwaveDamageInfo(),
                           16.5217f, mData.GetShockwaveElectricDescId(),
                           mData.GetShockwaveElectric2DescId());
}

int CElitePirateMP1::GetGrenadeLauncherKnockBackSeverity() const { return pas::kS_Eight; }

void CElitePirateMP1::DeliverGrenadeLauncherKnockBackCmd() {
  if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentAdditiveStateId() == pas::kAS_AdditiveReaction) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_StopReaction));
  }
  const pas::ESeverity severity = pas::ESeverity(GetGrenadeLauncherKnockBackSeverity());
  BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(GetTransform().GetColumn(2), severity));
}

void CElitePirateMP1::SetCanGrenadeLauncherTrackPlayer(CStateManager& mgr, bool canTrack) {
  SetCanGrenadeLauncherTrackPlayerById(mgr, canTrack, mLauncherId);
}

void CElitePirateMP1::SetCanGrenadeLauncherTrackPlayerById(CStateManager& mgr, bool canTrack,
                                                           TUniqueId uid) {
  if (uid != kInvalidUniqueId) {
    if (CElitePirateGrenadeLauncherMP1* launcher =
            static_cast< CElitePirateGrenadeLauncherMP1* >(GameLogicMP1(mgr).ObjectById(uid))) {
      launcher->SetCanTrackPlayer(canTrack);
    }
  }
}

void CElitePirateMP1::SetShieldActive(CStateManager& mgr, bool active) {
  mCollisionActorMgr->SetActive(mgr, active);
  if (IsUsingBaseCollisionActors()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mShieldId))) {
      actor->SetActive(!active);
    }
  }
}
