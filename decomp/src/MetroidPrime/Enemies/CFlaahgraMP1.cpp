#include "MetroidPrime/Enemies/CFlaahgraMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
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
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CFlaahgraPlantsMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CFlaahgraProjectileMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CFlaahgraRendererMP1RuntimeGOC.hpp"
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
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

const CColor4f CFlaahgraMP1::skFaintDamageColor(1.f, 0.5f, 0.f, 1.f);
const CColor4f CFlaahgraMP1::skBombDamageColor(1.f, 0.f, 0.f, 1.f);

const CFlaahgraMP1::SJointInfo CFlaahgraMP1::skLeftArmJointList[] = {
    {"L_elbow", "L_blade", 0.6f, 1.f},
    {"L_blade", "L_CLAW_LCTR", 0.6f, 1.f},
    {"L_CLAW_LCTR", "L_CLAW_END_LCTR", 0.6f, 1.f},
};
const CFlaahgraMP1::SJointInfo CFlaahgraMP1::skRightArmJointList[] = {
    {"R_elbow", "R_blade", 0.6f, 1.f},
    {"R_blade", "R_CLAW_LCTR", 0.6f, 1.f},
    {"R_CLAW_LCTR", "R_CLAW_END_LCTR", 0.6f, 1.f},
};
const CFlaahgraMP1::SSphereJointInfo CFlaahgraMP1::skSphereJointList[] = {
    {"Head_1", 1.5f}, {"Spine_2", 1.5f}, {"Spine_4", 1.5f}, {"Spine_6", 1.5f}, {"Collar", 1.5f},
};
const pas::ESeverity CFlaahgraMP1::skpAttackTypeLookup[] = {
    pas::kS_Three, pas::kS_Four, pas::kS_One, pas::kS_Zero, pas::kS_Invalid};
const int CFlaahgraMP1::skpComboChain[] = {-1, -1, -1, 2, -1};
const pas::ESeverity CFlaahgraMP1::skpFaintLookup[] = {pas::kS_Zero, pas::kS_One};
const pas::ESeverity CFlaahgraMP1::skpResetMirrorLookup[] = {pas::kS_Eight, pas::kS_Seven};

static const CIncludeExcludeCollisionFilterMP1
    skFloorFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Floor)));

CFlaahgraDataMP1::CFlaahgraDataMP1(const SLdrFlaahgraMP1& properties)
: mSmallScale(properties.x554_)
, mLargeScale(properties.x558_)
, mRetreatTime(properties.x55c_)
, mFaintToSmallHP(properties.mFaintToSmallHP)
, mSnakeVulnerability(
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mSnakeVulnerability))
, mProjectileRes(properties.mProjectileRes)
, mProjectileDamage(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage))
, mChargedProjectileRes(properties.mChargedProjectileRes)
, mChargedProjectileDamage(
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mChargedProjectileDamage))
, mGrowingPlantsRes(properties.mGrowingPlantsRes)
, mBombSlotDamage(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mBombSlotDamage))
, mActor(NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorParameters))
, mRetreatHP(properties.x564_)
, mDizzyDuration(properties.x568_)
, mCoverCooldown(properties.x56c_)
, mAnimation(NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mAnimationParameters))
, mDependencyGroup(properties.x370_) {}

CFlaahgraMP1::CFlaahgraMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CAnimResMPT& animRes, const CPatternedInfoMP1& pInfo,
                           const CActorParametersMP1& actParms, const CFlaahgraDataMP1& data,
                           CStateManager& mgr)
: CPatternedMP1(kPA_Flaahgra, kFT_Zero, info, xf, CModelDataMP1(), pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParms, CKnockBackMgrMP1::kCS_Large)
, mState(-1)
, mData(data)
, mRendererId(kInvalidUniqueId)
, mPlantsParticleGenDesc(NParticleUtilsMP1::build_gen_description(
      data.GetGrowingPlantsRes(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mNormalProjectileInfo(data.GetProjectileRes(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                        data.GetProjectileDamage())
, mBigStrikeProjectileInfo(data.GetChargedProjectileRes(),
                           GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                           data.GetChargedProjectileDamage())
, mProjectilesCreated(-1)
, mTargetMirrorWaypointId(kInvalidUniqueId)
, x780_(1)
, x784_(1)
, mStage(0)
, x78c_(CVector3f::skZeroVector)
, mMeleeInitialAnimState(-1)
, x7a8_(-1)
, x7ac_(1)
, x7b0_(1)
, x7b4_(-1)
, x7b8_(0.f)
, x7bc_(0.f)
, x7c0_(0.f)
, mActionDuration(0.f)
, mActionTimeLeft(0.f)
, x7c8_(-4.f)
, mGenerateEndCooldown(0.f)
, mHitSomethingTime(0.f)
, mFaintTime(0.f)
, mBombDamageTime(0.f)
, mHalfContactDamage(GetContactDamage())
, x7f8_(0)
, mProjectileAttacks(0)
, mHeadActor(kInvalidUniqueId)
, x810_(0.f)
, mCurHp(0.f)
, x81c_(0.f)
, mAimPosition(xf.GetTranslation())
, mFallDirection(CVector3f::skZeroVector)
, x8a0_(xf.GetColumn(2))
, mAnimRes(animRes)
, x8e4_24_loaded(false)
, x8e4_25_loading(false)
, x8e4_26_(false)
, x8e4_27_(false)
, x8e4_28_(false)
, x8e4_29_getup(false)
, x8e4_30_bigStrike(false)
, x8e4_31_(false)
, x8e5_24_(false)
, x8e5_26_(false)
, x8e5_27_(false)
, x8e5_28_(false)
, x8e5_29_(true) {
  SetDoTargetDistanceTest(false);
  mNormalProjectileInfo.Token().Lock();
  mBigStrikeProjectileInfo.Token().Lock();
  mHalfContactDamage.SetDamage(0.5f * mHalfContactDamage.GetDamage());
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetEnableLaggedBurnDeath(false);
  mDamageColor = skFaintDamageColor;
  InitializeTokens(mgr);
  float angle = 17.5f * (CMath::skPi / 180.f);
  for (int i = 0; i < 4; ++i) {
    const CVector3f dir(-CMath::FastCosR(angle), 0.f, CMath::FastSinR(angle));
    x82c_.push_back(GetTransform().Rotate(dir));
    const float offsetAngle = angle + CMath::Deg2Rad(45.f);
    const CVector3f offsetDir(-CMath::FastCosR(offsetAngle), 0.f, CMath::FastSinR(offsetAngle));
    x860_.push_back(GetTransform().Rotate(offsetDir));
    angle += CMath::Deg2Rad(90.f);
  }
}

CFlaahgraMP1::~CFlaahgraMP1() {}

void* CFlaahgraMP1::TypesMatch(int type) const {
  if (type == kTI_CFlaahgraMP1) {
    return const_cast< CFlaahgraMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CFlaahgraMP1::InitializeTokens(CStateManager& mgr) {
  SetTheModelData(mgr);
  x8e4_24_loaded = true;
}

void CFlaahgraMP1::PreThink(float dt, CStateManager& mgr) { CPatternedMP1::PreThink(dt, mgr); }

void CFlaahgraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CPatternedMP1::Think(dt, mgr);
  if (mLookTracking.get() != nullptr) {
    mLookTracking->UpdateLookTracking(mgr, dt);
  }
  UpdateCollisionManagers(dt, mgr);
  UpdateAILogicTimers(dt);
  UpdateHealthInfo(mgr);
  UpdateAimPosition(mgr, dt);
  SetForceWR(mgr, CVector3f::skZeroVector);
  SetImpulseWR(mgr, CVector3f::skZeroVector);
}

void CFlaahgraMP1::UpdateCollisionManagers(float dt, CStateManager& mgr) {
  mSphereCollision->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  mLeftArmCollision->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  mRightArmCollision->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
}

void CFlaahgraMP1::UpdateAILogicTimers(float dt) {
  if (x7c0_ > 0.f) {
    x7c0_ -= mStage >= 2 ? 1.25f * dt : dt;
  }
  if (x7bc_ > 0.f) {
    x7bc_ -= dt;
  }
  if (mHitSomethingTime > 0.f) {
    mHitSomethingTime -= dt;
  }
  if (mGenerateEndCooldown > 0.f) {
    mGenerateEndCooldown -= dt;
  }
  if (x8e4_29_getup && mBombDamageTime <= 6.f) {
    const float t = CMath::FastCosR(CMath::skPi * mBombDamageTime);
    mDamageColor =
        CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), skBombDamageColor, __builtin_fabsf(t));
    TakeDamage(CVector3f::skZeroVector, 0.f);
    mBombDamageTime += dt;
  }
}

void CFlaahgraMP1::UpdateHealthInfo(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  float damage = 0.f;
  for (auto it = mSphereColliders.begin(); it != mSphereColliders.end(); ++it) {
    if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(*it))) {
      damage = CMath::FastMax(damage, mCurHp - actor->HealthInfo(mgr)->GetHP());
    }
  }
  if (x780_ == 3 && !IsDizzy(mgr, 0.f)) {
    x810_ += damage;
  } else {
    x810_ = 0.f;
  }
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    RemoveMaterial(kMT_Orbit, mgr);
  } else {
    for (auto it = mSphereColliders.begin(); it != mSphereColliders.end(); ++it) {
      if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(*it))) {
        actor->HealthInfo(mgr)->SetHP(mCurHp);
      }
    }
  }
}

void CFlaahgraMP1::UpdateAimPosition(CStateManager& mgr, float dt) {
  const CCollisionActorMP1* head =
      TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(mHeadActor));
  if (head != nullptr && GetBodyCtrl()->GetCurrentStateId() != pas::kAS_GroundHit &&
      GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LieOnGround) {
    CVector3f target;
    if (x8e4_30_bigStrike) {
      target = (GetTransform() * GetScaledLocatorTransform(rstl::string_l("lockon_target_LCTR")))
                   .GetTranslation();
    } else if (UseHeadColActor()) {
      target = head->GetTranslation();
    } else {
      target = GetTranslation() + CVector3f(-0.f, 3.7675f, 0.f) +
               GetModelData()->GetScale().GetX() * CVector3f(-0.f, 4.155f, 0.f);
    }
    const CVector3f diff = target - mAimPosition;
    if (diff.IsNormalizable()) {
      const float mag = diff.Magnitude();
      const float step = 125.f * dt;
      if (mag > step) {
        mAimPosition += step * ((1.f / mag) * diff);
      } else {
        mAimPosition = target;
      }
    }
  }
}

void CFlaahgraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_InitializedInArea:
    if (!x8e4_25_loading && !x8e4_24_loaded) {
      logic.AreaGameLogic(GetAreaId())->AddPlayerActorsLoading(1);
      x8e4_25_loading = true;
    }
    InitMirrorStatusInfo(mgr);
    break;
  case kSM_Activate:
    if (!x8e5_27_) {
      SetupCollisionManager(mgr);
      mRendererId = CFlaahgraRendererMP1RuntimeGOC::CreateFlaahgraRendererMP1GameObject(
          true, mgr, GetUniqueId(), GetAreaId(), GetTransform());
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
      BodyCtrl()->Activate(mgr);
      x8e5_27_ = true;
    }
    break;
  case kSM_Deleted:
    if (x8e5_27_) {
      mLeftArmCollision->Destroy(mgr);
      mRightArmCollision->Destroy(mgr);
      mSphereCollision->Destroy(mgr);
      logic.DeleteObjectRequest(mRendererId);
      mRendererId = kInvalidUniqueId;
      x8e5_27_ = false;
    }
    break;
  case kSM_Touched:
    if (HealthInfo(mgr)->GetHP() > 0.f) {
      if (const CCollisionActorMP1* actor =
              TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(uid))) {
        if (actor->GetLastTouchedObject() == logic.GetPlayer()->GetUniqueId() &&
            mCurDamageRemTime <= 0.f) {
          CDamageInfoMP1 damage = GetContactDamage();
          if (x7a8_ == 4) {
            damage = mHalfContactDamage;
          } else if (!IsSwipeAttack()) {
            damage.SetDamage(0.5f * damage.GetDamage());
          }
          logic.ApplyDamage(mgr, GetUniqueId(), logic.GetPlayer()->GetUniqueId(), GetUniqueId(),
                            damage, NStateManagerLogicDefaults::default_damage_filter(),
                            NStateManagerLogicDefaults::default_knockback_dir(),
                            rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
        }
      }
    }
    break;
  case kSM_Damage:
    if (HealthInfo(mgr)->GetHP() > 0.f && IsDamageableCollisionActor(uid)) {
      if (const CCollisionActorMP1* actor =
              TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(uid))) {
        if (const CGameProjectileMP1* projectile = TCastToConstPtr< CGameProjectileMP1 >(
                logic.GetObjectById(actor->GetLastTouchedObject()))) {
          if (x780_ == 3 && !IsDizzy(mgr, 0.f) &&
              GetBodyCtrl()->HasBodyState(pas::kAS_LoopReaction)) {
            TakeDamage(CVector3f::skZeroVector, 0.f);
            if (x810_ >= mData.GetRetreatHP() - projectile->GetCurrentDamageInfo().GetDamage()) {
              BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopHitReactionCmdMP1(pas::kRT_One));
            } else if (uid == mHeadActor &&
                       (projectile->GetCurrentDamageInfo().GetWeaponMode().IsCharged() ||
                        projectile->GetCurrentDamageInfo().GetWeaponMode().IsComboed() ||
                        projectile->GetCurrentDamageInfo().GetWeaponMode().GetType() ==
                            kWT_Missile)) {
              BodyCtrl()->CommandMgr().DeliverCmd(
                  CBCKnockBackCmdMP1(-GetTransform().GetColumn(2), pas::kS_One));
            }
          }
        }
      }
    }
    break;
  case kSM_Decrement:
    x780_ = 0;
    break;
  case kSM_Close:
    ApplyBombSlotDamage(mgr);
    break;
  case kSM_Start:
    x8e4_31_ = false;
    break;
  case kSM_Stop:
    x8e4_31_ = true;
    break;
  case kSM_Play:
    mHitSomethingTime = 3.f;
    break;
  case kSM_Action:
    if (TCastToConstPtr< CGameProjectileMP1 >(logic.GetObjectById(uid)) != nullptr) {
      x7f8_ = mStage;
    }
    break;
  case kSM_SetToMax:
    mFaintTime = 0.f;
    break;
  case kSM_Reset:
    x8e5_28_ = true;
    break;
  case kSM_SuspendedMove:
    if (mLeftArmCollision.get() != nullptr) {
      mLeftArmCollision->ProcessAIUpdateDisabled(mgr);
    }
    if (mRightArmCollision.get() != nullptr) {
      mRightArmCollision->ProcessAIUpdateDisabled(mgr);
    }
    if (mSphereCollision.get() != nullptr) {
      mSphereCollision->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

void CFlaahgraMP1::InitMirrorStatusInfo(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mMirrorWaypoints.clear();
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Modify, kSM_Follow, true)) {
      const TUniqueId id = logic.GetIdForScript(it->mTarget);
      if (TCastToConstPtr< CScriptWaypointMP1 >(logic.GetObjectById(id)) != nullptr) {
        mMirrorWaypoints.push_back(id);
      }
    }
  }
}

void CFlaahgraMP1::SetupCollisionManager(CStateManager& mgr) {
  const CVector3f scale = GetModelData()->GetScale();
  const float large = mData.GetLargeScale();
  ModelData()->SetScale(CVector3f(large, large, large));
  rstl::vector< SJointCollisionDescriptionMP1 > leftArm;
  leftArm.reserve(3);
  AddCollisionList(skLeftArmJointList, 3, leftArm);
  mLeftArmCollision.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), leftArm, true));
  SetMaterialProperties(mLeftArmCollision, mgr);
  rstl::vector< SJointCollisionDescriptionMP1 > rightArm;
  rightArm.reserve(3);
  AddCollisionList(skRightArmJointList, 3, rightArm);
  mRightArmCollision.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), rightArm, true));
  SetMaterialProperties(mRightArmCollision, mgr);
  rstl::vector< SJointCollisionDescriptionMP1 > spheres;
  spheres.reserve(5);
  AddSphereCollisionList(skSphereJointList, 5, spheres);
  mSphereCollision.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), spheres, true));
  SetMaterialProperties(mSphereCollision, mgr);
  SetupHealthInfo(mgr);
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                             CMaterialListMP1(kMT_Solid),
                             CMaterialListMP1(kMT_CollisionActor, kMT_Player, kMT_AIPassthrough)));
  AddMaterial(kMT_ProjectilePassthrough, kMT_Target, kMT_Orbit, mgr);
  RemoveMaterial(kMT_Solid, mgr);
  if (!close_enough(scale, GetModelData()->GetScale(), 0.0001f)) {
    ModelData()->SetScale(scale);
  }
  mSphereCollision->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
  mLeftArmCollision->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
  mRightArmCollision->AddMaterialList(mgr, CMaterialListMP1(kMT_AIJoint, kMT_CameraPassthrough));
}

bool CFlaahgraMP1::IsSwipeAttack() const { return x7a8_ == 2 || x7a8_ == 3 || x7a8_ == 4; }

bool CFlaahgraMP1::IsDamageableCollisionActor(TUniqueId id) const {
  for (auto it = mSphereColliders.begin(); it != mSphereColliders.end(); ++it) {
    if (*it == id) {
      return true;
    }
  }
  return false;
}

void CFlaahgraMP1::ApplyBombSlotDamage(CStateManager& mgr) {
  const CDamageInfoMP1 damage(CWeaponModeMP1(kWT_Bomb), mData.GetRetreatTime(), 0.f, 0.f,
                              CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
  const float hp = HealthInfo(mgr)->GetHP() - damage.GetDamage();
  HealthInfo(mgr)->SetHP(hp);
  mFaintTime = mData.GetFaintToSmallHP();
  x8e4_29_getup = true;
  mBombDamageTime = 0.f;
  mDamageColor = skBombDamageColor;
  ++mStage;
}

void CFlaahgraMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (GetModelData()->HasModel()) {
    EnsureRendered(mgr);
  }
}

bool CFlaahgraMP1::CanRenderUnsorted(const CStateManager& mgr) const { return true; }

rstl::optional_object< CAABox > CFlaahgraMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

CVector3f CFlaahgraMP1::GetTranslationForScanRange(const CStateManager& mgr) const {
  return GetAimPosition(mgr, 0.f);
}

CVector3f CFlaahgraMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  return mAimPosition;
}

float CFlaahgraMP1::GetScanObjectIndicatorOffset(const CStateManager& mgr) const {
  if (const CCollisionActorMP1* head =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(mHeadActor))) {
    return head->GetSphereRadius() * (UseHeadColActor() ? 1.5f : 1.f);
  }
  return 0.f;
}

bool CFlaahgraMP1::UseHeadColActor() const {
  return x780_ == 0 || x8e4_28_ || IsFiringProjectile() || IsPlantStrikeAttack();
}

CProjectileInfoMP1* CFlaahgraMP1::ProjectileInfo() {
  return x8e4_30_bigStrike ? &mBigStrikeProjectileInfo : &mNormalProjectileInfo;
}

void CFlaahgraMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f locatorXf = GetLctrTransform(node);
    const CVector3f attackTarget = GetAttackTargetPos(mgr);
    if (x7b4_ == 0 || x7b4_ == 1) {
      if (mProjectilesCreated == 0) {
        mProjectileDirs.clear();
        CVector3f intercept = ProjectileInfo()->PredictInterceptPos(
            mgr, locatorXf.GetTranslation(), attackTarget, *logic.GetPlayer(), false, dt);
        mProjectileDirs.push_back(intercept);
        CMatrix3f basis = GetTransform().BuildMatrix3f();
        const CMatrix3f rotation =
            CMatrix3f::RotateZ(CRelAngle::FromDegrees(x7b4_ == 1 ? -4.f : 4.f));
        for (int i = 1; i < 5; ++i) {
          const CVector3f local = GetTransform().TransposeRotate(intercept - GetTranslation());
          basis = basis * rotation;
          const CVector3f origin = GetTranslation();
          const CVector3f offset = basis * local;
          intercept.SetX(origin.GetX() + offset.GetX());
          intercept.SetZ(origin.GetZ() + offset.GetZ());
          mProjectileDirs.push_back(intercept);
        }
      }
      if (mProjectilesCreated >= 0 && mProjectilesCreated < mProjectileDirs.size()) {
        LaunchFlaahgraProjectile(CTransform4f::LookAt(locatorXf.GetTranslation(),
                                                      mProjectileDirs[mProjectilesCreated],
                                                      CVector3f::skUpVector, 1.9073486e-06f),
                                 mgr);
        ++mProjectilesCreated;
      }
    } else {
      CVector3f target = ProjectileInfo()->PredictInterceptPos(
          mgr, locatorXf.GetTranslation(), attackTarget, *logic.GetPlayer(), false, dt);
      const CVector3f front = GetTransform().GetColumn(2);
      const CVector3f direction(target.GetX() - locatorXf.GetTranslation().GetX(), 0.f,
                                target.GetZ() - locatorXf.GetTranslation().GetZ());
      if (CVector3f::GetAngleDiff(front, direction) > CMath::Deg2Rad(45.f)) {
        if (direction.IsNormalizable()) {
          const CVector3f turned =
              CVector3f::Slerp(front, direction.AsNormalized(), CRelAngle::FromDegrees(45.f));
          target = locatorXf.GetTranslation() + direction.Magnitude() * turned;
        } else {
          target = locatorXf.GetTranslation() + direction.Magnitude() * locatorXf.GetColumn(2);
        }
      }
      LaunchFlaahgraProjectile(CTransform4f::LookAt(locatorXf.GetTranslation(), target,
                                                    CVector3f::skUpVector, 1.9073486e-06f),
                               mgr);
    }
    handled = true;
    break;
  }
  case kUE_BeginAction:
    x8e4_26_ = true;
    mActionTimeLeft = mActionDuration = GetGrowthTimeLeft();
    break;
  case kUE_ScreenShake:
    ProcessStompGround(mgr, GetLctrTransform(node).GetTranslation());
    handled = true;
    break;
  case kUE_AlignTargetRot:
    if (mTargetMirrorWaypointId != kInvalidUniqueId && x780_ != 0) {
      if (CScriptWaypointMP1* waypoint =
              TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(mTargetMirrorWaypointId))) {
        logic.DeliverScriptMsg(waypoint, GetUniqueId(), kSM_Arrived);
        if (x7f8_ > 0) {
          --x7f8_;
        }
      }
    }
    break;
  case kUE_GenerateEnd: {
    const CTransform4f locatorXf = GetLctrTransform(node);
    const CVector3f aimPos = logic.GetPlayer()->GetAimPosition(mgr, 0.f);
    CVector3f origin = locatorXf.GetTranslation();
    origin.SetY(rstl::max_val(origin.GetY(), aimPos.GetY()));
    CTransform4f xf = GetTransform();
    xf.SetTranslation(origin);
    const CRayCastResultMP1 result = logic.RayStaticIntersection(
        xf.GetTranslation(), CVector3f::skDownVector, 100.f, skFloorFilter);
    if (result.IsValid()) {
      xf.SetTranslation(result.GetPoint());
      CFlaahgraPlantsMP1RuntimeGOC::CreateFlaahgraPlantsMP1GameObject(
          true, mgr, mPlantsParticleGenDesc, mData.GetActorParameters(), GetUniqueId(), GetAreaId(),
          xf, mData.GetBombSlotDamage(), CVector3f(5.f, 5.f, 10.f));
      mGenerateEndCooldown = 8.f;
    }
    x8e4_27_ = true;
    break;
  }
  case kUE_ObjectDrop:
    SendScriptMsgs(kSS_Modify, mgr, kSM_None);
    break;
  default:
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

CVector3f CFlaahgraMP1::GetAttackTargetPos(CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  CVector3f pos = player.GetTranslation();
  if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
    pos += CVector3f(-0.f, player.GetEyeHeight() + -0.5f, 0.f);
  } else {
    pos = player.GetMorphBall()->GetBallToWorld().GetTranslation();
  }
  return pos;
}

void CFlaahgraMP1::LaunchFlaahgraProjectile(const CTransform4f& xf, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (ProjectileInfo()->Token().TryToCache() &&
      logic.CanCreateProjectile(GetUniqueId(), kWT_AI, 6)) {
    const CDamageInfoMP1 damage = ProjectileInfo()->GetDamage();
    const TUniqueId id = CFlaahgraProjectileMP1RuntimeGOC::CreateFlaahgraProjectileMP1GameObject(
        true, mgr, x8e4_30_bigStrike, ProjectileInfo()->Token(), xf, damage, GetUniqueId(),
        GetAreaIdForPersistence());
    logic.ObjectById(id);
  }
}

float CFlaahgraMP1::GetGrowthTimeLeft() const {
  const CCharAnimTime time =
      GetAnimationData()->GetTimeOfUserEvent(kUE_EndAction, CCharAnimTime::Infinity());
  return time == CCharAnimTime::Infinity() ? 0.f : time.GetSeconds();
}

void CFlaahgraMP1::ProcessStompGround(CStateManager& mgr, const CVector3f& pos) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1& player = *logic.GetPlayer();
  const float strength = 0.75f - 0.f * (pos - player.GetTranslation()).Magnitude();
  if (strength > 0.f && player.GetSurfaceRestraint() != CPlayerMP1::kSR_Air &&
      !player.IsInsideFluid()) {
    if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) {
      CCameraManagerMP1* cameras = logic.GetCameraManager();
      if (cameras->GetCurrentCameraId() == cameras->GetFirstPersonCamera()->GetUniqueId()) {
        cameras->AddCameraShaker(mgr, CCameraShakeDataMP1::HardVertShake(2.f, strength), true,
                                 true);
      }
    } else {
      player.ApplyImpulseWR(mgr, player.GetMass(mgr) * (strength * (25.f * CVector3f::skUpVector)),
                            CAxisAngle::ZeroRotation());
      player.SetMoveState(NPlayer::kMS_ApplyJump, mgr);
    }
  }
}

void CFlaahgraMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  if (IsAlive()) {
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Dead"));
    if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
      BodyCtrl()->UnFreeze(mgr);
    }
    mAlive = false;
    if (!gpGameState->GameOptions().IsGalleryItemSelectable(
            NGalleryItemsMP1::EGalleryItemsMP1(55))) {
      gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(55),
                                                          NGalleryItemsMP1::EGalleryItemState(1));
    }
  }
}

bool CFlaahgraMP1::OffLine(CStateManager& mgr, float arg) { return x8e5_28_ && x8e5_29_; }

bool CFlaahgraMP1::HitSomething(CStateManager& mgr, float arg) { return mHitSomethingTime > 0.f; }

bool CFlaahgraMP1::AIStage(CStateManager& mgr, float arg) {
  return x780_ == static_cast< int >(arg);
}

static inline CVector2f Flat(const CVector3f& vec) { return CVector2f(vec.GetX(), vec.GetZ()); }

bool CFlaahgraMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const CVector2f dir = Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
  const CVector2f front = Flat(GetTransform().GetColumn(2));
  return CVector2f::GetAngleDiff(front, dir) > CMath::Deg2Rad(15.f);
}

bool CFlaahgraMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mStage > 0 && mStage <= 3 && x7c0_ <= 0.f) {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    if (!player.IsInsideFluid()) {
      const CVector3f delta = player.GetTranslation() - GetTranslation();
      if (!x8e4_31_) {
        const float distSq = Flat(delta).MagSquared();
        const float minSq = mMinAttackRange * mMinAttackRange;
        const float maxSq = mMaxAttackRange * mMaxAttackRange;
        if ((distSq >= minSq && distSq <= maxSq &&
             player.GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed) ||
            (mGenerateEndCooldown <= 0.f && player.GetVelocityWR(mgr).MagSquared() >= 25.f)) {
          const CVector2f target = Flat(delta);
          const CVector2f front = Flat(GetTransform().GetColumn(2));
          return CVector2f::GetAngleDiff(front, target) < CMath::Deg2Rad(45.f);
        }
      }
    }
  }
  return false;
}

bool CFlaahgraMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  if (mStage >= 0 && mStage <= 3 && ShouldFire(mgr, arg) && mStage >= 2) {
    return mProjectileAttacks >= 2;
  }
  return false;
}

bool CFlaahgraMP1::ShouldFire(CStateManager& mgr, float arg) {
  if (x7c0_ <= 0.f && !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid()) {
    const CVector2f dir = Flat(GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
    const CVector2f front = Flat(GetTransform().GetColumn(2));
    return CVector2f::GetAngleDiff(front, dir) < CMath::Deg2Rad(45.f);
  }
  return false;
}

bool CFlaahgraMP1::BreakAttack(CStateManager& mgr, float arg) {
  return mFaintTime >= mData.GetFaintToSmallHP() && !x8e4_29_getup;
}

bool CFlaahgraMP1::IsDizzy(CStateManager& mgr, float arg) {
  return GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LoopReaction;
}

bool CFlaahgraMP1::CoverCheck(CStateManager& mgr, float arg) {
  if (x7f8_ > 0 || x7bc_ <= 0.f) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = mMirrorWaypoints.begin(); it != mMirrorWaypoints.end(); ++it) {
      const CEntityMP1* waypoint = logic.GetObjectById(*it);
      if (waypoint != nullptr && waypoint->GetActive()) {
        return true;
      }
    }
  }
  return false;
}

bool CFlaahgraMP1::AnimOver(CStateManager& mgr, float arg) { return mState == 4; }

void CFlaahgraMP1::FadeOut(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mSphereCollision->SetActive(mgr, true);
    mLeftArmCollision->SetActive(mgr, true);
    mRightArmCollision->SetActive(mgr, true);
    x784_ = x780_;
    x81c_ = GetModelData()->GetScale().GetX();
    UpdateScale(1.f, x81c_, mData.GetLargeScale());
    x780_ = 3;
    x7c0_ = 2.f;
    x8e4_26_ = false;
    x8e4_29_getup = false;
    mDamageColor = skFaintDamageColor;
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    x8e5_29_ = false;
    break;
  default:
    break;
  }
}

void CFlaahgraMP1::UpdateScale(float t, float minScale, float maxScale) {
  if (HasModelData()) {
    const float value = t * (maxScale - minScale) + minScale;
    const CVector3f scale(value, value, value);
    ModelData()->SetScale(scale);
    GetOwnerGOC()->EntityGOC()->SetScale(scale);
  }
}

void CFlaahgraMP1::FadeIn(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    if (HealthInfo(mgr)->GetHP() > 0.f) {
      SendScriptMsgs(kSS_Exited, mgr, kSM_None);
    }
    if (!x8e4_29_getup) {
      SendScriptMsgs(kSS_CloseIn, mgr, kSM_None);
    }
    break;
  default:
    break;
  }
}

void CFlaahgraMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Taunt) {
        mState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::kTT_Zero));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Taunt) {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mHitSomethingTime = 0.f;
    break;
  }
}

void CFlaahgraMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = 2;
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Zero, CVector3f::skZeroVector));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mSphereCollision->SetActive(mgr, true);
    x7c0_ = 11.f;
    break;
  }
}

void CFlaahgraMP1::Growth(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    x8e4_26_ = false;
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCGenerateCmdMP1(pas::kGType_Two, CVector3f::skZeroVector));
    x784_ = x780_;
    x81c_ = GetModelData()->GetScale().GetX();
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(pas::kGType_Two, CVector3f::skZeroVector));
      }
      break;
    case 2: {
      const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        if (x8e4_26_) {
          mActionTimeLeft = CMath::FastMax(0.f, mActionTimeLeft - arg);
          UpdateScale(mActionDuration > 0.f ? 1.f - mActionTimeLeft / mActionDuration : 1.f, x81c_,
                      mData.GetLargeScale());
        }
      } else {
        mState = 4;
      }
      const CVector3f target = logic.GetPlayer()->GetTranslation() - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(target);
      break;
    }
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    UpdateScale(1.f, x81c_, mData.GetLargeScale());
    x8e4_26_ = false;
    x780_ = 3;
    mLeftArmCollision->SetActive(mgr, true);
    mRightArmCollision->SetActive(mgr, true);
    x8e4_29_getup = false;
    mDamageColor = skFaintDamageColor;
    break;
  }
}

void CFlaahgraMP1::Faint(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    mFaintTime = 0.f;
    x7f8_ = 0;
    mProjectileAttacks = 0;
    SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    SendScriptMsgs(kSS_Retreat, mgr, kSM_None);
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCKnockDownCmdMP1(-GetTransform().GetColumn(2), skpFaintLookup[x7ac_]));
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Fall) {
        mState = 2;
        ComputeFaintAdjustVect();
        UpdateHeadDamageVulnerability(mgr, true);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockDownCmdMP1(-GetTransform().GetColumn(2), skpFaintLookup[x7ac_]));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LieOnGround) {
        BodyCtrl()->FaceDirection(mgr, mFallDirection, arg);
      } else {
        mFaintTime += arg;
        if (mFaintTime >= mData.GetFaintToSmallHP()) {
          mState = 4;
        }
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    x8e4_27_ = false;
    x7ac_ = x7ac_ == 0 ? 1 : 0;
    x780_ = 3;
    UpdateHeadDamageVulnerability(mgr, false);
    break;
  }
}

void CFlaahgraMP1::ComputeFaintAdjustVect() {
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector3f right = x7ac_ == 0 ? GetTransform().GetColumn(0) : -GetTransform().GetColumn(0);
  float bestDot = 1.1754944e-38f;
  mFallDirection = right;
  const rstl::reserved_vector< CVector3f, 4 >& dirs = x7ac_ == 0 ? x860_ : x82c_;
  for (auto it = dirs.begin(); it != dirs.end(); ++it) {
    if (CVector3f::Dot(right, *it) >= 0.f) {
      const float dot = CVector3f::Dot(front, *it);
      if (dot > bestDot) {
        mFallDirection = *it;
        bestDot = dot;
      }
    }
  }
}

void CFlaahgraMP1::UpdateHeadDamageVulnerability(CStateManager& mgr, bool vulnerable) {
  if (CCollisionActorMP1* head =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadActor))) {
    head->SetDamageVulnerability(vulnerable ? mData.GetSnakeVulnerability()
                                            : *GetDamageVulnerability());
  }
}

void CFlaahgraMP1::GetUp(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x784_ = x780_;
    mState = 0;
    x8e4_28_ = true;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mState = 2;
        x7a8_ = x8e4_29_getup ? -1 : 4;
        const CVector3f extension(0.5f, 0.f, 7.f);
        ExtendTouchBounds(mgr, mLeftArmCollision, extension);
        ExtendTouchBounds(mgr, mRightArmCollision, extension);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGetupCmdMP1(x8e4_29_getup ? pas::kGetup_Zero : pas::kGetup_One));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    x7a8_ = -1;
    x7c0_ = x8e4_29_getup ? 5.f : 0.f;
    x8e4_28_ = false;
    x8e4_29_getup = false;
    ExtendTouchBounds(mgr, mLeftArmCollision, CVector3f::skZeroVector);
    ExtendTouchBounds(mgr, mRightArmCollision, CVector3f::skZeroVector);
    mDamageColor = skFaintDamageColor;
    break;
  }
}

void CFlaahgraMP1::ExtendTouchBounds(CStateManager& mgr,
                                     const rstl::single_ptr< CCollisionActorManagerMP1 >& colMgr,
                                     const CVector3f& extension) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (uint i = 0; i < colMgr->GetNumCollisionActors(); ++i) {
    if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(
            logic.ObjectById(colMgr->GetCollisionDescFromIndex(i).mActorId))) {
      actor->SetExtendedTouchBounds(extension);
    }
  }
}

void CFlaahgraMP1::Suck(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    x8e4_26_ = false;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
    x784_ = x780_;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        if (x8e4_26_) {
          mActionTimeLeft = CMath::FastMax(0.f, mActionTimeLeft - arg);
          UpdateScale(mActionDuration > 0.f ? 1.f - mActionTimeLeft / mActionDuration : 1.f,
                      mData.GetLargeScale(), mData.GetSmallScale());
        }
      } else {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    x8e4_26_ = false;
    x780_ = 2;
    mLeftArmCollision->SetActive(mgr, false);
    mRightArmCollision->SetActive(mgr, false);
    break;
  }
}

void CFlaahgraMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    if (mLookTracking.get() != nullptr) {
      mLookTracking->StartLookTracking(false);
    }
    x8e5_29_ = false;
    break;
  case kStateMsg_Update: {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (ShouldTurn(mgr, 0.f)) {
      const float rate = GetAnimationData()->GetPlaybackRate();
      const CVector3f direction =
          logic.GetPlayer()->GetAimPosition(mgr, rate > 0.f ? 1.5f / rate : 0.f) - GetTranslation();
      if (direction.IsNormalizable()) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
      }
    }
    break;
  }
  case kStateMsg_Deactivate:
    if (mLookTracking.get() != nullptr) {
      mLookTracking->StopLookTracking();
    }
    break;
  }
}

void CFlaahgraMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    x7a8_ = FindBestMeleeAttackType(mgr);
    SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mState = skpComboChain[x7a8_] != -1 ? 1 : 2;
        if (IsSwipeAttack()) {
          ExtendTouchBounds(mgr, mLeftArmCollision, CVector3f(12.f, 12.f, 12.f));
          ExtendTouchBounds(mgr, mRightArmCollision, CVector3f(12.f, 12.f, 12.f));
        }
        x78c_ = GetAttackTargetVector(mgr);
        mMeleeInitialAnimState = GetBodyCtrl()->GetCurrentAnimId();
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(skpAttackTypeLookup[x7a8_]));
      }
      break;
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        if (mMeleeInitialAnimState != GetBodyCtrl()->GetCurrentAnimId()) {
          mState = 2;
        } else {
          BodyCtrl()->CommandMgr().DeliverTargetVector(x78c_);
          if (ShouldAttack(mgr, 0.f)) {
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCMeleeAttackCmdMP1(skpAttackTypeLookup[skpComboChain[x7a8_]]));
          }
        }
      } else {
        mState = 4;
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(x78c_);
      } else {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  case kStateMsg_Deactivate:
    ExtendTouchBounds(mgr, mLeftArmCollision, CVector3f::skZeroVector);
    ExtendTouchBounds(mgr, mRightArmCollision, CVector3f::skZeroVector);
    if (IsSwipeAttack()) {
      x7c0_ =
          (mAverageAttackTime + Area()->Random().Float() * mAttackTimeVariation) / (mStage + 1.f);
    }
    x7a8_ = -1;
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    break;
  }
}

uint CFlaahgraMP1::FindBestMeleeAttackType(CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ||
      (mGenerateEndCooldown <= 0.f && player.GetVelocityWR(mgr).MagSquared() >= 25.f)) {
    const CVector3f right = -GetTransform().GetColumn(0);
    return CVector3f::Dot(right, GameLogicMP1(mgr).GetPlayer()->GetVelocityWR(mgr)) > 0.f ? 1 : 0;
  }
  return 3;
}

CVector3f CFlaahgraMP1::GetAttackTargetVector(CStateManager& mgr) const {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  float part = 0.5f;
  if (IsPlantStrikeAttack()) {
    part = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ? 0.5f : 0.75f;
  }
  return player.GetAimPosition(mgr, part * GetBodyCtrl()->GetAnimTimeRemaining()) -
         GetTranslation();
}

void CFlaahgraMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    x7b4_ = 3;
    mProjectileAttacks = 0;
    SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    break;
  case kStateMsg_Update: {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mState = 2;
        x8e4_30_bigStrike = true;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(pas::kS_Eight, logic.GetPlayer()->GetTranslation(), false));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        const CVector3f target = logic.GetPlayer()->GetTranslation() - GetTranslation();
        BodyCtrl()->CommandMgr().DeliverTargetVector(target);
      } else {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    x7c0_ = (mAverageAttackTime + Area()->Random().Float() * mAttackTimeVariation) / (mStage + 1.f);
    x8e4_30_bigStrike = false;
    x7b4_ = -1;
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    break;
  }
}

void CFlaahgraMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = 0;
    SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    ++mProjectileAttacks;
    break;
  case kStateMsg_Update: {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    switch (mState) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mState = 2;
      } else {
        x7b4_ = 3;
        pas::ESeverity severity = pas::kS_Seven;
        if (x8e4_31_) {
          x7b4_ = 2;
          severity = pas::kS_Six;
        } else if (logic.GetPlayer()->GetVelocityWR(mgr).MagSquared() > 100.f) {
          const CVector3f right = -GetTransform().GetColumn(0);
          if (CVector3f::Dot(right, logic.GetPlayer()->GetVelocityWR(mgr)) < 0.f) {
            severity = pas::kS_Four;
            x7b4_ = 1;
          } else {
            severity = pas::kS_Three;
            x7b4_ = 0;
          }
          mProjectilesCreated = 0;
        }
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCProjectileAttackCmdMP1(severity, logic.GetPlayer()->GetTranslation(), false));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        const CVector3f target = logic.GetPlayer()->GetTranslation() - GetTranslation();
        BodyCtrl()->CommandMgr().DeliverTargetVector(target);
      } else {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    x7c0_ = (mAverageAttackTime + Area()->Random().Float() * mAttackTimeVariation) / (mStage + 1.f);
    x7b4_ = -1;
    mProjectilesCreated = -1;
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    break;
  }
}

void CFlaahgraMP1::Dizzy(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x7b8_ = 0.f;
    break;
  case kStateMsg_Update: {
    x7b8_ += arg;
    float duration = mData.GetDizzyDuration();
    if (mStage >= 2) {
      duration -= 1.5f;
    }
    if (x7b8_ >= duration) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    }
    break;
  }
  case kStateMsg_Deactivate:
    x7bc_ = mData.GetCoverCooldown();
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

void CFlaahgraMP1::Cover(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mTargetMirrorWaypointId = FindBestMirrorToReset(mgr);
    mState = mTargetMirrorWaypointId != kInvalidUniqueId ? 1 : 4;
    if (mTargetMirrorWaypointId != kInvalidUniqueId && mLookTracking.get() != nullptr) {
      mLookTracking->StartLookTracking(false);
    }
    break;
  case kStateMsg_Update: {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    switch (mState) {
    case 1:
      if (const CActorMP1* waypoint =
              static_cast< const CActorMP1* >(logic.GetObjectById(mTargetMirrorWaypointId))) {
        const CVector3f direction = waypoint->GetTranslation() - GetTranslation();
        const CVector2f front = Flat(GetTransform().GetColumn(2));
        if (CVector2f::GetAngleDiff(front, Flat(direction)) > CMath::Deg2Rad(15.f) &&
            direction.IsNormalizable()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
        } else {
          mState = 0;
          if (mLookTracking.get() != nullptr) {
            mLookTracking->StopLookTracking();
          }
        }
      } else {
        mState = 4;
      }
      break;
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mState = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(skpResetMirrorLookup[x7b0_]));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        if (const CActorMP1* waypoint =
                static_cast< const CActorMP1* >(logic.GetObjectById(mTargetMirrorWaypointId))) {
          const CVector3f target = waypoint->GetTranslation() - GetTranslation();
          BodyCtrl()->CommandMgr().DeliverTargetVector(target);
        }
      } else {
        mState = 4;
      }
      break;
    default:
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    if (mLookTracking.get() != nullptr) {
      mLookTracking->StopLookTracking();
    }
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    }
    mTargetMirrorWaypointId = kInvalidUniqueId;
    x7bc_ = mData.GetCoverCooldown();
    x7b0_ = x7b0_ == 0 ? 1 : 0;
    break;
  }
}

TUniqueId CFlaahgraMP1::FindBestMirrorToReset(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId best = kInvalidUniqueId;
  float bestDist = -1.f;
  const CVector3f playerPos = logic.GetPlayer()->GetTranslation();
  for (auto it = mMirrorWaypoints.begin(); it != mMirrorWaypoints.end(); ++it) {
    const CActorMP1* waypoint = static_cast< const CActorMP1* >(logic.GetObjectById(*it));
    if (waypoint != nullptr && waypoint->GetActive()) {
      const float dist = (waypoint->GetTranslation() - playerPos).MagSquared();
      if (dist > bestDist) {
        bestDist = dist;
        best = *it;
      }
    }
  }
  return best;
}

void CFlaahgraMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = GetBodyCtrl()->GetFallState() != pas::kFS_Zero ||
                     GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Fall
                 ? 1
                 : 0;
    SendScriptMsgs(kSS_CloseIn, mgr, kSM_None);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Two));
    break;
  case kStateMsg_Update:
    switch (mState) {
    case 1:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mState = 0;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Two));
      }
      break;
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
        if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Fall) {
          mState = 2;
          const CVector3f target = GetTranslation() + x8a0_;
          CTransform4f xf =
              CTransform4f::LookAt(GetTranslation(), target, CVector3f::skUpVector, 1.9073486e-06f);
          xf.SetTranslation(GetTranslation());
          SetTransform(xf);
          SendScriptMsgs(kSS_Dead, mgr, kSM_None);
          x8e5_26_ = true;
        } else {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCKnockDownCmdMP1(-GetTransform().GetColumn(2), pas::kS_Two));
        }
      }
      break;
    case 2: {
      CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Fall) {
        logic.DeleteObjectRequest(GetUniqueId());
      }
      break;
    }
    default:
      break;
    }
    break;
  default:
    break;
  }
}

void CFlaahgraMP1::AddCollisionList(const SJointInfo* list, int count,
                                    rstl::vector< SJointCollisionDescriptionMP1 >& out) {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId from = animData.GetLocatorSegId(rstl::string_l(list[i].from));
    const CSegId to = animData.GetLocatorSegId(rstl::string_l(list[i].to));
    if (from.IsValid() && to.IsValid()) {
      const SJointCollisionDescriptionMP1 desc =
          SJointCollisionDescriptionMP1::SphereSubdivideCollision(
              from, to, list[i].radius, list[i].separation, SJointCollisionDescriptionMP1::kOT_One,
              rstl::string_l(list[i].from), 10.f);
      out.push_back(desc);
    }
  }
}

void CFlaahgraMP1::SetMaterialProperties(rstl::single_ptr< CCollisionActorManagerMP1 >& colMgr,
                                         CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (uint i = 0; i < colMgr->GetNumCollisionActors(); ++i) {
    if (CCollisionActorMP1* actor = static_cast< CCollisionActorMP1* >(
            logic.ObjectById(colMgr->GetCollisionDescFromIndex(i).mActorId))) {
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                        CMaterialListMP1(kMT_Player),
                                        CMaterialListMP1(kMT_Trigger, kMT_NoStaticCollision,
                                                         kMT_Immovable, kMT_CollisionActor)));
      actor->AddMaterial(kMT_Trigger, kMT_ScanPassthrough, mgr);
      actor->SetDamageVulnerability(*GetDamageVulnerability());
    }
  }
}

void CFlaahgraMP1::AddSphereCollisionList(const SSphereJointInfo* list, int count,
                                          rstl::vector< SJointCollisionDescriptionMP1 >& out) {
  const CAnimDataMP1& animData = *GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId seg = animData.GetLocatorSegId(rstl::string_l(list[i].name));
    if (seg.IsValid()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          seg, list[i].radius, rstl::string_l(list[i].name), 10.f);
      out.push_back(desc);
    }
  }
}

void CFlaahgraMP1::SetupHealthInfo(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mSphereColliders.clear();
  for (uint i = 0; i < mSphereCollision->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mSphereCollision->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(id))) {
      const CHealthInfoMP1* health = HealthInfo(mgr);
      *actor->HealthInfo(mgr) = *health;
      if (desc.mName == rstl::string_l("Head_1")) {
        mHeadActor = id;
      }
      mSphereColliders.push_back(id);
    }
  }
  mCurHp = HealthInfo(mgr)->GetHP();
}

bool CFlaahgraMP1::IsPlantStrikeAttack() const { return x7a8_ == 0 || x7a8_ == 1; }

bool CFlaahgraMP1::IsFiringProjectile() const {
  return GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack;
}

void CFlaahgraMP1::SetTheModelData(CStateManager& mgr) {
  SetModelData(CModelDataMP1(mgr, *GetOwnerGOC(), mAnimRes, CAnimDataMP1::ETransformMode(0),
                             CModelLightingDataMP1::FromParams(mData.GetActorParameters())),
               mgr);
  CreateShadowIfNeeded();
  SetDrawShadow(true);
  Shadow()->SetIsAutoResize(false);
  SetupBodyController(CBodyStateInfoMP1::kBT_Restricted);
  const CStringHashedCase aimGrid = string_hashed_case_l("HeadAimGrid");
  if (GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(aimGrid.GetHash()).valid()) {
    mLookTracking.reset(NEW CLookTrackingMP1(
        *this, 80.f, 80.f, aimGrid, string_hashed_case_l("HeadAim.X"),
        string_hashed_case_l("HeadAim.Y"), string_hashed_case_l("neck_stabilizer_bind"), 1.f));
  }
}
