#include "MetroidPrime/Enemies/CMetroidBetaMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "Collision/CCollidableAABox.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidBetaMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CStaticInterferenceMP1.hpp"

using namespace NTypedefToMP1Type;

const int CMetroidBetaDataMP1::skMinProperties = 23;
const int CMetroidBetaDataMP1::skNumProperties = 23;

const float CMetroidBetaMP1::skCloseDistSquared = 25.f;
const float CMetroidBetaMP1::skSlowDownDist = 15.f;
const float CMetroidBetaMP1::skSeparationDist = 5.f;
const float CMetroidBetaMP1::skTurnThreshold = CRelAngle::FromDegrees(15.f).AsRadians();
const float CMetroidBetaMP1::skFOVThreshold = CRelAngle::FromDegrees(45.f).AsRadians();
const float CMetroidBetaMP1::skAttackHeightThreshold = 0.5f;
const float CMetroidBetaMP1::skBetaAttackHeightOffset = -1.25f;
const float CMetroidBetaMP1::skPhaseDelta = 0.17f;
const ushort CMetroidBetaMP1::skElectricRndSeed = 1469;
const int CMetroidBetaMP1::skNumElectricSubDivisions = 3;
const float CMetroidBetaMP1::skMaxElectricAmplitude = 0.5f;
const float CMetroidBetaMP1::skGunFeedbackDelta = 0.1f;
const float CMetroidBetaMP1::skCounterFeedbackDelta = 0.3f;
const float CMetroidBetaMP1::skMinLeashLength = 5.f;
const float CMetroidBetaMP1::skHUDStaticTime = 0.2f;
const float CMetroidBetaMP1::skMinHeightVelSq = 0.01f;
const float CMetroidBetaMP1::skNoMoreGrowthFromSuckingStage = 2.f;
const float CMetroidBetaMP1::skMinSoundVolumePer = 0.67f;
const float CMetroidBetaMP1::skAttackHeight = 3.5f;
const float CMetroidBetaMP1::skCollisionActorMass = 1000.f;
const float CMetroidBetaMP1::skShrinkGrowthTimePer = 0.25f;
const float CMetroidBetaMP1::skShrinkGrowthPer = 0.5f;
const float CMetroidBetaMP1::skMinChargeTime = 0.5f;
const CVector3f CMetroidBetaMP1::skChargingBounds(1.f, 1.f, 1.f);
const CVector3f CMetroidBetaMP1::skTentacleSourcePosOffset(-0.2f, 0.f, -0.3f);
const char* const CMetroidBetaMP1::skLTentacleJoint = "L_Claw_1";
const char* const CMetroidBetaMP1::skRTentacleJoint = "R_Claw_1";
const char* const CMetroidBetaMP1::skMetroidCenterJoint = "Pelvis";
const char* const CMetroidBetaMP1::skMetroidTopJoint = "head_center";
const char* const CMetroidBetaMP1::skMetroidLeftArmJoint = "L_Arm_1";

// The game inlines it. The name is a guess.
static inline void SetEntityScale(CActorMP1& actor, float scale) {
  if (actor.HasModelData()) {
    actor.ModelData()->SetEntityScale(CScale3f(scale, scale, scale), *actor.GetOwnerGOC()->EntityGOC());
  }
}

CMetroidBetaDataMP1::CMetroidBetaDataMP1(const SLdrMetroidBetaMP1& properties)
: mFrozenVulnerability(SLdrVulnerabilityToVulnerabilityMP1(properties.mFrozenVulnerability))
, mEnergyDrainVulnerability(SLdrVulnerabilityToVulnerabilityMP1(properties.mEnergyDrainVulnerability))
, mEnergyDrainPerSec(properties.mEnergyDrainPerSec)
, mMaxEnergyDrainAllowed(properties.mMaxEnergyDrainAllowed)
, mBreakLeashEnergyDrain(properties.mBreakLeashEnergyDrain)
, mTelegraphAttackTime(properties.mTelegraphAttackTime)
, mSpecialAttackTime(properties.mSpecialAttackTime)
, xe4_(properties.x44c_)
, mMaxGrowthScale(properties.mMaxGrowthScale)
, mStage2GrowthEnergy(properties.mStage2GrowthEnergy)
, mStage3GrowthEnergy(properties.mStage3GrowthEnergy)
, mElectricParticleId(properties.mElectricParticleId)
, mElectricSwooshEffectId(properties.mElectricSwooshEffectId)
, mElectricMorphBallHitEffectId(properties.mElectricMorphBallHitEffectId)
, mElectricGunHitEffectId(properties.mElectricGunHitEffectId)
, mElectricGunFeedbackId(properties.mElectricGunFeedbackId)
, mStartsInWall(properties.mStartsInWall) {}

CMetroidBetaMP1::CMetroidBetaMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                 const CTransform4f& xf, const CModelDataMP1& mData,
                                 const CPatternedInfoMP1& pInfo, const CActorParametersMP1& aParms,
                                 const CMetroidBetaDataMP1& metroidData)
: CPatternedMP1(kPA_MetroidBeta, kFT_One, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, aParms, CKnockBackMgrMP1::kCS_Large)
, mParticleData(mgr)
, mProgState(-1)
, mData(metroidData)
, mTeamMgr(kInvalidUniqueId)
, mPathFind(nullptr, 1 | 2, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mLeftClaw()
, mRightClaw()
, mCollisionManager(nullptr)
, mPelvisCollisionId(kInvalidUniqueId)
, mAttackCooldown(0.f)
, mTelegraphTimer(0.f)
, mDrainedEnergy(0.f)
, mInterferenceTime(0.f)
, mSpecialAttackTime(0.f)
, mTargetPos(CVector3f::skZeroVector)
, mGrowthScale(GetModelData()->GetScale().GetX())
, mGenerateStartScale(GetModelData()->GetScale().GetX())
, mInitialScale(GetModelData()->GetScale().GetX())
, mGenerateDuration(0.f)
, mGrowthEnergy(0.f)
, mPreviousGrowthEnergy(0.f)
, mElectricDesc(NParticleUtilsMP1::build_gen_description(
      metroidData.GetElectricParticleId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mElectricSwooshDesc(NParticleUtilsMP1::build_swoosh_description(
      metroidData.GetElectricSwooshEffectId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mBallHitDesc(NParticleUtilsMP1::build_gen_description(
      metroidData.GetElectricMorphBallHitEffectId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mGunHitDesc(NParticleUtilsMP1::build_gen_description(
      metroidData.GetElectricGunHitEffectId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mGunFeedbackDesc(NParticleUtilsMP1::build_gen_description(
      metroidData.GetElectricGunFeedbackId(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mElectricGen(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mElectricDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mElectricSwoosh(NParticleUtilsMP1::swoosh_build(
      mElectricSwooshDesc, info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mBallHitGen(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mBallHitDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mGunHitGen(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mGunHitDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mGunFeedbackGen(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mGunFeedbackDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mParticlePhase(0.f)
, mRandom(skElectricRndSeed)
, mShotSeverity(0.f)
, mBreakLeashHurts(false)
, mSuckingEnergy(false)
, mAlert(false)
, mShotAt(false)
, mGrowing(false)
, mCharging(false)
, mChargeHurts(false)
, mHitHard(false)
, mDamagedThisFrame(false)
, mOvercharged(false) {
  mElectricGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mBallHitGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGunHitGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mElectricSwoosh->HACK_PreGenerate(mElectricSwoosh->GetNodeCount() - 1);
  SetParticlesDrawnApart(true);
}

CMetroidBetaMP1::~CMetroidBetaMP1() {}

void* CMetroidBetaMP1::TypesMatch(int type) const {
  if (type == kTI_CMetroidBetaMP1) {
    return const_cast< CMetroidBetaMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CMetroidBetaMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    mDamagedThisFrame = false;
    if (CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId()) == nullptr) {
      SwarmAdd(mgr);
    }
    CPatternedMP1::Think(dt, mgr);
    CTransform4f xf = GetTransform();
    if (!close_enough(xf.GetColumn(1), CVector3f::skUpVector, 0.0001f)) {
      xf.MakeUpright();
      SetTransform(xf);
    }
    mCollisionManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
    UpdateHealthInfo(mgr);
    UpdateAILogicTimers(dt, mgr);
    UpdateParticleEffects(dt, mgr);
  }
}

void CMetroidBetaMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    BodyCtrl()->Activate(mgr);
    SetupCollisionManager(mgr);
    UpdateSoundVolume();
    mLeftClaw = GetAnimationData()->GetLocatorSegId(rstl::string_l(skLTentacleJoint));
    mRightClaw = GetAnimationData()->GetLocatorSegId(rstl::string_l(skRTentacleJoint));
    break;
  case kSM_Activate:
    mCollisionManager->SetActive(mgr, true);
    break;
  case kSM_Deactivate:
    mCollisionManager->SetActive(mgr, false);
    SwarmRemove(mgr);
    break;
  case kSM_Deleted:
    mCollisionManager->Destroy(mgr);
    SwarmRemove(mgr);
    break;
  case kSM_Damage:
  case kSM_InvulnDamage:
    if (!mDamagedThisFrame) {
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        if (const CGameProjectileMP1* projectile = TCastToConstPtr< CGameProjectileMP1 >(
                GameLogicMP1(mgr).GetObjectById(actor->GetLastTouchedObject()))) {
          if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
            const CDamageVulnerabilityMP1& vulnerability = *actor->GetDamageVulnerability();
            const CDamageInfoMP1& damage = projectile->GetCurrentDamageInfo();
            ApplyGrowth(damage.GetDamage(), mgr);
            if (vulnerability.WeaponHits(damage.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No)) {
              if (damage.GetWeaponMode().IsCharged() || damage.GetWeaponMode().IsComboed() ||
                  damage.GetWeaponMode().GetType() == kWT_Missile) {
                mHitHard = true;
                mShotSeverity += 1.f;
              }
              KnockBack(projectile->GetVelocity(), mgr, damage, damage.GetKnockBackPower(), true, false);
            }
            if (mSuckingEnergy) {
              mShotSeverity += skGunFeedbackDelta;
            }
            mAlert = true;
          }
        }
      } else if (const CWeaponMP1* weapon =
                     TCastToConstPtr< CWeaponMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
        CDamageInfoMP1 damage = weapon->GetCurrentDamageInfo();
        damage.SetRadius(0.f);
        GameLogicMP1(mgr).ApplyDamage(mgr, uid, mPelvisCollisionId, weapon->GetOwnerId(), damage,
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
      }
      mDamagedThisFrame = true;
    }
    break;
  case kSM_Alert:
    mAlert = true;
    break;
  case kSM_Touched:
    if (const CCollisionActorMP1* actor =
            TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      if (HealthInfo(mgr)->GetHP() > 0.f) {
        const TUniqueId touched = actor->GetLastTouchedObject();
        if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() && mCurDamageRemTime <= 0.f) {
          CDamageInfoMP1 damage = GetContactDamage();
          damage.SetDamage(0.5f * damage.GetDamage());
          if (mCharging && mChargeHurts) {
            damage = GetContactDamage();
          }
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(),
                                        GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                                        damage, NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(),
                                        rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
          mChargeHurts = false;
        }
      }
    }
    break;
  case kSM_InitializedInArea: {
    if (mTeamMgr == kInvalidUniqueId) {
      mTeamMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
    }
    {
      const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
      if (area) {
        const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
        mPathFind.SetArea(logic->GetPathArea());
      }
      TrySetupModernPathFindSearch(mgr);
      const float scale = 0.75f * GetModelData()->GetScale().GetX();
      const CAABox box(CVector3f(-scale, -2.f * scale, -scale), CVector3f(scale, 2.f * scale, scale));
      SetBoundingBox(mgr, box);
      const rstl::ncrc_ptr< CCollidableObject > object = rstl::make_ncrc_ptr< CCollidableAABox >(
          GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()), box);
      SetCollisionObject(mgr, object);
    }
    break;
  }
  case kSM_SuspendedMove:
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
}

void CMetroidBetaMP1::Render(const CStateManager& mgr) const {
  CPatternedMP1::Render(mgr);
  if (mSuckingEnergy) {
    CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
    NParticleUtilsMP1::render_particle(mgr, state, *mElectricGen, 1.f);
    NParticleUtilsMP1::render_particle(mgr, state, *mElectricSwoosh, 1.f);
    if (mShotSeverity > 0.f) {
      NParticleUtilsMP1::render_particle(mgr, state, *mGunFeedbackGen, 1.f);
    }
  }
}

void CMetroidBetaMP1::RenderHitBallEffect(const CStateManager& mgr) const {
  if (mSuckingEnergy) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mBallHitGen, 1.f);
  }
}

void CMetroidBetaMP1::RenderHitGunEffect(const CStateManager& mgr) const {
  if (mSuckingEnergy) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mGunHitGen, 1.f);
  }
}

void CMetroidBetaMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (!GetModelData()->HasModel()) {
    return;
  }
  if (!GetPreRenderClipped() || IsSuckingEnergy()) {
    if (CanRenderUnsorted(mgr)) {
      Render(mgr);
    } else {
      EnsureRendered(mgr);
    }
  }
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (gameLogic.GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_XRay && GetDrawShadow() &&
      GetPreventRenderRequests() <= 0 && GetShadow()->Valid() && planes.BoxInFrustumPlanes(GetShadow()->GetBounds())) {
    GetShadow()->AddToRenderer(*gameLogic.RenderCommandState());
  }
}

void CMetroidBetaMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (IsAlive()) {
    if (CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
      if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        if (projectile->HasAttrib(CWeaponMP1::kPA_Charged) && !projectile->HasAttrib(CWeaponMP1::kPA_Ice)) {
          mDrainedEnergy = mData.GetMaxEnergyDrainAllowed() * GetDamageMultiplier();
          mShotSeverity = 1.f;
          mBreakLeashHurts = false;
          mOvercharged = true;
        } else {
          const CDamageVulnerabilityMP1* vulnerability = GetDamageVulnerability();
          if (projectile->HasAttrib(CWeaponMP1::kPA_Ice) &&
              vulnerability->WeaponHits(CWeaponModeMP1(kWT_Ice), CDamageVulnerabilityMP1::kRD_No)) {
            float multiplier = 1.f;
            if (projectile->HasAttrib(CWeaponMP1::kPA_Charged)) {
              multiplier = 2.f;
            }
            const CVector3f relativePos = projectile->GetTranslation() - GetTranslation();
            const CVector3f velocity = projectile->GetVelocity();
            const CUnitVector3f direction(GetTransform().TransposeRotate(velocity));
            Freeze(mgr, relativePos, direction, multiplier * GetFreezeDuration());
            mBreakLeashHurts = false;
          }
          mShotSeverity += skGunFeedbackDelta;
        }
        mShotAt = true;
      }
    }
    CPatternedMP1::Touch(actor, mgr);
  }
}

void CMetroidBetaMP1::CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                                   CStateManager& mgr) {
  if (mCharging) {
    static const CMaterialListMP1 stopMaterials(kMT_Ceiling, kMT_Wall, kMT_Character);
    for (int i = 0; i < list.GetCount(); ++i) {
      if (list.GetItem(i).GetMaterialLeft().SharesMaterials(stopMaterials)) {
        mSpecialAttackTime += 3.f * mPreThinkDt;
        break;
      }
    }
  }
  CPatternedMP1::CollidedWith(uid, list, mgr);
}

void CMetroidBetaMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType event, float dt) {
  bool handled = false;
  switch (event) {
  case kUE_GenerateEnd:
    AddMaterial(kMT_Solid, mgr);
    handled = true;
    break;
  default:
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, event, dt);
  }
}

CVector3f CMetroidBetaMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mPelvisCollisionId))) {
    return actor->GetTranslation();
  }
  return CPatternedMP1::GetAimPosition(mgr, dt);
}

CVector3f CMetroidBetaMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                              const CVector3f& aimPos) {
  const CTransform4f& xf = GetTransform();
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f offset = GetTranslation() - player.GetTranslation();
  const CVector3f direction(offset.GetX(), 0.f, offset.GetZ());
  const CVector3f forward =
      direction.IsNormalizable() ? direction.AsNormalized() : player.GetTransform().GetColumn(2);
  const float range = 0.5f * GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
  CVector3f result = player.GetTranslation() + range * forward;
  result.SetY(skAttackHeight + player.GetTranslation().GetY());
  return result;
}

const CDamageVulnerabilityMP1* CMetroidBetaMP1::GetDamageVulnerability() const {
  if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
    return &mData.GetFrozenVulnerability();
  }
  if (mSuckingEnergy) {
    return &mData.GetEnergyDrainVulnerability();
  }
  if (mGrowing && !GetBodyCtrl()->IsFrozen()) {
    return &mData.GetEnergyDrainVulnerability();
  }
  return CAiMP1::GetDamageVulnerability();
}

const CDamageVulnerabilityMP1* CMetroidBetaMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                                       const CVector3f& p3,
                                                                       const CDamageInfoMP1& p4) const {
  return GetDamageVulnerability();
}

EWeaponCollisionResponseTypes
CMetroidBetaMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2, const CVector3f& p3,
                                          const CWeaponModeMP1& mode, int p5) const {
  EWeaponCollisionResponseTypes response = static_cast< EWeaponCollisionResponseTypes >(34);
  const bool frozen = GetBodyCtrl()->GetPercentageFrozen() > 0.f;
  if (!GetDamageVulnerability()->WeaponHurts(mode, CDamageVulnerabilityMP1::kRD_No) && !frozen) {
    response = static_cast< EWeaponCollisionResponseTypes >(66);
  }
  return response;
}

bool CMetroidBetaMP1::IsSuckingEnergy() const { return mSuckingEnergy && !GetBodyCtrl()->IsFrozen(); }

bool CMetroidBetaMP1::IsAttacking() const { return GetBodyCtrl()->GetLocomotionType() == pas::kLT_Internal6; }

bool CMetroidBetaMP1::AttackOver(CStateManager& mgr, float p2) { return false; }

bool CMetroidBetaMP1::PathShagged(CStateManager& mgr, float p2) {
  if (GetSearchPath() != nullptr) {
    return GetSearchPath()->IsShagged();
  }
  return false;
}

bool CMetroidBetaMP1::Attacked(CStateManager& mgr, float p2) {
  if (mGrowthEnergy - mPreviousGrowthEnergy > 0.f) {
    if (mPreviousGrowthEnergy < mData.GetStage2GrowthEnergy()) {
      return mGrowthEnergy >= mData.GetStage2GrowthEnergy();
    }
    if (mGrowthEnergy >= mData.GetStage3GrowthEnergy()) {
      return true;
    }
  }
  return false;
}

bool CMetroidBetaMP1::ShotAt(CStateManager& mgr, float p2) { return mShotAt; }

bool CMetroidBetaMP1::ShouldAttack(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.IsInsideFluid() || GetAreaId() != player.GetAreaId() || mAttackCooldown > 0.f) {
    return false;
  }
  if (player.GetOrbitState() == CPlayerMP1::kOS_ForcedOrbitObject ||
      player.GetOrbitState() == CPlayerMP1::kOS_Grapple ||
      player.GetGrappleState() != CPlayerMP1::kGS_None ||
      player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    return false;
  }
  const CVector3f source = GetTentacleSourcePos();
  const CVector3f target = ComputeTargetPos(mgr);
  const CVector3f direction = target - source;
  const float maxAttackRange = mMaxAttackRange;
  float minRange = mMinAttackRange;
  const float margin = 0.25f * (maxAttackRange - minRange);
  const float distanceSq = direction.MagSquared();
  minRange = margin + minRange;
  const float maxRange = maxAttackRange - margin;
  const float minRangeSq = minRange * minRange;
  const float maxRangeSq = maxRange * maxRange;
  if (distanceSq < minRangeSq || distanceSq > maxRangeSq) {
    return false;
  }
  if (IsPatternObstructed(mgr, source, target)) {
    return false;
  }
  if (const CScriptTeamAiMgrMP1* aiMgr =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(mTeamMgr))) {
    return uint(aiMgr->GetProjectileAttackers().size()) < aiMgr->GetProjectileRoleCount();
  }
  return true;
}

bool CMetroidBetaMP1::ShouldSpecialAttack(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (GetAreaId() == player.GetAreaId() && mAttackCooldown <= 0.f) {
    const CVector3f target = player.GetAimPosition(mgr, 0.f);
    const CVector3f direction = target - GetTranslation();
    if (direction.MagSquared() < mMinAttackRange * mMinAttackRange && !ShouldTurn(mgr, 0.f) &&
        !IsPatternObstructed(mgr, GetTranslation(), target)) {
      if (CScriptTeamAiMgrMP1* aiMgr = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
        if (aiMgr->IsPartOfTeam(GetUniqueId())) {
          return aiMgr->StartMeleeAttack(GetUniqueId());
        }
      }
      return true;
    }
  }
  return false;
}

bool CMetroidBetaMP1::InAttackPosition(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f direction = GetTranslation() - player.GetTranslation();
  const CVector3f playerForward = player.GetTransform().GetColumn(2);
  float maxAngle = skFOVThreshold;
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    maxAngle = CMath::skPi;
  }
  if (CVector2f::GetAngleDiff(CVector2f(direction.GetX(), direction.GetZ()),
                              CVector2f(playerForward.GetX(), playerForward.GetZ())) < maxAngle &&
      CVector3f::Dot(direction, GetTransform().GetColumn(2)) < 0.f) {
    if ((player.GetTranslation() - GetTranslation()).MagSquared() < mMaxAttackRange * mMaxAttackRange) {
      const float height = GetTranslation().GetY();
      const float playerHeight = player.GetTranslation().GetY();
      if (height > playerHeight && height < playerHeight + skAttackHeightThreshold) {
        const CVector3f source = GetTentacleSourcePos();
        const CVector3f target = ComputeTargetPos(mgr);
        return !IsPatternObstructed(mgr, source, target);
      }
    }
  }
  return false;
}

bool CMetroidBetaMP1::StartAttack(CStateManager& mgr, float p2) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.IsInsideFluid() || GetAreaId() != player.GetAreaId() || mAttackCooldown > 0.f) {
    return false;
  }
  if (player.GetOrbitState() == CPlayerMP1::kOS_ForcedOrbitObject ||
      player.GetOrbitState() == CPlayerMP1::kOS_Grapple ||
      player.GetGrappleState() != CPlayerMP1::kGS_None ||
      player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    return false;
  }
  const CVector3f source = GetTentacleSourcePos();
  const CVector3f target = ComputeTargetPos(mgr);
  const CVector3f direction = target - source;
  const float distanceSq = direction.MagSquared();
  const float minRange = mMinAttackRange;
  const float maxRange = mMaxAttackRange;
  const float minRangeSq = minRange * minRange;
  const float maxRangeSq = maxRange * maxRange;
  if (distanceSq < minRangeSq || distanceSq > maxRangeSq) {
    return false;
  }
  if (IsPatternObstructed(mgr, source, target)) {
    return false;
  }
  if (CScriptTeamAiMgrMP1* aiMgr = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
    if (aiMgr->IsPartOfTeam(GetUniqueId())) {
      return aiMgr->StartRangedAttack(GetUniqueId());
    }
  }
  return true;
}

bool CMetroidBetaMP1::BreakAttack(CStateManager& mgr, float p2) { return mHitHard; }

bool CMetroidBetaMP1::InDetectionRange(CStateManager& mgr, float arg) {
  if (mAlert) {
    return mAlert;
  }
  return CPatternedMP1::InDetectionRange(mgr, arg) &&
         !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid();
}

bool CMetroidBetaMP1::InPosition(CStateManager& mgr, float p2) {
  const CVector3f direction = mTargetPos - GetTranslation();
  return direction.MagSquared() < 25.f;
}

bool CMetroidBetaMP1::ShouldTurn(CStateManager& mgr, float p2) {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const CVector2f direction(delta.GetX(), delta.GetZ());
  const CVector3f forwardColumn = GetTransform().GetColumn(2);
  const CVector2f forward(forwardColumn.GetX(), forwardColumn.GetZ());
  return CVector2f::GetAngleDiff(forward, direction) > skTurnThreshold;
}

bool CMetroidBetaMP1::ShouldWallHang(CStateManager& mgr, float p2) { return mData.StartsInWall(); }

bool CMetroidBetaMP1::AnimOver(CStateManager& mgr, float p2) { return mProgState == 3; }

void CMetroidBetaMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAlert = false;
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId());
    if (role != nullptr) {
      mDestPos = role->GetTeamPosition();
    } else {
      mDestPos = UpdateTeamPosition(mgr, CTeamAiRoleMP1(GetUniqueId()),
                           GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    }
    mTargetPos = mDestPos;
    CPatternedMP1::PathFind(mgr, kStateMsg_Activate, 0.f);
    break;
  }
  case kStateMsg_Update:
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f) && !PathOver(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId());
      if (role != nullptr) {
        mTargetPos = role->GetTeamPosition();
      } else {
        mTargetPos = UpdateTeamPosition(mgr, CTeamAiRoleMP1(GetUniqueId()),
                               GameLogicMP1(mgr).GetPlayer()->GetTranslation());
      }
      ApplyForwardSteering(mgr, mTargetPos);
    }
    ApplySeparationBehavior(mgr);
    break;
  }
  AdjustPathFindSteering(mgr);
}

void CMetroidBetaMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Update: {
    const CVector3f direction = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (ShouldTurn(mgr, 0.f) && direction.IsNormalizable()) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
    } else {
      const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamMgr, GetUniqueId());
      const CVector3f target = role != nullptr
                                   ? role->GetTeamPosition()
                                   : UpdateTeamPosition(mgr, CTeamAiRoleMP1(GetUniqueId()),
                                                        GameLogicMP1(mgr).GetPlayer()->GetTranslation());
      const CVector3f arrivalPos(GetTranslation().GetX(), target.GetY(), GetTranslation().GetZ());
      const CVector3f arrival = mSteeringBehaviors.Arrival(*this, arrivalPos, 0.5f);
      if (arrival.MagSquared() > skMinHeightVelSq) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
      }
    }
    break;
  }
  }
}

void CMetroidBetaMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const bool frozen = GetBodyCtrl()->IsFrozen();
  mSuckingEnergy = !frozen;
  switch (msg) {
  case kStateMsg_Activate: {
    mProgState = 2;
    mDrainedEnergy = 0.f;
    mBreakLeashHurts = !frozen;
    mShotSeverity = 0.f;
    CGameArea& area = *player.GetOwnerGOC()->EntityGOC()->GetArea();
    mElectricSwoosh.reset(NParticleUtilsMP1::swoosh_build(
        mElectricSwooshDesc, area.GetSceneProxy(),
        NParticleUtilsMP1::build_params(mgr, area, player.GetOwnerGOC()->EntityGOC(), player.GetParticleData())));
    const CTransform4f cameraXf = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraTransform(mgr);
    mElectricSwoosh->MPT_SetOrientation(cameraXf.GetRotation());
    mElectricSwoosh->HACK_PreGenerate(mElectricSwoosh->GetNodeCount() - 1);
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal6);
    if (!frozen) {
      player.PlayerEnergyDrain().AddEnergyDrainSource(GetUniqueId(), 1.f);
      if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
        player.SetOrbitState(CPlayerMP1::kOS_ForcedOrbitObject, mgr);
        player.SetOrbitTargetId(GetUniqueId(), mgr);
      }
    }
    break;
  }
  case kStateMsg_Update: {
    if (!frozen) {
      SuckEnergyFromTarget(dt, mgr);
    }
    const CVector3f target = ComputeTargetPos(mgr);
    const CVector3f offset = GetTranslation() - target;
    const CVector3f direction(offset.GetX(), 0.f, offset.GetZ());
    if (direction.MagSquared() >= mMinAttackRange * mMinAttackRange) {
      const CVector3f destination = target + mMinAttackRange * direction.AsNormalized();
      const CVector3f seek = mSteeringBehaviors.Seek(*this, destination);
      BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(seek, CVector3f::skZeroVector, 1.f));
    }
    const CVector3f face = -direction;
    if (face.IsNormalizable()) {
      const CVector3f normal = face.AsNormalized();
      const CVector3f forward = GetTransform().GetColumn(2);
      const CQuaternion rotation =
          CQuaternion::LookAt(CUnitVector3f(forward.GetX(), forward.GetY(), forward.GetZ()),
                              CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ()),
                              CRelAngle::FromDegrees(360.f));
      const CQuaternion orientation = CQuaternion::Multiply(CQuaternion::FromMatrix(GetTransform()), rotation);
      CTransform4f xf = orientation.BuildTransform4f(GetTranslation());
      if (!close_enough(xf.GetColumn(1), CVector3f::skUpVector, 0.0001f)) {
        xf.MakeUpright();
      }
      SetTransform(xf);
    }
    if (ShouldReleaseFromTarget(mgr)) {
      mProgState = 3;
    }
    break;
  }
  case kStateMsg_Deactivate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mAttackCooldown = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    mSuckingEnergy = false;
    mShotSeverity = 0.f;
    ApplyBreakLeashDamage(mgr);
    if (GetGrowthStage() < skNoMoreGrowthFromSuckingStage) {
      ApplyGrowth(mDrainedEnergy, mgr);
    }
    CPlayerMP1& target = *GameLogicMP1(mgr).GetPlayer();
    target.PlayerEnergyDrain().RemoveEnergyDrainSource(GetUniqueId());
    GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
    if (target.GetOrbitState() == CPlayerMP1::kOS_ForcedOrbitObject && target.GetOrbitTargetId() == GetUniqueId()) {
      target.SetOrbitState(CPlayerMP1::kOS_OrbitObject, mgr);
    }
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamMgr, GetUniqueId(), true);
    break;
  }
  }
}

void CMetroidBetaMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mProgState = 2;
    mCharging = mChargeHurts = true;
    mHitHard = false;
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal10);
    mSpecialAttackTime = 0.f;
    ExtendTouchBounds(mgr, skChargingBounds);
    break;
  case kStateMsg_Update:
    switch (mProgState) {
    case 2:
      mSpecialAttackTime += dt;
      if (mSpecialAttackTime < mData.GetSpecialAttackTime()) {
        if (!mChargeHurts || mHitHard) {
          mProgState = 3;
        } else {
          const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
          const CVector3f direction = target - GetTranslation();
          const CVector3f forward = GetTransform().GetColumn(2);
          if (CVector3f::Dot(forward, direction) > 0.f) {
            const CVector3f seek = mSteeringBehaviors.Seek(*this, target);
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCLocomotionCmdMP1(seek, CVector3f::skZeroVector, 1.f));
            ApplySeparationBehavior(mgr);
          } else {
            mProgState = 3;
          }
        }
      } else {
        mProgState = 3;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mAttackCooldown = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
    mCharging = mChargeHurts = false;
    mSpecialAttackTime = 0.f;
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    ExtendTouchBounds(mgr, CVector3f::skZeroVector);
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Melee, mgr, mTeamMgr, GetUniqueId(), true);
    break;
  }
}

void CMetroidBetaMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mShotAt = false;
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, dt);
}

void CMetroidBetaMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    if (HasPatrolPath(mgr, 0.f)) {
      CPatternedMP1::Patrol(mgr, msg, dt);
      CPatternedMP1::UpdateDest(mgr);
    } else {
      SetDestPos(mLatestLeashPosition);
    }
    mTargetPos = mDestPos;
    if (GetSearchPath() != nullptr) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    }
    break;
  case kStateMsg_Update:
    if (GetSearchPath() != nullptr && !PathShagged(mgr, 0.f)) {
      CPatternedMP1::PathFind(mgr, msg, dt);
    } else {
      const CVector3f arrival = mSteeringBehaviors.Arrival(*this, mTargetPos, 15.f);
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 1.f));
    }
    ApplySeparationBehavior(mgr);
    break;
  }
}

void CMetroidBetaMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mProgState = 1;
    break;
  case kStateMsg_Update:
    switch (mProgState) {
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mProgState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Three, CVector3f::skZeroVector));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mProgState = 3;
      } else {
        const CVector3f target =
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
        BodyCtrl()->CommandMgr().DeliverTargetVector(target);
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetroidBetaMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mProgState = 2;
    mTelegraphTimer = mData.GetTelegraphAttackTime();
    mHitHard = false;
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    break;
  case kStateMsg_Update:
    mTelegraphTimer -= dt;
    if (mTelegraphTimer > 0.f) {
      const CVector3f direction =
          GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
      if (direction.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
      }
    } else {
      mProgState = 3;
    }
    break;
  case kStateMsg_Deactivate:
    mHitHard = false;
    break;
  }
}

void CMetroidBetaMP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mGrowthEnergy >= mData.GetStage3GrowthEnergy()) {
      MassiveDeath(mgr, kPS_Yes);
    }
    mProgState = 1;
    mGenerateStartScale = GetModelData()->GetScale().GetX();
    mGrowing = true;
    break;
  case kStateMsg_Update:
    switch (mProgState) {
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mGenerateDuration = GetBodyCtrl()->GetAnimTimeRemaining();
        mProgState = mGenerateDuration > 0.f ? 2 : 3;
      } else if (Attacked(mgr, 0.f)) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Two, CVector3f::skZeroVector));
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Seven, CVector3f::skZeroVector));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mProgState = 3;
      } else if ((mOvercharged || Attacked(mgr, 0.f)) && !GetBodyCtrl()->IsFrozen()) {
        const float timeRemaining = GetBodyCtrl()->GetAnimTimeRemaining();
        const float t = CMath::Clamp(0.f, 1.f - timeRemaining / mGenerateDuration, 1.f);
        float scale;
        if (t < skShrinkGrowthTimePer) {
          scale = CMath::Clamp(0.f, 1.f - skShrinkGrowthPer * (t / skShrinkGrowthTimePer), 1.f) * mGenerateStartScale;
        } else {
          const float duration = (1.f - skShrinkGrowthTimePer) * mGenerateDuration;
          const float halfScale = skShrinkGrowthPer * mGenerateStartScale;
          scale = halfScale + (duration - timeRemaining) * ((mGrowthScale - halfScale) / duration);
        }
        SetEntityScale(*this, scale);
        UpdateSoundVolume();
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mGenerateDuration = 0.f;
    mGrowing = false;
    if (mOvercharged || Attacked(mgr, 0.f)) {
      mPreviousGrowthEnergy = mGrowthEnergy;
      SetEntityScale(*this, mGrowthScale);
    }
    UpdateSoundVolume();
    break;
  }
}

void CMetroidBetaMP1::WallHang(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    mProgState = 0;
    RemoveMaterial(kMT_Solid, mgr);
    mCollisionManager->SetActive(mgr, false);
    break;
  case kStateMsg_Update:
    switch (mProgState) {
    case 0:
      if (mAlert) {
        mProgState = 1;
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mProgState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mProgState = 3;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mCollisionManager->SetActive(mgr, true);
    break;
  }
}

bool CMetroidBetaMP1::ShouldReleaseFromTarget(CStateManager& mgr) {
  if (GetBodyCtrl()->IsFrozen() || mShotSeverity >= 1.f) {
    mBreakLeashHurts = false;
    return true;
  }
  const CVector3f source = GetTentacleSourcePos();
  const CVector3f target = ComputeTargetPos(mgr);
  const CVector3f direction = target - source;
  if (direction.MagSquared() > mMaxAttackRange * mMaxAttackRange) {
    return true;
  }
  const CVector2f flatDirection(direction.GetX(), direction.GetZ());
  if (flatDirection.MagSquared() < 0.25f * mMinAttackRange * mMinAttackRange) {
    return true;
  }
  if (IsPatternObstructed(mgr, source, target)) {
    return true;
  }
  mOvercharged = mDrainedEnergy >= mData.GetMaxEnergyDrainAllowed() * GetDamageMultiplier();
  if (mOvercharged) {
    return true;
  }
  return GameLogicMP1(mgr).GetPlayer()->IsInsideFluid();
}

void CMetroidBetaMP1::SuckEnergyFromTarget(float dt, CStateManager& mgr) {
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const float damage = dt * mData.GetEnergyDrainPerSec() * GetDamageMultiplier();
  mDrainedEnergy += damage;
  const CDamageInfoMP1 info(CWeaponModeMP1(kWT_PoisonWater), damage, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                            CDataEnumValue::Invalid(), true);
  player.SetNoDamageLoopSfx(true);
  GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player.GetUniqueId(), GetUniqueId(), info,
                                NStateManagerLogicDefaults::default_damage_filter(),
                                NStateManagerLogicDefaults::default_knockback_dir(),
                                rstl::optional_object< CVector3f >(), true);
  player.SetNoDamageLoopSfx(false);
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    const float magnitude =
        0.1f * __builtin_fabsf(CMath::FastSinR((CMath::skPi / 2.f) * mInterferenceTime));
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), magnitude, skHUDStaticTime);
    if (GameLogicMP1(mgr).GetPlayer()->GetStaticTimer() < skHUDStaticTime) {
      player.SetHudDisable(skHUDStaticTime, 0.5f, 2.5f, CPlayerMP1::EHudDisableType(0));
    }
  }
  mInterferenceTime += dt;
}

void CMetroidBetaMP1::UpdateParticleEffects(float dt, CStateManager& mgr) {
  if (IsSuckingEnergy()) {
    CParticleSwoosh& swoosh = *mElectricSwoosh;
    const int count = swoosh.GetNodeCount();
    const CVector3f source = GetTentacleSourcePos();
    const CVector3f target = ComputeLifeLeachTargetPos(source, mgr);
    const CVector3f step = (1.f / float(count - 2)) * (target - source);
    const CTransform4f rotation =
        CTransform4f::LookAt(CVector3f::skZeroVector, step, CVector3f::skUpVector, 1.9073486e-06f);
    mElectricGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    const int hitIndex = mShotSeverity > 0.f ? static_cast< int >((1.f - mShotSeverity) * float(count)) : -1;
    mGunFeedbackGen->SetParticleEmission(hitIndex >= 0, CParticleGen::kR_Yes);
    CQuaternion previous = swoosh.GetNode(swoosh.GetNodeCount() - 1).mOrientation;
    const float inverseCount = 1.f / float(count);
    CVector3f center = source;
    for (int i = 0; i < count; ++i) {
      const float phase = i != 0 ? (2.f * CMath::skPi) / float(i) : 0.f;
      const float random = mRandom.Float();
      const float c = CMath::FastCosR(phase + mParticlePhase);
      const float s = CMath::FastSinR(phase);
      const float amplitude = inverseCount * (0.25f * float(i));
      const float strength = skMaxElectricAmplitude * random;
      const CVector3f pos =
          center + (i != 0 ? rotation * CVector3f(strength * (c * -amplitude), strength * (amplitude * s), 0.f)
                           : CVector3f::skZeroVector);
      for (int j = 0; j < skNumElectricSubDivisions; ++j) {
        NParticleUtilsMP1::elementgen_set_translation(*mElectricGen, pos + inverseCount * (float(j) * step));
        NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mElectricGen, 1);
      }
      SSwooshData& node = swoosh.GetNode(i);
      node.mTranslation = pos;
      const CQuaternion orientation = node.mOrientation;
      node.mOrientation = previous;
      previous = orientation;
      if (i == hitIndex) {
        NParticleUtilsMP1::elementgen_set_translation(*mGunFeedbackGen, pos);
        mGunFeedbackGen->Update(dt, NParticle::TUpdateFlags(1));
      }
      center += step;
    }
    mElectricGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    mElectricGen->Update(dt, NParticle::TUpdateFlags(1));
    mParticlePhase += skPhaseDelta;
    UpdateHitTargetParticleEffect(
        dt, mgr, CTransform4f::LookAt(target, source, CVector3f::skUpVector, 1.9073486e-06f));
    mElectricSwoosh->HACK_FullUpdateForPreGenerated(dt);
  }
}

void CMetroidBetaMP1::UpdateHitTargetParticleEffect(float dt, CStateManager& mgr, const CTransform4f& target) {
  mBallHitGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGunHitGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  switch (player.GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Morphed:
    mBallHitGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mBallHitGen, target);
    NParticleUtilsMP1::elementgen_set_global_scale(*mBallHitGen, player.GetModelData()->GetScale());
    break;
  case CPlayerMP1::kMS_Unmorphed: {
    mGunHitGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    const CTransform4f& gunXf = player.GetPlayerGun()->GetTransform();
    const CVector3f pos = gunXf.GetTranslation() + 0.25f * gunXf.GetColumn(2);
    NParticleUtilsMP1::elementgen_set_orientation(*mGunHitGen, gunXf.GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mGunHitGen, pos);
    const float scale = CPlayerGunMP1::GetGunScale();
    NParticleUtilsMP1::elementgen_set_global_scale(*mGunHitGen, CVector3f(scale, scale, scale));
    break;
  }
  default:
    break;
  }
  mBallHitGen->Update(dt, NParticle::TUpdateFlags(1));
  mGunHitGen->Update(dt, NParticle::TUpdateFlags(1));
}

void CMetroidBetaMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(4);
  joints.push_back(SJointCollisionDescriptionMP1::OBBCollision(
      GetAnimationData()->GetLocatorSegId(CAnimDataMP1::skSkeletonRootStringHashedCase),
      CVector3f(1.75f, 4.f, 1.75f), CVector3f::skZeroVector, rstl::string_l("body"), skCollisionActorMass));
  joints.push_back(SJointCollisionDescriptionMP1::SphereCollision(
      GetAnimationData()->GetLocatorSegId(rstl::string_l(skMetroidTopJoint)), 0.9f,
      rstl::string_l(skMetroidTopJoint), skCollisionActorMass));
  joints.push_back(SJointCollisionDescriptionMP1::SphereCollision(
      GetAnimationData()->GetLocatorSegId(rstl::string_l(skMetroidCenterJoint)), 0.9f,
      rstl::string_l(skMetroidCenterJoint), skCollisionActorMass));
  joints.push_back(SJointCollisionDescriptionMP1::SphereCollision(
      GetAnimationData()->GetLocatorSegId(rstl::string_l(skMetroidLeftArmJoint)), 0.9f,
      rstl::string_l(skMetroidLeftArmJoint), skCollisionActorMass));
  mCollisionManager.reset(NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  mCollisionManager->SetActive(mgr, GetActive());
  if (mCollisionManager->GetNumCollisionActors() > 0) {
    mPelvisCollisionId = mCollisionManager->GetCollisionDescFromIndex(0).mActorId;
  }
  SetupHealthInfo(mgr);
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                             CMaterialListMP1(kMT_Solid, kMT_Wall, kMT_Floor, kMT_Ceiling),
                             CMaterialListMP1(kMT_CollisionActor, kMT_Player, kMT_Character)));
  AddMaterial(kMT_ProjectilePassthrough, mgr);
  mCollisionManager->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisCollisionId))) {
    CMaterialFilterMP1 filter = actor->GetMaterialFilter();
    filter.ExcludeList().Add(kMT_Player);
    actor->SetMaterialFilter(mgr, filter);
  }
  for (uint i = 1; i < mCollisionManager->GetNumCollisionActors(); ++i) {
    if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).ObjectById(mCollisionManager->GetCollisionDescFromIndex(i).mActorId))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
  }
}

void CMetroidBetaMP1::SetupHealthInfo(CStateManager& mgr) {
  const CHealthInfoMP1& health = *HealthInfo(mgr);
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisCollisionId))) {
    *actor->HealthInfo(mgr) = health;
    actor->SetDamageVulnerability(*GetDamageVulnerability());
  }
}

void CMetroidBetaMP1::UpdateHealthInfo(CStateManager& mgr) {
  if (IsAlive()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisCollisionId))) {
      actor->SetDamageVulnerability(*GetDamageVulnerability());
      HealthInfo(mgr)->SetHP(actor->HealthInfo(mgr)->GetHP());
    }
    if (HealthInfo(mgr)->GetHP() <= 0.f) {
      Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
      SwarmRemove(mgr);
      RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    }
  }
}

void CMetroidBetaMP1::ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds) {
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisCollisionId))) {
    actor->SetExtendedTouchBounds(bounds);
  }
}

void CMetroidBetaMP1::ApplyBreakLeashDamage(CStateManager& mgr) {
  if (mBreakLeashHurts) {
    const float damage = mData.GetBreakLeashEnergyDrain() * GetDamageMultiplier();
    const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Power), damage, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                              CDataEnumValue::Invalid(), true);
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(),
                                  GetUniqueId(), info, NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
    mBreakLeashHurts = false;
  }
}

CVector3f CMetroidBetaMP1::GetTentacleSourcePos() const {
  const CVector3f left = GetLctrTransform(mLeftClaw).GetTranslation();
  const CVector3f right = GetLctrTransform(mRightClaw).GetTranslation();
  const CVector3f center = 0.5f * (left + right);
  return center + GetTransform().Rotate(skTentacleSourcePosOffset) * GetModelData()->GetScale().GetX();
}

CVector3f CMetroidBetaMP1::ComputeTargetPos(CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  CVector3f target = player.GetTranslation();
  switch (player.GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Unmorphed:
    target = player.GetPlayerGun()->GetTransform().GetTranslation();
    break;
  case CPlayerMP1::kMS_Morphed:
  case CPlayerMP1::kMS_Morphing:
  case CPlayerMP1::kMS_Unmorphing:
    target = player.GetAimPosition(mgr, 0.f);
    break;
  default:
    break;
  }
  return target;
}

CVector3f CMetroidBetaMP1::ComputeLifeLeachTargetPos(const CVector3f& source, CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  CVector3f target = player.GetTranslation();
  switch (player.GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Unmorphed:
    target = player.GetPlayerGun()->GetTransform().GetTranslation();
    break;
  case CPlayerMP1::kMS_Morphed: {
    target = player.GetAimPosition(mgr, 0.f);
    const CVector3f delta = source - target;
    const float distance = delta.Magnitude();
    const float radius = player.GetMorphBall()->GetBallRadius();
    if (distance > radius) {
      target += (1.f / distance) * (radius * delta);
    }
    break;
  }
  case CPlayerMP1::kMS_Morphing:
  case CPlayerMP1::kMS_Unmorphing:
    target = player.GetAimPosition(mgr, 0.f);
    break;
  default:
    break;
  }
  return target;
}

float CMetroidBetaMP1::GetDamageMultiplier() const {
  float result = 0.5f * (GetGrowthStage() - 1.f) + 1.f;
  return result;
}

float CMetroidBetaMP1::GetGrowthStage() const {
  if (mGrowthEnergy < mData.GetStage2GrowthEnergy()) {
    return 1.f + mGrowthEnergy / mData.GetStage2GrowthEnergy();
  }
  if (mGrowthEnergy < mData.GetStage3GrowthEnergy()) {
    return 2.f + (mGrowthEnergy - mData.GetStage2GrowthEnergy()) /
                     (mData.GetStage3GrowthEnergy() - mData.GetStage2GrowthEnergy());
  }
  return 3.f;
}

void CMetroidBetaMP1::ApplyGrowth(float amount, CStateManager& mgr) {
  mGrowthEnergy += amount;
  const float range = mData.GetMaxGrowthScale() - mInitialScale;
  const float growth = CMath::Clamp(0.f, mGrowthEnergy / mData.GetStage2GrowthEnergy(), 1.f);
  mGrowthScale = mInitialScale + range * growth;
  TakeDamage(CVector3f::skZeroVector, 0.f);
}

void CMetroidBetaMP1::UpdateSoundVolume() {
  const float growth = CMath::Clamp(0.f, GetGrowthStage() - 1.f, 1.f);
  const float volume = (1.f - skMinSoundVolumePer) * growth + skMinSoundVolumePer;
  SetVolume(CMath::Clamp< uchar >(0, static_cast< uchar >(static_cast< uint >(127.f * volume)), 127));
  SetSoundEventPitchBend(CMath::Clamp(0, 4096 - static_cast< int >(4096.f * growth), 16383));
}

void CMetroidBetaMP1::UpdateModelScale(float scale) { SetEntityScale(*this, scale); }

void CMetroidBetaMP1::SwarmAdd(CStateManager& mgr) {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (!aiMgr->IsPartOfTeam(GetUniqueId())) {
        aiMgr->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Projectile,
                                CTeamAiRoleMP1::kTAR_Invalid, CTeamAiRoleMP1::kTAR_Invalid);
      }
    }
  }
}

void CMetroidBetaMP1::SwarmRemove(CStateManager& mgr) {
  if (mTeamMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* aiMgr = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamMgr))) {
      if (aiMgr->IsPartOfTeam(GetUniqueId())) {
        aiMgr->QuitTeam(GetUniqueId());
      }
    }
  }
}

void CMetroidBetaMP1::ApplySeparationBehavior(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->GetEntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        const CVector3f separation = mSteeringBehaviors.Separation(*this, ai->GetTranslation(), skSeparationDist);
        if (separation.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
        }
      }
    }
  }
}

void CMetroidBetaMP1::ApplyForwardSteering(CStateManager& mgr, const CVector3f& destination) {
  const CVector3f position = GetTranslation();
  const CVector3f delta = destination - position;
  if (delta.MagSquared() > 25.f) {
    const CVector3f arrivalPos(GetTranslation().GetX(), destination.GetY(),
                               GetTranslation().GetZ());
    const CVector3f arrival = mSteeringBehaviors.Arrival(*this, arrivalPos, 0.5f);
    if (arrival.MagSquared() > 0.01f) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(arrival, CVector3f::skZeroVector, 3.f));
    }
    const CVector3f seek = mSteeringBehaviors.Seek(*this, destination);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(seek, CVector3f::skZeroVector, 1.f));
  } else if (ShouldTurn(mgr, 0.f)) {
    const CVector3f direction = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (direction.IsNormalizable()) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
    }
  }
}

void CMetroidBetaMP1::AdjustPathFindSteering(CStateManager& mgr) {
  const CVector3f move = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
  const CVector3f forward = GetTransform().GetColumn(2);
  if (CVector3f::Dot(forward, move) < 0.f && move.IsNormalizable()) {
    BodyCtrl()->CommandMgr().ClearLocomotionCmds();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(CVector3f::skZeroVector, move.AsNormalized(), 1.f));
  }
}

void CMetroidBetaMP1::UpdateAILogicTimers(float dt, CStateManager& mgr) {
  if (mAttackCooldown > 0.f) {
    const float delta =
        GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed
            ? 2.f * dt
            : dt;
    mAttackCooldown -= delta;
  }
  mShotSeverity = mShotSeverity > 0.3f * dt ? mShotSeverity - 0.3f * dt : 0.f;
}

bool CMetroidBetaMP1::IsListening() const { return true; }

CPathFindSearchAdapterMP1* CMetroidBetaMP1::GetSearchPath() { return &mPathFind; }
