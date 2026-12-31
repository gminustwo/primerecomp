#include "MetroidPrime/Enemies/CMetroidPrimeStage2MP1.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollidableSphereMP1.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CMaterialVariableDriverMP1GOC.hpp"
#include "MetroidPrime/Components/CMetroidPrimeStage2MP1GOC.hpp"
#include "MetroidPrime/Components/CShockWaveMP1GOC.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

const int CMetroidPrimeStage2MP1::skVisorIndex[4] = {0, 1, 0, 2};
const int CMetroidPrimeStage2MP1::skVisorSpectrum[3] = {0, 1, 3};
const int CMetroidPrimeStage2MP1::skStepTbl[3] = {1, 2, 3};
const float CMetroidPrimeStage2MP1::skCollisionActorMass = 1000.f;
const float CMetroidPrimeStage2MP1::skBezerkHPPercentage = 0.3f;
const float CMetroidPrimeStage2MP1::skMaxGroundShakeRadius = 0.5f;
const float CMetroidPrimeStage2MP1::skGroundShakeDecayPerMeter = 0.01f;
const float CMetroidPrimeStage2MP1::skGroundShakeDuration = 0.5f;
const float CMetroidPrimeStage2MP1::skFadeOutTime = 2.f;
const float CMetroidPrimeStage2MP1::skSpectralScalePercent = 0.9f;
const float CMetroidPrimeStage2MP1::skNearDeathPercent = 0.05f;
const float CMetroidPrimeStage2MP1::skMaxShaderCycleSpeed = 2.f;
const int CMetroidPrimeStage2MP1::skMinSpawnedMetroids = 2;
const int CMetroidPrimeStage2MP1::skMaxSpawnedMetroids = 2;
const char* CMetroidPrimeStage2MP1::skLockOnLctr = "lockon_target_LCTR";
const char* CMetroidPrimeStage2MP1::skEyesFx = "Eyes";
const char* CMetroidPrimeStage2MP1::skHeadFx = "Head";
const CMetroidPrimeStage2MP1::SSphereJointInfo CMetroidPrimeStage2MP1::skSphereJointList[1] = {
    {"lockon_target_LCTR", 1.5f}};
const CColor4f CMetroidPrimeStage2MP1::skDamageFlashColor(1.f, 0.f, 0.f, 1.f);

// The names of the filters are guesses.
static const CIncludeExcludeCollisionFilterMP1
    skPassEverythingFilter(CMaterialFilterMP1::skPassEverything);
static const CIncludeExcludeCollisionFilterMP1 skSummonFilter(
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid, kMT_Player, kMT_Character,
                                                            kMT_AIBlock),
                                           CMaterialListMP1(kMT_ProjectilePassthrough)));
static const CIncludeExcludeCollisionFilterMP1
    skSummonRayFilter(CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_ProjectilePassthrough)));

static inline uint CountSetBits(uint bits) {
  bits = (bits >> 1 & 0x55555555) + (bits & 0x55555555);
  bits = (bits >> 2 & 0x33333333) + (bits & 0x33333333);
  bits = (bits >> 4 & 0x0f0f0f0f) + (bits & 0x0f0f0f0f);
  bits = (bits >> 8 & 0x00ff00ff) + (bits & 0x00ff00ff);
  return (bits >> 16) + (bits & 0xffff);
}

CMetroidPrimeStage2MP1::CMetroidPrimeStage2MP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                                               const CTransform4f& xf, const CModelDataMP1& mData,
                                               const CPatternedInfoMP1& pInfo,
                                               const CActorParametersMP1& actParms,
                                               CObjectId particle1, CDamageInfoMP1 dInfo,
                                               CObjectId electric, CObjectId sfx,
                                               CObjectId particle2, CObjectId id1, CObjectId id2)
: CPatternedMP1(kPA_MetroidPrimeStage2, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actParms, CKnockBackMgrMP1::kCS_Medium)
, mExternalData(mgr)
, mParticleDesc(NParticleUtilsMP1::build_gen_description(
      particle2, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mSearchPath(nullptr, 3, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mCollisionActorMgr(nullptr)
, mElementGen(nullptr)
, mParticle1(particle1)
, mElectric(electric)
, mSpawnXf(CTransform4f::skIdentity)
, mShockWaveDamage(dInfo)
, mSpaceWarpPos(xf.GetTranslation())
, mHpThreshold(0.f)
, mHpFraction(0.f)
, mPhaseAlpha(0.f)
, mBaseScale(4.f)
, mMaxScale(mBaseScale + mBaseScale * skSpectralScalePercent)
, mMorphT(0.f)
, mDamagePhase(0)
, mCurrentVisorPhase(0)
, mPreviousVisorPhase(mCurrentVisorPhase)
, mSpawnedAiCount(0)
, mMinAttackInterval(2)
, mMaxAttackInterval(3)
, mAttackCounter(0)
, mNextAttackThreshold(mMinAttackInterval - 1)
, mMaxSpawnedCount(skMinSpawnedMetroids)
, mStepDirection(1)
, mBossUtilityWaypointId(kInvalidUniqueId)
, mLockOnTargetCollider(kInvalidUniqueId)
, mSfxHandle()
, mSfxId(sfx)
, mIsProjectileAttacking(false)
, mCanAttack(true)
, mIsPhaseTransitioning(false)
, mIsSpaceWarping(false)
, mIsVisible(true)
, mCanSpawnAi(false)
, mIsMorphing(false)
, mHasEventStarted(false)
, mSpawnToggle(false)
, mAttackRefused(false)
, xa44_(id1)
, xa54_(id2)
, mBrainIntensityDriverId(kInvalidUniqueId) {
  SetDrawShadow(false);
  EnableDualRenderMode();
}

CMetroidPrimeStage2MP1::~CMetroidPrimeStage2MP1() {}

void* CMetroidPrimeStage2MP1::TypesMatch(int type) const {
  if (type == kTI_CMetroidPrimeStage2MP1) {
    return const_cast< CMetroidPrimeStage2MP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CMetroidPrimeStage2MP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                             CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    SetupCollisionManager(mgr);
    mCollisionActorMgr->SetActive(mgr, true);
    mBaseScale = GetModelData()->GetScale().GetX();
    mMaxScale = mBaseScale + mBaseScale * skSpectralScalePercent;
    FixTranslationDampening(mBaseScale);
    const float hp = HealthInfo(mgr)->GetHP();
    mHpThreshold = hp * skBezerkHPPercentage;
    if (hp > 0.f) {
      mHpFraction = 1.f / hp;
    }
    mDamageColor = skDamageFlashColor;
    BodyCtrl()->Activate(mgr);
    break;
  }
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area.get() != nullptr) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mSearchPath.SetArea(logic->GetPathArea());
    }
    mBossUtilityWaypointId = GetConnectedObject(mgr, kSS_Play, kSM_Activate);
    break;
  }
  case kSM_Activate:
    mCollisionActorMgr->SetActive(mgr, true);
    break;
  case kSM_Deactivate:
    mCollisionActorMgr->SetActive(mgr, false);
    break;
  case kSM_Deleted:
    mCollisionActorMgr->Destroy(mgr);
    GameLogicMP1(mgr).SetEnergyBarActorInfo(kInvalidUniqueId, 0.f,
                                            CStateManagerGameLogicMP1::kBT_None, true);
    break;
  case kSM_Touched:
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      if (actor->GetLastTouchedObject() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
          mCurDamageRemTime <= 0.f) {
        GameLogicMP1(mgr).ApplyDamage(
            mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
            GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
            NStateManagerLogicDefaults::default_knockback_dir(),
            rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
    break;
  case kSM_Damage:
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (const CGameProjectileMP1* projectile =
              TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
        if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
          const CDamageVulnerabilityMP1* vulnerability = actor->GetDamageVulnerability();
          const CWeaponModeMP1& mode = projectile->GetCurrentDamageInfo().GetWeaponMode();
          if (vulnerability->WeaponHits(mode, CDamageVulnerabilityMP1::kRD_No) &&
              mode.GetType() == kWT_Phazon) {
            UpdateSummonType(mgr);
            TakeDamage(CVector3f::skForwardVector, 1.f);
            if (!mIsProjectileAttacking && !mIsPhaseTransitioning) {
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::kS_One));
              PlayPainSound(mgr);
            }
          }
        }
      }
    } else if (const CGameProjectileMP1* projectile =
                   TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      GameLogicMP1(mgr).ApplyDamage(mgr, uid, mLockOnTargetCollider, projectile->GetOwnerId(),
                                    projectile->GetCurrentDamageInfo(),
                                    NStateManagerLogicDefaults::default_damage_filter(),
                                    NStateManagerLogicDefaults::default_knockback_dir(),
                                    rstl::optional_object< CVector3f >(), true);
    }
    break;
  case kSM_Start:
    mCanAttack = true;
    break;
  case kSM_Stop:
    mCanAttack = false;
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgr.get() != nullptr) {
      mCollisionActorMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
}

void CMetroidPrimeStage2MP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(1);
  AddSphereCollisionList(skSphereJointList, 1, joints);
  mCollisionActorMgr.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, false));
  mCollisionActorMgr->SetActive(mgr, GetActive());
  for (uint i = 0; i < mCollisionActorMgr->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionActorMgr->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      if (desc.mName == rstl::string_l(skLockOnLctr)) {
        mLockOnTargetCollider = id;
      }
    }
  }
  SetupHealthInfo(mgr);
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                             CMaterialListMP1(kMT_Solid),
                             CMaterialListMP1(kMT_CollisionActor, kMT_Player, kMT_Character)));
  AddMaterial(kMT_ProjectilePassthrough, mgr);
}

void CMetroidPrimeStage2MP1::AddSphereCollisionList(
    const SSphereJointInfo* joints, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& descs) {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId id = animData.GetLocatorSegId(rstl::string_l(joints[i].mName));
    if (id.IsValid()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          id, joints[i].mRadius, rstl::string_l(joints[i].mName), skCollisionActorMass);
      descs.push_back(desc);
    }
  }
}

void CMetroidPrimeStage2MP1::SetupHealthInfo(CStateManager& mgr) {
  const CHealthInfoMP1* health = HealthInfo(mgr);
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mLockOnTargetCollider))) {
    *actor->HealthInfo(mgr) = *health;
    actor->SetDamageVulnerability(
        *static_cast< const CMetroidPrimeStage2MP1* >(this)->GetDamageVulnerability());
  }
}

void CMetroidPrimeStage2MP1::UpdateHealthInfo(CStateManager& mgr) {
  if (IsAlive()) {
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mLockOnTargetCollider))) {
      actor->SetDamageVulnerability(
          *static_cast< const CMetroidPrimeStage2MP1* >(this)->GetDamageVulnerability());
      CAiMP1::HealthInfo(mgr)->SetHP(actor->HealthInfo(mgr)->GetHP());
    }
    if (HealthInfo(mgr)->GetHP() <= 0.f) {
      Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
      RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    }
  }
}

void CMetroidPrimeStage2MP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    CPatternedMP1::Think(dt, mgr);
    if (IsAlive()) {
      UpdateVisibleSpectrum(dt, mgr);
    }
    BodyCtrl()->FaceDirection(
        mgr, GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation(), dt);
    mCollisionActorMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
    UpdateHealthInfo(mgr);
    UpdateNumActiveMetroids(mgr);
    if (mIsMorphing) {
      mMorphT += skMaxShaderCycleSpeed * dt;
      if (mMorphT >= 1.f) {
        mMorphT = 0.f;
      }
      SetBrainIntensityPhase(mgr, mMorphT);
    }
  }
}

void CMetroidPrimeStage2MP1::UpdateVisibleSpectrum(float dt, CStateManager& mgr) {
  const int phase = skVisorIndex[GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr)];
  if (phase == mCurrentVisorPhase) {
    const float alpha = 1.f - mPhaseAlpha;
    mColor.SetAlpha(alpha);
    const float scale = mMaxScale + alpha * (mBaseScale - mMaxScale);
    if (HasModelData()) {
      ModelData()->SetScale(CVector3f(scale, scale, scale));
    }
    FixTranslationDampening(scale);
    if (mIsVisible != true) {
      AddMaterial(kMT_Orbit, kMT_Target, kMT_Scannable, mgr);
      ActivateHeadFx(mgr, true);
      mIsVisible = true;
    }
  } else {
    const float alpha = phase == mPreviousVisorPhase ? mPhaseAlpha : 0.f;
    mColor.SetAlpha(alpha);
    // Without a trace of it left it has its normal size; it grew to the largest while it faded in
    // the GameCube game.
    const float scale = alpha != 0.f ? mMaxScale + alpha * (mBaseScale - mMaxScale) : mBaseScale;
    if (HasModelData()) {
      ModelData()->SetScale(CVector3f(scale, scale, scale));
    }
    FixTranslationDampening(scale);
    if (mIsVisible) {
      RemoveMaterial(kMT_Orbit, kMT_Target, kMT_Scannable, mgr);
      ActivateHeadFx(mgr, false);
      mIsVisible = false;
    }
  }
  const CTransform4f& xf = GetCreatureTransform(mgr);
  if (mIsPhaseTransitioning) {
    mPhaseAlpha -= dt / skFadeOutTime;
    mSpaceWarpPos = xf.GetTranslation();
    if (mPhaseAlpha < 0.f) {
      mPhaseAlpha = 0.f;
      mIsPhaseTransitioning = false;
      mIsSpaceWarping = false;
    }
  }
  if (mElementGen.get() != nullptr) {
    if (!mElementGen->IsSystemDeletable()) {
      mElementGen->SetExternalRotation(CQuaternion::FromMatrix(xf.GetRotation()));
      mElementGen->SetExternalTranslation(xf.GetTranslation());
      mElementGen->Update(dt, NParticle::TUpdateFlags(1));
    } else {
      mElementGen.reset(nullptr);
    }
  }
}

void CMetroidPrimeStage2MP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CPatternedMP1::PreRender(mgr, frustum);
  const CPlayerStateMP1::EPlayerVisorMP1 visor =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr);
  const int phase = skVisorIndex[visor];
  CModelFlagsMPT flags = GetModelFlags();
  if (mIsPhaseTransitioning) {
    float alpha = mPhaseAlpha;
    if (phase == mCurrentVisorPhase) {
      alpha = 1.f - alpha;
    } else if (phase != mPreviousVisorPhase) {
      alpha = 0.f;
    }
    flags = CModelFlagsMPT::AlphaBlended(alpha).DepthCompareUpdate(true, false);
  } else if (phase != mCurrentVisorPhase) {
    flags = flags.DepthCompareUpdate(true, false);
  }
  if (visor != CPlayerStateMP1::kPV_XRay) {
    flags = flags.SetWriteZBufferBeforeRender(true, true);
  }
  SetModelFlags(flags);
}

void CMetroidPrimeStage2MP1::Render(const CStateManager& mgr) const {
  if (mIsSpaceWarping) {
    GameLogicMP1(mgr).DrawSpaceWarp(mgr, mSpaceWarpPos, 1.f, true);
  }
  CPatternedMP1::Render(mgr);
}

void CMetroidPrimeStage2MP1::UpdateNumActiveMetroids(CStateManager& mgr) {
  mSpawnedAiCount = 0;
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* actor = TCastToConstPtr< CPatternedMP1 >(object->GetEntityMP1())) {
      if (actor != this && actor->GetActive() && actor->GetAreaId() == GetAreaId()) {
        ++mSpawnedAiCount;
      }
    }
  }
}

void CMetroidPrimeStage2MP1::KillActiveMetroids(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (CPatternedMP1* actor = TCastToPtr< CPatternedMP1 >(object->EntityMP1())) {
      if (actor != this && actor->GetActive() && actor->GetAreaId() == GetAreaId()) {
        actor->MassiveDeath(mgr, kPS_Yes);
      }
    }
  }
}

bool CMetroidPrimeStage2MP1::CanSummonToPosition(const CTransform4f& xf, CStateManager& mgr) {
  const CVector3f position = xf.GetTranslation();
  const CCollidableSphere sphere(
      kInvalidUniqueId,
      NGamePhysicsUtilsMP1::TranslateMP1Material(CMaterialListMP1(kMT_Solid, kMT_AIBlock)),
      CSphere(CVector3f::skZeroVector, 2.f), CCollidableSphere::kTB_Unknown0);
  if (NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), sphere, xf,
                                                       skSummonFilter)) {
    return false;
  }
  if (CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mLockOnTargetCollider))) {
    const CVector3f delta = position - actor->GetTranslation();
    const float distance = delta.Magnitude();
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        actor->GetTranslation(), delta.AsNormalized(), distance, skSummonRayFilter);
    if (!result.IsValid()) {
      return true;
    }
  }
  return false;
}

void CMetroidPrimeStage2MP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                             EUserEventType type, float dt) {
  switch (type) {
  case kUE_EventStart:
    if (mHasEventStarted != true) {
      SendScriptMsgs(kSS_CameraTarget, mgr, kSM_None);
      mHasEventStarted = true;
    }
    return;
  case kUE_BeginAction: {
    const CShockWaveInfoMP1 info(mParticle1, mShockWaveDamage, 2.f, mElectric, mSfxId, 180.f);
    CreateShockWave(mgr, info);
    BlastShake(1.f, mgr);
    GetOwnerGOC()->QueueScriptMsgs(CMetroidPrimeStage2MP1GOC::GetShockWaveAttackScriptEvent(), mgr);
    return;
  }
  case kUE_Activate:
    SpawnPhazonPool(mgr);
    return;
  case kUE_EggLay:
    if (mCanSpawnAi && mDamagePhase != 0 && mSpawnedAiCount < mMaxSpawnedCount) {
      const float angle1 =
          Area()->Random().RangeI(-1, 1) * CRelAngle::FromDegrees(22.5f).AsRadians();
      const float angle2 =
          Area()->Random().RangeI(-1, 1) * CRelAngle::FromDegrees(45.f).AsRadians();
      const float radius = 2.f * CMath::FastCosR(angle1);
      const float x = radius * CMath::FastSinR(angle2);
      const float z = CMath::FastSinR(angle1);
      const CVector3f position =
          mSpawnXf * CVector3f(2.f * x, 2.f * (radius * CMath::FastCosR(angle2)), -2.f * z);
      if (CScriptWaypointMP1* waypoint = TCastToPtr< CScriptWaypointMP1 >(
              GameLogicMP1(mgr).ObjectById(mBossUtilityWaypointId))) {
        waypoint->SetTransform(
            CTransform4f::LookAt(position, GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f),
                                 CVector3f::skUpVector, 1.9073486e-06f));
        if (CanSummonToPosition(waypoint->GetTransform(), mgr)) {
          EScriptObjectState state;
          switch (mDamagePhase) {
          case 1:
            state = kSS_Zero;
            break;
          case 2:
            if (!mSpawnToggle) {
              mSpawnToggle = true;
              state = kSS_Zero;
            } else {
              mSpawnToggle = false;
              state = kSS_Open;
            }
            break;
          case 3:
            mSpawnToggle = false;
            state = kSS_Open;
            break;
          case 4:
            if (!mSpawnToggle) {
              mSpawnToggle = true;
              state = kSS_Open;
            } else {
              mSpawnToggle = false;
              state = kSS_Attack;
            }
            break;
          case 5:
            state = kSS_Attack;
            break;
          default:
            return;
          }
          SendScriptMsgs(state, mgr, kSM_None);
          mSpaceWarpPos = waypoint->GetTranslation();
        }
      }
    }
    return;
  case kUE_Deactivate:
    mIsSpaceWarping = false;
    break;
  default:
    break;
  }
  CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
}

CVector3f CMetroidPrimeStage2MP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mLockOnTargetCollider))) {
    return actor->GetTranslation();
  }
  return CPatternedMP1::GetAimPosition(mgr, dt);
}

void CMetroidPrimeStage2MP1::AddToRenderer(const CFrustumPlanes& frustum,
                                           const CStateManager& mgr) const {
  if (GetActive() && mElementGen.get()) {
    GameLogicMP1(mgr).AddParticleGen(*mElementGen, 0.f);
  }
  CPatternedMP1::AddToRenderer(frustum, mgr);
}

void CMetroidPrimeStage2MP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f lookPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    lookPos.SetY(GetTranslation().GetY());
    CTransform4f xf =
        CTransform4f::LookAt(GetTranslation(), lookPos, CVector3f::skUpVector, 1.9073486e-06f);
    xf.SetTranslation(GetTranslation());
    SetTransform(xf);
    break;
  }
  case kStateMsg_Deactivate:
    GameLogicMP1(mgr).SetEnergyBarActorInfo(GetUniqueId(), HealthInfo(mgr)->GetHP(),
                                            CStateManagerGameLogicMP1::kBT_MetroidPrimeEssence,
                                            false);
    ActivateHeadFx(mgr, true);
    break;
  }
}

void CMetroidPrimeStage2MP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mIsMorphing = true;
    break;
  case kStateMsg_Update:
    if (mHasEventStarted) {
      TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 5);
    } else {
      TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 2);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mIsMorphing = false;
    SetBrainIntensityPhase(mgr, 0.f);
    break;
  }
}

void CMetroidPrimeStage2MP1::FadeIn(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mMaxSpawnedCount = GetMaxSpawnCount(mgr);
    mAnimState = kAS_Ready;
    mIsProjectileAttacking = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 0);
    break;
  case kStateMsg_Deactivate:
    mIsProjectileAttacking = false;
    mIsSpaceWarping = false;
    mCanSpawnAi = false;
    mIsMorphing = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeStage2MP1::FadeOut(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    StartSpectralFade(mgr);
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetroidPrimeStage2MP1::Dodge(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mStepDirection = GetAvoidanceStep(mgr, false);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, mStepDirection);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeStage2MP1::Halt(CStateManager& mgr, EStateMsg msg, float dt) {}

void CMetroidPrimeStage2MP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Update:
    StepToPosition(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
    break;
  }
}

void CMetroidPrimeStage2MP1::PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mIsProjectileAttacking = true;
    break;
  case kStateMsg_Update:
    StepToPosition(mDestPos);
    break;
  case kStateMsg_Deactivate:
    mIsProjectileAttacking = false;
    break;
  }
}

void CMetroidPrimeStage2MP1::JumpBack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mStepDirection = GetAvoidanceStep(mgr, true);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, mStepDirection);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeStage2MP1::Skid(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, 5);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeStage2MP1::Taunt(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, &CPatternedMP1::TryTaunt, 2);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMetroidPrimeStage2MP1::Dead(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Dead(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Update:
    if (!GetAnimationData()->IsAnimTimeRemaining(dt)) {
      DeathDelete(mgr);
    }
    break;
  }
}

bool CMetroidPrimeStage2MP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mHasEventStarted && !mCanAttack) {
    mAttackRefused = true;
    return false;
  }
  return true;
}

bool CMetroidPrimeStage2MP1::ShouldCrouch(CStateManager& mgr, float arg) {
  if (mAttackCounter < mNextAttackThreshold && !mAttackRefused) {
    ++mAttackCounter;
    return false;
  }
  const float hpFraction = mHpFraction * HealthInfo(mgr)->GetHP();
  mNextAttackThreshold = rstl::min_val(
      mMinAttackInterval + static_cast< int >(3.f * (1.f - hpFraction)), mMaxAttackInterval);
  mAttackCounter = 0;
  if (mAttackRefused) {
    mAttackRefused = false;
  }
  return true;
}

bool CMetroidPrimeStage2MP1::ShouldTaunt(CStateManager& mgr, float arg) {
  const CHealthInfoMP1* info = HealthInfo(mgr);
  if (info && info->GetHP() > mHpThreshold) {
    return Area()->Random().Next() % 100 < 50;
  }
  return false;
}

bool CMetroidPrimeStage2MP1::InPosition(CStateManager& mgr, float arg) {
  return GetTransform().GetTranslation().GetY() -
             GameLogicMP1(mgr).GetPlayer()->GetTransform().GetTranslation().GetY() >
         0.25f;
}

bool CMetroidPrimeStage2MP1::HasPatrolPath(CStateManager& mgr, float arg) {
  return !mHasEventStarted && CPatternedMP1::HasPatrolPath(mgr, arg);
}

bool CMetroidPrimeStage2MP1::ShouldMove(CStateManager& mgr, float arg) { return !mHasEventStarted; }

bool CMetroidPrimeStage2MP1::CoverFind(CStateManager& mgr, float arg) {
  CVector3f delta = mDestPos - GetTranslation();
  return delta.MagSquared() < 90.f;
}

void CMetroidPrimeStage2MP1::Death(CStateManager& mgr, const CVector3f& direction,
                                   EScriptObjectState state) {
  if (IsAlive()) {
    KillActiveMetroids(mgr);
    ActivateHeadFx(mgr, false);
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mLockOnTargetCollider))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
    CPatternedMP1::Death(mgr, direction, state);
  }
}

void CMetroidPrimeStage2MP1::SpawnPhazonPool(CStateManager& mgr) {
  const CRayCastResultMP1 result = GetGroundContactPoint(mgr);
  if (result.IsValid()) {
    mSpawnXf = CTransform4f::Translate(result.GetPoint());
    if (CScriptWaypointMP1* waypoint = TCastToPtr< CScriptWaypointMP1 >(
            GameLogicMP1(mgr).ObjectById(mBossUtilityWaypointId))) {
      waypoint->SetTransform(mSpawnXf);
      SendScriptMsgs(kSS_AboutToMassivelyDie, mgr, kSM_None);
      mCanSpawnAi = true;
    }
  }
}

void CMetroidPrimeStage2MP1::ActivateHeadFx(CStateManager& mgr, bool active) {
  if (HasModelData()) {
    CAnimDataMP1& animData = *ModelData()->AnimationData();
    animData.SetEffectState(rstl::string_l(skEyesFx), active, mgr);
    animData.SetEffectState(rstl::string_l(skHeadFx), active, mgr);
  }
}

CRayCastResultMP1 CMetroidPrimeStage2MP1::GetGroundContactPoint(CStateManager& mgr) {
  return GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), -CVector3f::skUpVector, 30.f,
                                                 skPassEverythingFilter);
}

void CMetroidPrimeStage2MP1::CreateShockWave(CStateManager& mgr, const CShockWaveInfoMP1& info) {
  const CRayCastResultMP1 result = GetGroundContactPoint(mgr);
  if (result.IsValid()) {
    CShockWaveMP1GOC::CreateShockWaveGameObject(
        true, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId(), rstl::string_l("Shockwave"),
        CTransform4f::Translate(result.GetPoint()), GetUniqueId(), info, 1.5f, 0.5f, xa44_, xa54_);
  }
}

void CMetroidPrimeStage2MP1::BlastShake(float magnitude, CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f delta = GetTranslation() - player->GetTranslation();
  const float shake = skMaxGroundShakeRadius - skGroundShakeDecayPerMeter * delta.Magnitude();
  if (shake > 0.f && player->GetSurfaceRestraint() != CPlayerMP1::kSR_Air) {
    GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
        mgr, CCameraShakeDataMP1::HardVertShake(skGroundShakeDuration, shake), true, true);
  }
}

int CMetroidPrimeStage2MP1::GetMaxSpawnCount(CStateManager& mgr) { return 2; }

void CMetroidPrimeStage2MP1::StartSpectralFade(CStateManager& mgr) {
  mStateMachineState.SetDelay(skFadeOutTime);
  mIsPhaseTransitioning = true;
  mIsSpaceWarping = true;
  mPhaseAlpha = 1.f;
  mCanSpawnAi = false;
  const bool visible =
      skVisorIndex[GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor()] == mCurrentVisorPhase;
  const CObjectId sfx = visible ? NMP1AudioSounds::SFXmth_b_fadeout_00_oneshot
                                : NMP1AudioSounds::SFXmth_b_fadein_00_oneshot;
  if (visible) {
    CGameArea* const area = GetOwnerGOC()->EntityGOC()->GetArea();
    mElementGen.reset(NParticleUtilsMP1::elementgen_build(
        area->GetSceneProxy(), mParticleDesc,
        NParticleUtilsMP1::build_params(mgr, *area, this, mExternalData.mData)));
    if (mElementGen.get() != nullptr && HasModelData()) {
      const CTransform4f& xf = GetCreatureTransform(mgr);
      mElementGen->SetExternalScale(GetModelData()->GetScale());
      mElementGen->SetExternalRotation(CQuaternion::FromMatrix(xf));
      mElementGen->SetExternalTranslation(xf.GetTranslation());
    }
  }
  NMP1AudioUtils::CSfxManager::AddEmitter(sfx, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                          CVector3f::skZeroVector, true, false, 0x7f, 0);
  mPreviousVisorPhase = mCurrentVisorPhase;
  ++mCurrentVisorPhase;
  if (mCurrentVisorPhase > 2) {
    mCurrentVisorPhase = 0;
  }
}

uint CMetroidPrimeStage2MP1::GetAvoidanceStep(CStateManager& mgr, bool allowBackward) {
  const CTransform4f& xf = GetCreatureTransform(mgr);
  int start = allowBackward ? 0 : 1;
  CVector3f directions[3];
  directions[0] = -xf.GetColumn(2);
  directions[1] = xf.GetColumn(0);
  directions[2] = -xf.GetColumn(0);
  int available = 1 << start;
  for (int i = start; i < 3; ++i) {
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        xf.GetTranslation(), directions[i], 20.f, skPassEverythingFilter);
    if (!result.IsValid()) {
      available |= 1 << i;
    }
  }
  int choice = 0;
  if (available <= 7) {
    switch (CountSetBits(available)) {
    case 1:
      choice = available >> 1;
      break;
    case 2:
      if ((Area()->Random().Next() & 1) != 0) {
        choice = (available & 4) != 0 ? 2 : 1;
      } else {
        choice = (available & 1) ^ 1;
      }
      break;
    case 3:
      choice = Area()->Random().RangeI(start, 2);
      break;
    }
  }
  return skStepTbl[choice];
}

// How many are summoned at a time went with it in the GameCube game; now it decides what is
// summoned.
void CMetroidPrimeStage2MP1::UpdateSummonType(CStateManager& mgr) {
  const float hp = HealthInfo(mgr)->GetHP() * mHpFraction;
  if (hp > 0.f) {
    mDamagePhase = static_cast< int >(6.f - hp * 6.f);
  }
}

void CMetroidPrimeStage2MP1::SetBrainIntensityPhase(CStateManager& mgr, float phase) {
  if (HasModelData()) {
    if (CMaterialVariableDriverMP1GOC* const driver = const_cast< CMaterialVariableDriverMP1GOC* >(
            CMaterialVariableDriverMP1GOC::CastToConstPtr(
                mgr.GetObjectManager().GetComponentById(mBrainIntensityDriverId)))) {
      const float value = driver->RemapThroughPhaseSpline(phase);
      driver->CMaterialVariableDriverMP1GOC::ApplyColor(mgr, CColor4f(value, value, value, 1.f));
    }
  }
}

void CMetroidPrimeStage2MP1::SetBrainIntensityDriverId(TUniqueId id) {
  mBrainIntensityDriverId = id;
}

// It moves as the model does at this size.
void CMetroidPrimeStage2MP1::FixTranslationDampening(float modelScale) {
  const float scale = 1.f / (0.625f * modelScale);
  mMoveScale = CVector3f(scale, scale, scale);
}

const CTransform4f& CMetroidPrimeStage2MP1::GetCreatureTransform(CStateManager& mgr) const {
  if (const CCollisionActorMP1* actor = TCastToConstPtr< CCollisionActorMP1 >(
          GameLogicMP1(mgr).GetObjectById(mLockOnTargetCollider))) {
    return actor->GetTransform();
  }
  return GetTransform();
}

void CMetroidPrimeStage2MP1::PlayPainSound(CStateManager& mgr) {
  if (!mSfxHandle.IsPlaying()) {
    const TAreaId area = GetAreaId();
    NMP1AudioUtils::C3DEmitterParmData parms(1000.f, 0.1f, 1, 127, 20);
    parms.mTransform = GetCreatureTransform(mgr);
    parms.mVelocity = CVector3f::skZeroVector;
    parms.mSfxId = NMP1AudioSounds::SFXmth_r_electro_00_oneshot;
    parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
    parms.mEntityId = GetOwnerGOC()->GetEntityUniqueId();
    mSfxHandle =
        NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, false, 0x7f, ushort(area.Value()));
  }
}

void CMetroidPrimeStage2MP1::StepToPosition(const CVector3f& position) {
  pas::EStepDirection dir = FindBestStepDirection(GetBodyCtrl()->GetCommandMgr().GetMoveVector());
  BodyCtrl()->CommandMgr().ClearLocomotionCmds();
  if (dir == pas::kSD_Forward) {
    const CVector3f delta = mDestPos - GetTranslation();
    if (CVector3f::Dot(GetTransform().GetColumn(2).AsNormalized(), delta.AsNormalized()) <
        -0.258819f) {
      dir = pas::kSD_Backward;
    }
  }
  BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(dir, pas::kStep_Normal));
  const CVector3f target = position - GetTranslation();
  BodyCtrl()->CommandMgr().DeliverTargetVector(target);
}

CPathFindSearchAdapterMP1* CMetroidPrimeStage2MP1::GetSearchPath() { return &mSearchPath; }
