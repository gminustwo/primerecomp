#include "MetroidPrime/Enemies/CPatternedMP1.hpp"

#include "Collision/CCollidableCapsule.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCoverPointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"

#include "libm.h"

const float CPatternedMP1::skDamageHitTime = 0.33f;
const float CPatternedMP1::skActorApproachDistance = 3.f;
const float CPatternedMP1::skPercentFrozenForIceXDamage = 0.8f;
const float CPatternedMP1::skBurnOutTime = 1.5f;
const float CPatternedMP1::skMinDeathTimeScale = 0.1f;

// The checker has to know what is in a control block when only a function's body makes one.
template < typename T >
using CBlock = rstl::rc_ptr_private::rc_ptr_emplace_control_block< T >;
CHECK_SIZEOF(CBlock< CCollidableCapsule >, 0x58);
CHECK_SIZEOF(CBlock< CPathFindSearch >, 0xc98);

static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const CColor4i skDisintegrateColor(uchar(0xdd), uchar(0xdd), uchar(0x63), uchar(0xff));
static const CMaterialListMP1 skFlyerMaterials(kMT_Solid, kMT_Character, kMT_Target, kMT_Orbit);
static const CMaterialListMP1 skGroundMaterials(kMT_Solid, kMT_Character, kMT_GroundCollider,
                                                kMT_Target, kMT_Orbit);

void* CPatternedMP1::TypesMatch(int type) const {
  if (type == kTI_CPatternedMP1) {
    return const_cast< CPatternedMP1* >(this);
  }
  return CAiMP1::TypesMatch(type);
}

CPatternedMP1::CPatternedMP1(EPatternedAIMP1 character, EFlavorType flavor,
                             const CEntityInfoMP1& info, const CTransform4f& xf,
                             const CModelDataMP1& model, const CPatternedInfoMP1& pinfo,
                             EMovementType movement, EColliderType collider,
                             CBodyStateInfoMP1::EBodyType bodyType,
                             const CActorParametersMP1& params,
                             CKnockBackMgrMP1::ECreatureSize size)
: CAiMP1(info, xf, model,
         CAABox(CVector3f(pinfo.mBodyOrigin.GetX() - pinfo.mHalfExtent, pinfo.mBodyOrigin.GetY(),
                          pinfo.mBodyOrigin.GetZ() - pinfo.mHalfExtent),
                CVector3f(pinfo.mBodyOrigin.GetX() + pinfo.mHalfExtent,
                          pinfo.mBodyOrigin.GetY() + pinfo.mHeight,
                          pinfo.mBodyOrigin.GetZ() + pinfo.mHalfExtent)),
         pinfo.mMass, pinfo.mHealthInfo, pinfo.mDamageVulnerability,
         movement == kMT_Flyer ? skFlyerMaterials : skGroundMaterials, pinfo.mStateMachineId, params,
         pinfo.mStepUpHeight, 0.8f)
, mPatrolState(kPS_Invalid)
, mDestObj(kInvalidUniqueId)
, mDestPos(CVector3f::skZeroVector)
, mReflectedDestPos(CVector3f::skZeroVector)
, mWaypointPauseRemTime(0.f)
, mMinAttackRange(pinfo.mMinAttackRange)
, mMaxAttackRange(pinfo.mMaxAttackRange)
, mAverageAttackTime(pinfo.mAverageAttackTime)
, mAttackTimeVariation(pinfo.mAttackTimeVariation)
, mBehaviorOrient(kBO_MoveDir)
, mMoveVec(CVector3f::skZeroVector)
, mFaceVec(CVector3f::skZeroVector)
, mInPosition(false)
, mVerticalMovement(movement == kMT_Flyer)
, mSolidCollision(false)
, mOnGround(movement != kMT_Flyer)
, mPrevOnGround(true)
, mNoPatternShagging(false)
, mLookAtDeathDir(true)
, mEnergyAttractor(false)
, x491_0_(true)
, x491_1_(true)
, x491_2_(true)
, mAshType(0)
, mAnimState(kAS_NotReady)
, mCharacterType(character)
, mPatternStartPos(CVector3f::skZeroVector)
, mPatternStartPlayerPos(CVector3f::skZeroVector)
, mDestWPDelta(CVector3f::skZeroVector)
, mPatternTranslate(kPT_RelativeStart)
, mPatternOrient(kPO_ReversePlayerForward)
, mPatternFit(kPF_One)
, mBehavior(kB_Zero)
, mBehaviorModifiers(kBM_Zero)
, mAnim(model.HasModel() ? model.GetAnimationData()->GetAnimIdByName(
                               CStringHashedCase(pinfo.mAnimParams.GetInitialAnimation()))
                         : -1)
, mCurPattern(0)
, mLatestLeashPosition(CVector3f::skZeroVector)
, mLastPatrolDest(kInvalidUniqueId)
, mMoveSpeed(1.f)
, mSpeed(pinfo.mSpeed)
, mTurnSpeed(pinfo.mTurnSpeed)
, mDetectionRange(pinfo.mDetectionRange)
, mDetectionHeightRange(pinfo.mDetectionHeightRange)
, mDetectionAngle(cosf(pinfo.mDetectionAngle * 0.017453292f))
, mLeashRadius(pinfo.mLeashRadius)
, mPlayerLeashRadius(pinfo.mPlayerLeashRadius)
, mPlayerLeashTime(pinfo.mPlayerLeashTime)
, mCurPlayerLeashTime(0.f)
, mXDamageThreshold(pinfo.mXDamage)
, mFrozenXDamageThreshold(pinfo.mFrozenXDamage)
, mXDamageDelay(pinfo.mXDamageDelay)
, mLastHP(0.f)
, mAlphaDelta(0.f)
, mPendingFireDamage(0.f)
, mPendingShockDamage(0.f)
, mBurnThinkRateTimer(0.f)
, mMoveState(kMS_Zero)
, mFlavor(flavor)
, mHitByPlayerProjectile(false)
, mAlive(true)
, x574_2_(false)
, mFadeToDeath(false)
, mPendingMassiveDeath(false)
, mPendingMassiveFrozenDeath(false)
, mPatternShagged(false)
, mIsFlyer(movement == kMT_Flyer)
, mPathOverCount(0)
, mDisableMove(false)
, mPhazingOut(false)
, mBurning(false)
, mLaggedBurnDeath(false)
, mPendingDeath(false)
, mNextPendingShock(false)
, mPendingShock(false)
, mLostMassiveFrozenHP(false)
, mDieIf80PercFrozen(false)
, mNoXrayModel(false)
, mMakingBigStrike(false)
, mDrawParticles(true)
, mUpdateThermalFrozenState(params.IsHotInThermal())
, mThawed(params.IsHotInThermal())
, mKeepThermalVisorState(false)
, mEnableStateMachine(true)
, mStateControlledMassiveDeath(true)
, mJumpInLoop(pinfo.x1e9_)
, mUpdateRadarVisibility(pinfo.x152_)
, mIgnoreLooping(pinfo.x154_)
, mContactDamage(pinfo.mContactDamageInfo)
, mCurDamageRemTime(0.f)
, mDamageWaitTime(pinfo.mDamageWaitTime)
, mDamageCooldownTimer(-1.f)
, mColor(0.f, 0.f, 0.f, 1.f)
, mDamageColor(gpTweakGuiColors->x898_)
, mShadowStrength(1.f)
, mAnimDeltas(CVector3f::skZeroVector, CQuaternion::sNoRotation)
, mDeathSfx(pinfo.mDeathSfx)
, mIceShatterSfx(pinfo.mIceShatterSfx)
, mKnockBackMgr(size)
, mLatestPredictedTranslation(CVector3f::skZeroVector)
, mPredictedLeashTime(0.f)
, mIntoFreezeDur(pinfo.mIntoFreezeDur)
, mOutOfFreezeDur(pinfo.mOutOfFreezeDur)
, mFreezeDur(pinfo.mFreezeDur)
, mPreThinkDt(0.f)
, mDamageDur(0.f)
, mColliderType(collider)
, mBaseDamageMag(params.GetThermalHeat())
, mIceDirection(CVector3f::skDownVector)
, mIceStartTime(0.f)
, mLastFreezeFrame(-1)
, mXDamageParticlesScale(pinfo.mParticle1Scale)
, mIceXDamageParticlesScale(pinfo.mParticle2Scale)
, mMoveScale(1.f, 1.f, 1.f) {
  const CObjectId area = info.GetOwner() != nullptr
                             ? info.GetOwner()->EntityGOC()->GetAreaAssetId()
                             : CObjectId::Invalid();
  if (pinfo.mParticle1 != gkInvalidAssetId) {
    mXDamageParticles = TCachedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(pinfo.mParticle1, area));
    mXDamageParticles->Lock();
  }
  if (pinfo.mElectric != gkInvalidAssetId) {
    mXDamageElectric = TCachedToken< CElectricDescription >(
        NParticleUtilsMP1::electric_build_description(pinfo.mElectric, area));
    mXDamageElectric->Lock();
  }
  if (pinfo.mParticle2 != gkInvalidAssetId) {
    mIceXDamageParticles = TCachedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(pinfo.mParticle2, area));
    mIceXDamageParticles->Lock();
  }
  if (mContactDamage.GetRadius() > 0.f) {
    mContactDamage.SetRadius(0.f);
  }
  if (HasModelData()) {
    mNoXrayModel = !ModelData()->HasCustomModel(NModelDataMP1::kWM_XRay);
    SetupBodyController(bodyType);
    if (!pinfo.x1d0_.empty()) {
      mXDamageParticlesLocator = ModelData()->GetAnimationData()->GetLocatorSegId(pinfo.x1d0_);
    }
  }
  if (__builtin_fabsf(pinfo.mStepUpHeight) < 1e-5f) {
    SetStepUpHeight(0.1f);
  }
  Set_x31f(pinfo.x153_);
  if (pinfo.x151_) {
    const float radius = pinfo.mHalfExtent;
    const float height = CMath::FastMax(0.f, pinfo.mHeight - 2.f * radius);
    const CVector3f bottom = CVector3f::skUpVector * radius;
    const CCapsule capsule(bottom, bottom + CVector3f::skUpVector * height, radius);
    mCollisionObject = rstl::make_ncrc_ptr< CCollidableCapsule >(
        GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
        capsule, CCollidableCapsule::kTT_Unknown1);
  }
  if (Shadow() != nullptr) {
    mShadowStrength = pinfo.mShadowStrength;
    UpdateShadow();
  }
}

CPatternedMP1::~CPatternedMP1() {}

void CPatternedMP1::SetupBodyController(CBodyStateInfoMP1::EBodyType bodyType) {
  if (mBodyController.get() == nullptr) {
    mBodyController =
        rstl::single_ptr< CBodyControllerMP1 >(NEW CBodyControllerMP1(*this, mTurnSpeed, bodyType));
    mKnockBackMgr.SetEnableShock(
        mBodyController
            ->FindFirstAnimation(
                CPASAnimParmData(pas::kAS_AdditiveReaction, CPASAnimParm::FromEnum(0)), 1.f)
            .first > 0.f);
  }
}

void CPatternedMP1::SetShadowStrength(float strength) {
  mShadowStrength = strength;
  UpdateShadow();
}

const CBodyControllerMP1* CPatternedMP1::GetBodyCtrl() const { return mBodyController.get(); }

void CPatternedMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                    CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CAiMP1::AcceptScriptMsg(msg, sender, mgr);
  mCollisionManager.AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
    mLatestLeashPosition = GetTranslation();
    break;
  case kSM_OnFloor:
    if (!mVerticalMovement) {
      if (GetPhysicsObject(mgr) != nullptr) {
        SetConstantForceWR(mgr, CVector3f::skZeroVector);
      }
      AddMaterial(kMT_GroundCollider, mgr);
    }
    mOnGround = true;
    break;
  case kSM_Falling:
    if (!mVerticalMovement && GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
      SetConstantForceWR(mgr, CVector3f(0.f, -GetWeight(mgr), 0.f));
      RemoveMaterial(kMT_GroundCollider, mgr);
    }
    mOnGround = false;
    break;
  case kSM_Registered:
    if (mColliderType != kCT_One) {
      CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
      CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
      include.Remove(kMT_Character);
      exclude.Add(kMT_Character);
      SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    }
    if (mVerticalMovement) {
      SetMovementType(mgr, kMT_Stepped);
    }
    if (mCollisionObject.get() != nullptr) {
      SetCollisionObject(mgr, mCollisionObject);
      MaterialListChanged(mgr);
    }
    if (mUpdateRadarVisibility && !GetMaterialList().HasMaterial(kMT_ExcludeFromRadar)) {
      AddMaterial(kMT_ExcludeFromRadar, mgr);
    }
    BodyCtrl()->SetIgnoreLooping(mIgnoreLooping);
    SetAngularDisabled(true);
    break;
  case kSM_Deleted:
    if (const CAiStateMP1* state = mStateMachineState.GetActorState()) {
      state->CallFunc(mgr, *this, kStateMsg_Deactivate, 0.f);
    }
    break;
  case kSM_Damage:
    if (const CGameProjectileMP1* projectile =
            TCastToConstPtr< CGameProjectileMP1 >(logic.GetObjectById(sender))) {
      const CDamageInfoMP1& info = projectile->GetCurrentDamageInfo();
      if (info.GetWeaponMode().GetType() == kWT_Wave) {
        if (mKnockBackMgr.GetEnableShock() && info.GetWeaponMode().IsComboed() &&
            HealthInfo(mgr) != nullptr) {
          mNextPendingShock = true;
          KnockBack(GetTransform().GetColumn(2), mgr, info, info.GetKnockBackPower(), true, false);
          mKnockBackMgr.HitByComboWeapon(kWT_Wave);
        }
      } else if (info.GetWeaponMode().GetType() == kWT_Plasma) {
        if (mKnockBackMgr.GetEnableBurn() && info.GetWeaponMode().IsComboed() &&
            HealthInfo(mgr) != nullptr) {
          KnockBack(GetTransform().GetColumn(2), mgr, info, info.GetKnockBackPower(), true, false);
          mKnockBackMgr.HitByComboWeapon(kWT_Plasma);
        }
      }
      if (projectile->GetOwnerId() == logic.GetPlayer()->GetUniqueId()) {
        mHitByPlayerProjectile = true;
      }
    }
    break;
  case kSM_InvulnDamage:
    if (const CGameProjectileMP1* projectile =
            TCastToConstPtr< CGameProjectileMP1 >(logic.GetObjectById(sender))) {
      if (projectile->GetOwnerId() == logic.GetPlayer()->GetUniqueId()) {
        mHitByPlayerProjectile = true;
      }
    }
    break;
  case kSM_SuspendedMove:
    if (mUpdateRadarVisibility && !GetMaterialList().HasMaterial(kMT_ExcludeFromRadar)) {
      UpdateRadarVisibility(mgr);
    }
    break;
  default:
    break;
  }
}

CBodyControllerMP1* CPatternedMP1::BodyCtrl() const { return mBodyController.get(); }

void CPatternedMP1::SetFunctorsActive(CStateManager&, bool) {}

void CPatternedMP1::UpdateRadarVisibility(CStateManager& mgr) {
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area =
      GetOwnerGOC()->EntityGOC()->GetArea()->GameLogicMP1();
  if (area.get() == nullptr) {
    return;
  }
  if (GetMaterialList().HasMaterial(kMT_ExcludeFromRadar) && area->GetOcclusionTime() <= 0.f) {
    RemoveMaterial(kMT_ExcludeFromRadar, mgr);
  } else if (!GetMaterialList().HasMaterial(kMT_ExcludeFromRadar) &&
             area->GetOcclusionTime() >= 5.f) {
    AddMaterial(kMT_ExcludeFromRadar, mgr);
  }
}

void CPatternedMP1::SetDestPos(const CVector3f& pos) { mDestPos = pos; }

CVector3f CPatternedMP1::GetGunEyePos() const {
  const CVector3f pos = GetTranslation();
  const CAABox& box = GetBaseBoundingBox();
  return CVector3f(pos.GetX(),
                   pos.GetY() + (box.GetMaxPoint().GetY() - box.GetMinPoint().GetY()) * 0.6f,
                   pos.GetZ());
}

bool CPatternedMP1::ApplyBoneTracking() const {
  if (mAlive) {
    return mKnockBackMgr.GetFlinchRemTime() <= 0.f;
  }
  return false;
}

const CColor4f& CPatternedMP1::GetDefaultDamageColor() const { return gpTweakGuiColors->x898_; }

const CColor4f& CPatternedMP1::GetDefaultHitsWithoutDamageColor() const {
  return gpTweakGuiColors->x8a8_;
}

float CPatternedMP1::GetAnimationDistance(const CPASAnimParmData& parms) const {
  const rstl::pair< float, int > best = GetAnimationData()->FindBestPASAnimation(parms, -1);
  if (best.first > __FLT_EPSILON__) {
    const float velocity = GetAnimationData()->GetAverageVelocity(best.second);
    return velocity * GetAnimationData()->GetAnimationDuration(best.second);
  }
  return 1.f;
}

void CPatternedMP1::SetupPlayerCollision(CStateManager& mgr, bool collide) {
  CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
  CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
  if (collide) {
    include.Add(kMT_Player);
    exclude.Remove(kMT_Player);
  } else {
    include.Remove(kMT_Player);
    exclude.Add(kMT_Player);
  }
  SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
}

CScriptCoverPointMP1* CPatternedMP1::GetCoverPoint(CStateManager& mgr, TUniqueId id) const {
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return TCastToPtr< CScriptCoverPointMP1 >(GameLogicMP1(mgr).ObjectById(id));
}

void CPatternedMP1::ReleaseCoverPoint(CStateManager& mgr, TUniqueId& id) const {
  if (CScriptCoverPointMP1* point = GetCoverPoint(mgr, id)) {
    point->SetInUse(false);
    id = kInvalidUniqueId;
  }
}

void CPatternedMP1::SetCoverPoint(CScriptCoverPointMP1* point, TUniqueId& id) const {
  point->SetInUse(true);
  id = point->GetUniqueId();
}

void CPatternedMP1::TryCommand(CStateManager& mgr, int state, FTryCommand command, int arg) {
  if (GetBodyCtrl()->GetCurrentStateId() == state) {
    mAnimState = kAS_Repeat;
  } else if (mAnimState == kAS_Ready) {
    (this->*command)(mgr, arg);
  } else {
    mAnimState = kAS_Over;
  }
}

void CPatternedMP1::TryProjectileAttack(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCProjectileAttackCmdMP1(pas::ESeverity(arg), mDestPos, false));
}

void CPatternedMP1::TryMeleeAttack(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::ESeverity(arg)));
}

void CPatternedMP1::TryMeleeAttackAlign(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::ESeverity(arg), mDestPos));
}

void CPatternedMP1::TryStep(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::EStepDirection(arg), pas::kStep_Normal));
}

void CPatternedMP1::TryDodge(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::EStepDirection(arg), pas::kStep_Dodge));
}

void CPatternedMP1::TryCombatStep(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCStepCmdMP1(pas::EStepDirection(arg), pas::kStep_BreakDodge));
}

void CPatternedMP1::TryGenerate(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCGenerateCmdMP1(pas::EGenerateType(arg), CVector3f::skZeroVector));
}

void CPatternedMP1::TryGenerateActivate(CStateManager&, int) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::EGenerateType(0), mDestPos, true));
}

void CPatternedMP1::TryJump(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCJumpCmdMP1(mDestPos, pas::EJumpType(arg)));
}

void CPatternedMP1::TrySlide(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCSlideCmdMP1(pas::ESlideType(arg), mDestPos - GetTranslation()));
}

void CPatternedMP1::TryTaunt(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCTauntCmdMP1(pas::ETauntType(arg)));
}

void CPatternedMP1::TryFlinch(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::ESeverity(arg)));
}

void CPatternedMP1::TryHurl(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCHurledCmdMP1(mDestPos - GetTranslation(), CVector3f::skZeroVector, arg == 0));
}

void CPatternedMP1::TryGetUp(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::EGetupType(arg)));
}

void CPatternedMP1::TryTurn(CStateManager&, int) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
      CVector3f::skZeroVector, (mDestPos - GetTranslation()).AsNormalized(), 1.f));
}

void CPatternedMP1::TryLoopedReaction(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopReactionCmdMP1(pas::EReactionType(arg)));
}

void CPatternedMP1::TryLoopedHitReaction(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(CBCLoopHitReactionCmdMP1(pas::EReactionType(arg)));
}

void CPatternedMP1::TryKnockBack(CStateManager&, int arg) {
  BodyCtrl()->CommandMgr().DeliverCmd(
      CBCKnockBackCmdMP1(GetTransform().GetColumn(2), pas::ESeverity(arg)));
}

void CPatternedMP1::Death(CStateManager& mgr, const CVector3f& direction,
                          EScriptObjectState state) {
  if (!mAlive) {
    return;
  }
  mCollisionManager.Deactivate(mgr, CPatternedCollisionManagerMP1::kAllSets);
  if (!GetBodyCtrl()->IsOnFire()) {
    mLostMassiveFrozenHP = mLastHP - HealthInfo(mgr)->GetHP() >= mFrozenXDamageThreshold;
    if (mLostMassiveFrozenHP && mIceXDamageParticles.valid() &&
        GetBodyCtrl()->GetPercentageFrozen() > skPercentFrozenForIceXDamage) {
      mPendingMassiveFrozenDeath = true;
    } else if (mLastHP - HealthInfo(mgr)->GetHP() >= mXDamageThreshold) {
      mPendingMassiveDeath = true;
    }
  }
  mAlive = false;
  if (mPendingMassiveDeath || mPendingMassiveFrozenDeath) {
    if (mLookAtDeathDir && mXDamageDelay <= 0.f &&
        (direction.GetX() != 0.f || direction.GetY() != 0.f || direction.GetZ() != 0.f)) {
      CVector3f from = GetTranslation();
      if (mXDamageParticlesLocator.IsValid()) {
        from = GetLctrTransform(mXDamageParticlesLocator).GetColumn(3);
      }
      const CTransform4f look =
          CTransform4f::LookAt(from, from - direction, CVector3f::skUpVector, 1.9073486e-06f);
      mDeathLookAt = look * CTransform4f::RotateX(CRelAngle::FromRadians(-0.7853982f));
    }
  } else {
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Dead"));
    RemoveMaterial(kMT_GroundCollider, mgr);
    mVerticalMovement = false;
  }
  if (GetBodyCtrl()->HasBodyState(pas::kAS_Hurled) &&
      GetBodyCtrl()->GetBodyType() == CBodyStateInfoMP1::kBT_Flyer) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCHurledCmdMP1(-direction, CVector3f::skZeroVector));
  } else if (GetBodyCtrl()->HasBodyState(pas::kAS_Fall)) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockDownCmdMP1(-direction, pas::kS_One));
  }
  if (state != kSS_Any) {
    SendScriptMsgs(state, mgr, kSM_None);
  }
}

CTransform4f CPatternedMP1::GetLctrTransform(const CSegId& id) const {
  const CTransform4f xf = GetModelData()->GetAnimationData()->GetLocatorTransform(id);
  const CVector3f pos =
      CVector3f::ByElementMultiply(xf.GetColumn(3), GetModelData()->GetScale());
  return GetTransform() * CTransform4f(xf.BuildMatrix3f(), pos);
}

void CPatternedMP1::CreateXDamageParticles(CStateManager& mgr) {
  const rstl::optional_object< TCachedToken< CGenDescription > >& gib = GetGibParticles();
  if (gib.valid() || mXDamageElectric.valid()) {
    CTransform4f xf = GetXDamageParticlesTransform();
    xf.SetTranslation(xf * CVector3f::ByElementMultiply(GetModelData()->GetScale(),
                                                        mXDamageParticlesScale));
    if (gib.valid()) {
      const uint flags = uint(mThawed) ^ 0x21;
      CExplosionMP1GOC::CreateExplosionGameObject(
          mgr, TLockedToken< CGenDescription >(*gib), *GetOwnerGOC()->EntityGOC()->GetArea(),
          rstl::string_l(""), xf, flags, CVector3f(1.f, 1.f, 1.f), skWhite);
    }
    if (mXDamageElectric.valid()) {
      CExplosionMP1GOC::CreateExplosionGameObject(
          mgr, TLockedToken< CElectricDescription >(*mXDamageElectric),
          *GetOwnerGOC()->EntityGOC()->GetArea(), rstl::string_l(""), xf, 0,
          CVector3f(1.f, 1.f, 1.f), skWhite);
    }
  }
}

CTransform4f CPatternedMP1::GetXDamageParticlesTransform() const {
  if (mDeathLookAt.valid()) {
    return *mDeathLookAt;
  }
  if (mXDamageParticlesLocator.IsValid()) {
    return GetLctrTransform(mXDamageParticlesLocator);
  }
  return GetTransform();
}

void CPatternedMP1::CreateIceXDamageParticles(CStateManager& mgr) {
  if (mIceXDamageParticles.valid()) {
    CTransform4f xf = GetIceXDamageParticlesTransform();
    xf.SetTranslation(xf * CVector3f::ByElementMultiply(GetModelData()->GetScale(),
                                                        mIceXDamageParticlesScale));
    if (mIceXDamageParticles.valid()) {
      CExplosionMP1GOC::CreateExplosionGameObject(
          mgr, TLockedToken< CGenDescription >(*mIceXDamageParticles),
          *GetOwnerGOC()->EntityGOC()->GetArea(), rstl::string_l(""), xf, 1,
          CVector3f(1.f, 1.f, 1.f), skWhite);
    }
  }
}

void CPatternedMP1::MassiveDeath(CStateManager& mgr, EPlaySound playSound) {
  if (playSound == kPS_Yes) {
    NMP1AudioUtils::CSfxManager::AddEmitter(mDeathSfx, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                            CVector3f::skZeroVector, true, false, 0x7f, 0);
  }
  if (!mBurning) {
    SendScriptMsgs(kSS_MassiveDeath, mgr, kSM_None);
    CreateXDamageParticles(mgr);
  }
  DeathDelete(mgr);
  mPendingMassiveDeath = false;
  mPendingMassiveFrozenDeath = false;
}

void CPatternedMP1::DeathDelete(CStateManager& mgr) {
  SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  mAlive = false;
  if (GetBodyCtrl()->IsElectrocuting()) {
    mPendingShockDamage = 0.f;
    BodyCtrl()->DouseElectrocuting();
    GameLogicMP1(mgr).GetActorModelParticles()->StopElectric(*this);
  }
  GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
}

bool CPatternedMP1::ShouldDeleteOnMassiveFrozenDeath() const { return true; }

void CPatternedMP1::MassiveFrozenDeath(CStateManager& mgr) {
  if (mIceShatterSfx == CObjectId::Invalid()) {
    mIceShatterSfx = mDeathSfx;
  }
  NMP1AudioUtils::CSfxManager::AddEmitter(mIceShatterSfx, *GetOwnerGOC(),
                                          GetAudioEmitterTransform(), CVector3f::skZeroVector, true,
                                          false, 0x7f, 0);
  SendScriptMsgs(kSS_MassiveFrozenDeath, mgr, kSM_None);
  CreateIceXDamageParticles(mgr);
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  if ((playerPos - GetTranslation()).Magnitude() < 40.f) {
    CCameraManagerMP1* cameras = GameLogicMP1(mgr).GetCameraManager();
    cameras->AddCameraShaker(
        mgr, CCameraShakeDataMP1::HardHorizShakeDistance(0.25f, 0.3f, 40.f, GetTranslation()), true,
        true);
  }
  if (ShouldDeleteOnMassiveFrozenDeath()) {
    DeathDelete(mgr);
  }
  mPendingMassiveDeath = false;
  mPendingMassiveFrozenDeath = false;
}

void CPatternedMP1::KnockBack(const CVector3f& backVec, CStateManager& mgr,
                              const CDamageInfoMP1& info, float magnitude, bool direct, bool) {
  const CHealthInfoMP1* health = HealthInfo(mgr);
  if (mPhazingOut || mBurning || health == nullptr) {
    return;
  }
  mKnockBackMgr.ApplyKnockBack(backVec, mgr, *this, info, magnitude, direct);
  if (GetBodyCtrl()->IsFrozen() && mKnockBackMgr.GetActiveParms().mIntoFreezeDur >= 0.f) {
    BodyCtrl()->BeginUnFreeze();
  }
  switch (mKnockBackMgr.GetActiveParms().mFollowUp) {
  case CKnockBackMgrMP1::kFU_Freeze:
    Freeze(mgr, CVector3f::skZeroVector,
           CUnitVector3f(GetTransform().TransposeRotate(Get_x1c4())),
           mKnockBackMgr.GetActiveParms().mFollowUpDuration);
    break;
  case CKnockBackMgrMP1::kFU_Shock:
    Shock(mgr, mKnockBackMgr.GetActiveParms().mFollowUpDuration, -1.f);
    break;
  case CKnockBackMgrMP1::kFU_Burn:
    Burn(mgr, mKnockBackMgr.GetActiveParms().mFollowUpDuration, 0.25f);
    break;
  case CKnockBackMgrMP1::kFU_PhazeOut:
    PhazeOut(mgr);
    break;
  case CKnockBackMgrMP1::kFU_Death:
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    break;
  case CKnockBackMgrMP1::kFU_ExplodeDeath:
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    if (GetGibParticles().valid() || mXDamageElectric.valid()) {
      MassiveDeath(mgr, kPS_Yes);
    } else if (GetBodyCtrl()->IsFrozen()) {
      BodyCtrl()->BeginUnFreeze();
    }
    break;
  case CKnockBackMgrMP1::kFU_IceDeath:
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    if (mIceXDamageParticles.valid()) {
      MassiveFrozenDeath(mgr);
    } else if (GetBodyCtrl()->IsFrozen()) {
      BodyCtrl()->BeginUnFreeze();
    }
    break;
  case CKnockBackMgrMP1::kFU_LaggedBurnDeath:
    mAshType = info.GetWeaponMode().GetType() == kWT_PowerBomb;
    mLaggedBurnDeath = true;
    // and on
  case CKnockBackMgrMP1::kFU_BurnDeath: {
    Burn(mgr, mKnockBackMgr.GetActiveParms().mFollowUpDuration, -1.f);
    Death(mgr, CVector3f::skZeroVector, kSS_DeathRattle);
    mBurnThinkRateTimer = skBurnOutTime;
    mPendingMassiveDeath = false;
    mPendingMassiveFrozenDeath = false;
    mDrawParticles = false;
    mFadeToDeath = true;
    mBurning = true;
    BodyCtrl()->DouseFlames();
    CActorModelParticlesMP1* particles = GameLogicMP1(mgr).GetActorModelParticles();
    particles->StopFire(*this);
    particles->LockAshy(*this);
    if (!mLaggedBurnDeath) {
      particles->DoFirePop(*this);
      particles->StartAsh(*this);
    }
    break;
  }
  default:
    break;
  }
}

void CPatternedMP1::Freeze(CStateManager& mgr, const CVector3f&, CUnitVector3f dir,
                           float frozenDur) {
  const int frame = mgr.GetFrameCount();
  if (mLastFreezeFrame == frame) {
    return;
  }
  if (mLostMassiveFrozenHP) {
    mDieIf80PercFrozen = true;
  }
  if (!GetBodyCtrl()->IsFrozen()) {
    if (GetBodyCtrl()->IsElectrocuting() || GetBodyCtrl()->IsOnFire()) {
      return;
    }
    BodyCtrl()->Freeze(mgr, mIntoFreezeDur, frozenDur, mOutOfFreezeDur);
    mIceDirection = dir;
    mIceStartTime = mgr.GameData()->GetRenderTime();
  } else {
    BodyCtrl()->Freeze(mgr, mKnockBackMgr.GetActiveParms().mIntoFreezeDur, frozenDur,
                       mOutOfFreezeDur);
    GameLogicMP1(mgr).GetActorModelParticles()->DoIcePop(*this);
  }
  mLastFreezeFrame = frame;
  const CMetroidMP1* metroid =
      TCastToConstPtr< CMetroidMP1 >(GameLogicMP1(mgr).GetObjectById(GetUniqueId()));
  const CObjectId sound =
      mKnockBackMgr.GetCreatureSize() != CKnockBackMgrMP1::kCS_Small && metroid != nullptr
          ? NMP1AudioSounds::SFXsam_a_icefreez_00_oneshot
          : NMP1AudioSounds::SFXsam_a_icefreez_01_oneshot;
  NMP1AudioUtils::CSfxManager::AddEmitter(sound, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                          CVector3f::skZeroVector, true, false, 0x7f, 0);
}

void CPatternedMP1::UpdateAlphaDelta(CStateManager& mgr, float dt) {
  if (mAlphaDelta == 0.f) {
    return;
  }
  float alpha = mAlphaDelta * dt + mColor.GetAlpha();
  if (alpha > 1.f) {
    mAlphaDelta = 0.f;
    alpha = 1.f;
  } else if (alpha < 0.f) {
    mAlphaDelta = 0.f;
    alpha = 0.f;
    if (mFadeToDeath) {
      DeathDelete(mgr);
    }
  }
  mColor = CColor4f(mColor.GetRed(), mColor.GetGreen(), mColor.GetBlue(), alpha);
  AnimationData()->SetModulationColorAllActiveEffects(CColor4f(1.f, 1.f, 1.f, alpha));
}

void CPatternedMP1::UpdateShadow() { Shadow()->SetUserAlpha(mColor.GetAlpha() * mShadowStrength); }

void CPatternedMP1::UpdateHitDamageTime(float dt) {
  if (mBurning || mLaggedBurnDeath || !(mDamageCooldownTimer > 0.f)) {
    return;
  }
  mDamageCooldownTimer = CMath::FastMax(0.f, mDamageCooldownTimer - dt);
  mColor = CColor4f::Lerp(skBlack, mDamageColor,
                          CMath::FastMin(mDamageCooldownTimer / skDamageHitTime, 1.f));
  if (!GetBodyCtrl()->IsFrozen()) {
    SetThermalHeat(mBaseDamageMag + mDamageCooldownTimer);
  }
}

static bool IsNamed(const char* name, const rstl::string& other) {
  ulong length = 0;
  while (name[length] != '\0') {
    ++length;
  }
  if (length != other.size()) {
    return false;
  }
  for (ulong i = 0; i < length; ++i) {
    if (other.data()[i] != name[i]) {
      return false;
    }
  }
  return true;
}

void CPatternedMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mUpdateThermalFrozenState) {
    SetPatternedHot(GetBodyCtrl()->GetPercentageFrozen() == 0.f);
  }
  if (mDieIf80PercFrozen &&
      GetBodyCtrl()->GetPercentageFrozen() > skPercentFrozenForIceXDamage) {
    mPendingMassiveFrozenDeath = true;
  }
  if (!mAlive) {
    if ((mPendingMassiveDeath || mPendingMassiveFrozenDeath) && mXDamageDelay <= 0.f) {
      const bool frozen = mPendingMassiveFrozenDeath;
      SendScriptMsgs(kSS_AboutToMassivelyDie, mgr, kSM_None);
      if (frozen) {
        MassiveFrozenDeath(mgr);
      } else {
        MassiveDeath(mgr, kPS_Yes);
      }
      return;
    }
    mXDamageDelay -= dt;
    if (mStateControlledMassiveDeath && mStateMachineState.GetName() != nullptr &&
        IsNamed(mStateMachineState.GetName(), rstl::string_l("Dead")) &&
        mStateMachineState.GetTime() > 15.f) {
      MassiveDeath(mgr, kPS_Yes);
    }
  }
  UpdateAlphaDelta(mgr, dt);
  UpdateShadow();
  if (mUpdateRadarVisibility) {
    UpdateRadarVisibility(mgr);
  }
  mLastHP = HealthInfo(mgr)->GetHP();
  if (mStateMachineState.GetActorState() == nullptr) {
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Start"));
  }
  const CVector3f diff = mLatestPredictedTranslation - GetTranslation();
  if (CVector3f(diff.GetX(), mVerticalMovement ? diff.GetY() : 0.f, diff.GetZ()).MagSquared() >
      dt * 0.1f) {
    mPredictedLeashTime += dt;
  } else {
    mPredictedLeashTime = 0.f;
  }
  if (mKnockBackMgr.GetEnableShock()) {
    if (!mNextPendingShock && mPendingShock) {
      Shock(mgr, Area()->Random().RangeF(0.f, 0.5f) + 0.5f, 0.2f);
    }
    mPendingShock = mNextPendingShock;
    mNextPendingShock = false;
    if (GetBodyCtrl()->IsElectrocuting()) {
      logic.GetActorModelParticles()->StartElectric(*this);
      if (mPendingShockDamage > 0.f && mAlive) {
        const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Wave), mPendingShockDamage, 0.f, 0.f,
                                  CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
        logic.ApplyDamage(mgr, kInvalidUniqueId, GetUniqueId(), kInvalidUniqueId,
                          info.MakeScaledForTime(dt),
                          NStateManagerLogicDefaults::default_damage_filter(),
                          NStateManagerLogicDefaults::default_knockback_dir(),
                          rstl::optional_object< CVector3f >(), true);
      }
    } else if (mPendingShockDamage != 0.f) {
      mPendingShockDamage = 0.f;
      BodyCtrl()->DouseElectrocuting();
      logic.GetActorModelParticles()->StopElectric(*this);
    }
  }
  if (GetBodyCtrl()->IsOnFire()) {
    if (mAlive) {
      logic.GetActorModelParticles()->LightDudeOnFire(*this);
      const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Plasma), mPendingFireDamage, 0.f, 0.f,
                                CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
      logic.ApplyDamage(mgr, kInvalidUniqueId, GetUniqueId(), kInvalidUniqueId,
                        info.MakeScaledForTime(dt),
                        NStateManagerLogicDefaults::default_damage_filter(),
                        NStateManagerLogicDefaults::default_knockback_dir(),
                        rstl::optional_object< CVector3f >(), true);
    }
  } else {
    if (mPendingFireDamage > 0.f) {
      mPendingFireDamage = 0.f;
    }
    if (GetBodyCtrl()->IsFrozen()) {
      logic.GetActorModelParticles()->StopFire(*this);
    }
  }
  if (mPhazingOut || mBurning) {
    mAlphaDelta = -0.33333334f;
  }
  if (mPendingDeath) {
    mPendingDeath = false;
    Death(mgr, GetTransform().GetColumn(2), kSS_DeathRattle);
  }
  const float scaledDt = mAlive ? dt : GetDeathTimeScale() * dt;
  BodyCtrl()->Update(scaledDt, mgr);
  BodyCtrl()->MultiplyPlaybackRate(mSpeed);
  mAnimDeltas = UpdateAnimation(scaledDt, mgr, !GetBodyCtrl()->IsFrozen());
  if (mEnableStateMachine && GetBodyCtrl()->GetPercentageFrozen() < 1.f) {
    mStateMachineState.Update(mgr, *this, scaledDt);
  }
  ThinkAboutMove(mgr, dt);
  mKnockBackMgr.Update(scaledDt, mgr, *this);
  const CMotionStateMP1 motion = PredictMotion(mgr, scaledDt);
  mLatestPredictedTranslation = GetTranslation() + motion.GetTranslation();
  mSolidCollision = false;
  if (mCurDamageRemTime > 0.f) {
    mCurDamageRemTime -= dt;
  }
  if (mBurning && mBurnThinkRateTimer > dt) {
    mBurnThinkRateTimer -= dt;
  }
  SetThermalHeat(mBaseDamageMag);
  UpdateHitDamageTime(dt);
  if (!GetBodyCtrl()->IsFrozen()) {
    if (mLatestLeashPosition == CVector3f::skZeroVector) {
      mLatestLeashPosition = GetTranslation();
    }
    if (mPlayerLeashRadius != 0.f) {
      const CVector3f pos = GetTranslation();
      if ((pos - logic.GetPlayer()->GetTranslation()).MagSquared() >
          mPlayerLeashRadius * mPlayerLeashRadius) {
        mCurPlayerLeashTime += dt;
      } else {
        mCurPlayerLeashTime = 0.f;
      }
    } else {
      mCurPlayerLeashTime = 0.f;
    }
    UnpauseLoopedSounds();
  } else {
    PauseLoopedSounds();
  }
  if (mWaypointPauseRemTime > 0.f) {
    mWaypointPauseRemTime -= dt;
  }
  if (ShouldUpdateAi(mgr)) {
    mCollisionManager.Update(mgr, dt);
  }
}

void CPatternedMP1::SetPatternedHot(bool hot) {
  mThawed = hot;
  if (!mKeepThermalVisorState) {
    SetThermalFlags(hot ? kTF_Hot : kTF_Cold);
  }
}

float CPatternedMP1::GetDeathTimeScale() const {
  return CMath::FastMax(skMinDeathTimeScale,
                        mBurning ? mBurnThinkRateTimer / skBurnOutTime : 1.f);
}

void CPatternedMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (mAlive) {
    if (const CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(other)) {
      if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        mHitByPlayerProjectile = true;
      }
    }
  }
}

void CPatternedMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                                 CStateManager& mgr) {
  if (mCurDamageRemTime <= 0.f) {
    if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      const bool onHead = player->GetTimeSinceJump() < 5.f && list.GetCount() != 0 &&
                          list.GetItem(0).GetNormalLeft().GetY() > 0.707f;
      if (onHead || mAlive) {
        CDamageInfoMP1 damage = GetContactDamage();
        if (!mAlive || GetBodyCtrl()->IsFrozen()) {
          damage.SetDamage(0.f);
        }
        if (onHead) {
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                        damage, CMaterialFilterMP1::skPassEverything,
                                        GetContactKnockBackDir(mgr, *player, true),
                                        rstl::optional_object< CVector3f >(), true);
          player->SetTimeSinceJump(1000.f);
        } else if (mAlive && !GetBodyCtrl()->IsFrozen()) {
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                        damage, NStateManagerLogicDefaults::default_damage_filter(),
                                        GetContactKnockBackDir(mgr, *player, false),
                                        rstl::optional_object< CVector3f >(), true);
        }
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
  }
  static const CMaterialListMP1 solidMaterials(kMT_Solid, kMT_Ceiling, kMT_Wall, kMT_Floor,
                                               kMT_Character);
  for (int i = 0; i < list.GetCount(); ++i) {
    const CCollisionInfoMP1& info = list.GetItem(i);
    if (!info.GetMaterialLeft().SharesMaterials(solidMaterials)) {
      continue;
    }
    if (info.GetMaterialLeft().HasMaterial(kMT_Floor)) {
      if (!mIsFlyer) {
        continue;
      }
    } else if ((mMoveVec.GetX() != 0.f || mMoveVec.GetY() != 0.f || mMoveVec.GetZ() != 0.f) &&
               CVector3f::Dot(mMoveVec, info.GetNormalLeft()) >= 0.f) {
      continue;
    }
    mSolidCollision = true;
    return;
  }
  CPhysicsActorMP1::CollidedWith(id, list, mgr);
}

CVector3f CPatternedMP1::GetContactKnockBackDir(const CStateManager& mgr, const CPlayerMP1& player,
                                                bool againstVelocity) const {
  if (againstVelocity) {
    return -player.GetVelocityWR(mgr);
  }
  return NStateManagerLogicDefaults::default_knockback_dir();
}

void CPatternedMP1::ThinkAboutMove(CStateManager& mgr, float dt) {
  bool move = true;
  if (!mVerticalMovement && !mOnGround) {
    move = false;
    mMoveVec = CVector3f::skZeroVector;
  } else if (mCurPattern < mPatterns.size()) {
    const CVector3f forward = GetTransform().GetColumn(2);
    CVector3f face = mFaceVec;
    if (face.MagSquared() > 0.1f) {
      face.Normalize();
    }
    const float faceDot = CVector3f::Dot(forward, face);
    switch (mMoveState) {
    case kMS_Zero:
      if (!mSolidCollision) {
        break;
      }
      // and on
    case kMS_One:
      move = faceDot > 0.85f;
      mMoveState = move ? kMS_Two : kMS_One;
      break;
    case kMS_Two:
      mMoveState = kMS_Three;
      // and on
    case kMS_Three:
      if (!mSolidCollision) {
        mMoveState = kMS_Zero;
      } else if (faceDot > 0.9f) {
        mMoveState = kMS_Four;
      }
      break;
    case kMS_Four:
      mMoveState = kMS_Zero;
      mInPosition = true;
      move = false;
      break;
    default:
      break;
    }
  }
  if (!mDisableMove && move &&
      GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->ApplyAnimationDeltas() &&
      !close_enough(mDestPos - GetTranslation(), CVector3f::skZeroVector, 1e-4f)) {
    const CVector3f delta =
        CVector3f::ByElementMultiply(GetModelData()->GetScale(), mAnimDeltas.mPosDelta);
    MoveToOR(mgr, CVector3f::ByElementMultiply(delta, mMoveScale), dt);
  }
  RotateToOR(mgr, mAnimDeltas.mRotDelta, dt);
}

void CPatternedMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                    EUserEventType type, float dt) {
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f xf = GetLctrTransform(node);
    const CVector3f aim = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    if (CVector3f::Dot(xf.GetColumn(2), (aim - xf.GetColumn(3)).AsNormalized()) > 0.f) {
      LaunchProjectile(
          CTransform4f::LookAt(xf.GetColumn(3), aim, CVector3f::skUpVector, 1.9073486e-06f), mgr, 1,
          0, false, rstl::optional_object< TLockedToken< CGenDescription > >(),
          CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false);
    } else {
      LaunchProjectile(xf, mgr, 1, 0, false,
                       rstl::optional_object< TLockedToken< CGenDescription > >(),
                       CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false);
    }
    break;
  }
  case kUE_Delete:
    if (!mAlive) {
      if (!mFadeToDeath) {
        mAlphaDelta = -0.33333334f;
        mFadeToDeath = true;
      }
      RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
      AddMaterial(kMT_ProjectilePassthrough, mgr);
    } else {
      DeathDelete(mgr);
    }
    break;
  case kUE_DamageOn: {
    const CVector3f scale = GetModelData()->GetScale();
    const CTransform4f locator = GetLocatorTransform(node.GetLocator());
    const CVector3f pos =
        GetTransform() * CVector3f::ByElementMultiply(scale, locator.GetColumn(3));
    // The axes were converted without the box: its x is the wrong way round.
    const CVector3f margin(-scale.GetX(), scale.GetY() * 0.5f, scale.GetZ());
    if (CAABox(pos - margin, margin + pos)
            .DoBoundsOverlap(GameLogicMP1(mgr).GetPlayer()->GetBoundingBox())) {
      const TUniqueId player = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
      GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player, GetUniqueId(), GetContactDamage(),
                                    NStateManagerLogicDefaults::default_damage_filter(),
                                    NStateManagerLogicDefaults::default_knockback_dir(),
                                    rstl::optional_object< CVector3f >(), true);
    }
    break;
  }
  case kUE_BreakLockOn:
    RemoveMaterial(kMT_Character, kMT_Target, kMT_Orbit, mgr);
    break;
  case kUE_BecomeShootThrough:
    AddMaterial(kMT_ProjectilePassthrough, mgr);
    break;
  case kUE_RemoveCollision:
    RemoveMaterial(kMT_Solid, mgr);
    break;
  default:
    break;
  }
  CActorMP1::DoUserAnimEvent(mgr, node, type, dt);
}

CTransform4f CPatternedMP1::GetLctrTransform(const CInt32POINodeMP1& node) const {
  return GetTransform() * GetScaledLocatorTransform(node.GetLocator());
}

CEnergyProjectileMP1* CPatternedMP1::LaunchProjectile(
    const CTransform4f& xf, CStateManager& mgr, int maxAllowed, uint attributes, bool playerHoming,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    CObjectId visorSfx, bool sendCollideMsg, const CVector3f& scale, bool b) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TCachedToken< CWeaponDescription >& token = ProjectileInfo()->Token();
  if (!token.IsAvailable()) {
    return nullptr;
  }
  token.GetCached();
  if (!logic.CanCreateProjectile(GetUniqueId(), kWT_AI, maxAllowed)) {
    return nullptr;
  }
  const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
      true, mgr, ProjectileInfo()->Token(), kWT_AI, xf, kMT_Character,
      ProjectileInfo()->GetDamage(), GetUniqueId(), GetAreaId(),
      playerHoming ? logic.GetPlayer()->GetUniqueId() : kInvalidUniqueId, attributes, false, scale,
      visorParticle, rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
      visorSfx, sendCollideMsg, 1.f);
  CEnergyProjectileMP1* projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id));
  projectile->Set_x3f8_6(b);
  return projectile;
}

void CPatternedMP1::Burn(CStateManager& mgr, float duration, float damage) {
  switch (GetDamageVulnerability()->GetVulnerability(CWeaponModeMP1(kWT_Plasma),
                                                     CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Weak:
    BodyCtrl()->SetOnFire(mgr, duration * 1.5f);
    mPendingFireDamage = damage * 1.5f;
    break;
  case kVN_Normal:
    BodyCtrl()->SetOnFire(mgr, duration);
    mPendingFireDamage = damage;
    break;
  default:
    break;
  }
}

void CPatternedMP1::Shock(CStateManager& mgr, float duration, float damage) {
  switch (GetDamageVulnerability()->GetVulnerability(CWeaponModeMP1(kWT_Wave),
                                                     CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Weak:
    BodyCtrl()->SetElectrocuting(mgr, duration * 1.5f);
    mPendingShockDamage = damage * 1.5f;
    break;
  case kVN_Normal:
    BodyCtrl()->SetElectrocuting(mgr, duration);
    mPendingShockDamage = damage;
    break;
  default:
    break;
  }
}

void CPatternedMP1::PhazeOut(CStateManager& mgr) {
  if (!mFadeToDeath) {
    mFadeToDeath = true;
    SendScriptMsgs(kSS_DeathRattle, mgr, kSM_None);
  }
  mPhazingOut = true;
  BodyCtrl()->SetPlaybackRate(0.f);
  AnimationData()->Particle_SetUpdatesEnabled(false);
}

CDamageInfoMP1 CPatternedMP1::GetContactDamage() const { return mContactDamage; }

CTransform4f CPatternedMP1::GetLctrTransform(const rstl::string& name) const {
  return GetTransform() * GetScaledLocatorTransform(name);
}

CVector3f CPatternedMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  CVector3f offset = CVector3f::skZeroVector;
  if (dt > 0.f) {
    offset = PredictMotion(mgr, dt).GetTranslation();
  }
  const CAnimDataMP1* anim = GetModelData()->GetAnimationData();
  const CSegId target = anim->GetLocatorSegId(rstl::string_l("lockon_target_LCTR"));
  if (!target.IsValid()) {
    return offset + GetBoundingBox().GetCenterPoint();
  }
  const CVector3f pos = CVector3f::ByElementMultiply(anim->GetLocatorTransform(target).GetColumn(3),
                                                     GetModelData()->GetScale());
  if (GetTouchBounds().valid()) {
    const rstl::optional_object< CAABox > bounds = GetTouchBounds();
    return offset + bounds->ClampToBox(GetTransform() * pos);
  }
  const CAABox& base = GetBaseBoundingBox();
  const CVector3f min = base.GetMinPoint() + GetPrimitiveOffset();
  const CVector3f max = base.GetMaxPoint() + GetPrimitiveOffset();
  const CTransform4f& xf = GetTransform();
  return offset + xf * CAABox(min, max).ClampToBox(pos);
}

CVector3f CPatternedMP1::GetOrbitPosition(const CStateManager& mgr) const {
  return GetAimPosition(mgr, 0.f);
}

// The game's choice where one is not a number.
static inline float Max(float a, float b) { return b < a ? a : b; }

void CPatternedMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  float red = mColor.GetRed();
  float green = mColor.GetGreen();
  float blue = mColor.GetBlue();
  const uchar alpha = GetModelAlphau8(mgr);
  if (alpha != 255) {
    if (__builtin_fabsf(red) < 1e-5f && __builtin_fabsf(green) < 1e-5f && __builtin_fabsf(blue) < 1e-5f) {
      red = green = blue = 1.f;
    }
    if (mLaggedBurnDeath && alpha > 127 && mAshType == 1) {
      const CColor4f color = CColor4i(skDisintegrateColor.GetRed(), skDisintegrateColor.GetGreen(),
                                      skDisintegrateColor.GetBlue(), uchar(255))
                                 .AsColor4f();
      const CColor4f opaque(color.GetRed(), color.GetGreen(), color.GetBlue(), 1.f);
      if (x491_1_) {
        SetModelFlags(CModelFlagsMPT::ColorAdd(opaque).WithOtherFlags(
            CModelFlagsMPT::TFlags(1 << kMF_Unknown14)));
      } else {
        SetModelFlags(CModelFlagsMPT::ColorAdd(opaque));
      }
    } else if (mBurning) {
      SetModelFlags(CModelFlagsMPT::AlphaBlended(
          CColor4i(uchar(0), uchar(0), uchar(0), uchar(255)).AsColor4f()));
    } else {
      SetModelFlags(CModelFlagsMPT::AlphaBlended(CColor4f(red, green, blue, float(alpha) / 255.f))
                  .SetWriteZBufferBeforeRender(true, false));
    }
  } else if (Max(red, Max(green, blue)) > 0.f) {
    const CColor4f opaque(red, green, blue, 1.f);
    if (x491_1_) {
      SetModelFlags(CModelFlagsMPT::ColorAdd(opaque).WithOtherFlags(
          CModelFlagsMPT::TFlags(1 << kMF_Unknown14)));
    } else {
      SetModelFlags(CModelFlagsMPT::ColorAdd(opaque));
    }
  } else {
    SetModelFlags(CModelFlagsMPT::Normal());
  }
  CActorMP1::PreRender(mgr, planes);
}

bool CPatternedMP1::CanRenderUnsorted(const CStateManager& mgr) const {
  return GetAnimationData()->CanRenderUnsorted() && CActorMP1::CanRenderUnsorted(mgr);
}

void CPatternedMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const int thermalFlag = logic.GetThermalFlag();
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetActiveVisor(mgr);
  const bool frozenModel =
      GetBodyCtrl()->IsFrozen() && GetAnimationData()->HasModelType(CAnimDataMP1::kWM_Frozen);
  if (!((thermalFlag == 0 && mThawed) || (thermalFlag == 1 && !mThawed) || thermalFlag == 2)) {
    return;
  }
  if (mBurning) {
    const uchar alpha = GetModelAlphau8(mgr);
    if (alpha > 127 && mLaggedBurnDeath) {
      CActorMP1::Render(mgr);
    } else {
      const CColor4f color = mLaggedBurnDeath            ? skDisintegrateColor.AsColor4f()
                             : logic.GetThermalFlag() == 0 ? skWhite
                                                           : skBlack;
      const float amount = (mLaggedBurnDeath ? 0.0078740157f : 0.0039215689f) * float(alpha);
      GetModelData()->RenderAshy(*GameLogicMP1(mgr).RenderCommandState(), mgr, GetTransform(),
                                 color, amount, Get_x1b8(), x491_2_,
                                 NCustomRender::EAshType(mAshType));
      if (GetPointGeneratorParticles()) {
        logic.GetActorModelParticles()->Render(mgr, *this);
      }
    }
  } else if (visor == CPlayerStateMP1::kPV_XRay && (mNoXrayModel || frozenModel)) {
    const NModelDataMP1::EWhichModel which =
        frozenModel ? NModelDataMP1::kWM_Frozen : CModelDataMP1::GetRenderingModel(mgr);
    GetModelData()->RenderXRay(*GameLogicMP1(mgr).RenderCommandState(), which, GetTransform(),
                               mColor);
  } else if (!GetBodyCtrl()->IsFrozen() || frozenModel) {
    CActorMP1::Render(mgr);
  }
  if (GetBodyCtrl()->IsFrozen() && !frozenModel && !mBurning) {
    const float time = mgr.GameData()->GetRenderTime() - mIceStartTime;
    GetModelData()->RenderIcy(*GameLogicMP1(mgr).RenderCommandState(), mgr, GetTransform(),
                              mIceDirection, time, GetIceDarkeningFactor());
  }
}

void CPatternedMP1::TrySetupModernPathFindSearch(CStateManager& mgr) {
  if (CPathFindSearchAdapterMP1* search = GetSearchPath()) {
    TrySetupModernPathFindSearch(mgr, *search);
  }
}

void CPatternedMP1::TrySetupModernPathFindSearch(CStateManager& mgr,
                                                 CPathFindSearchAdapterMP1& search) {
  const CPFArea* area = NPathFind::CPFAreaFromGameArea(*GetOwnerGOC()->EntityGOC()->GetArea());
  if (area == nullptr) {
    return;
  }
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  const TUniqueId& owner = GetOwnerGOC()->GetEntityUniqueId();
  const uint flags = CPathFindSearchAdapterMP1::TranslateMP1CreatureFlags(search.GetFlags());
  const float radius = search.GetRadius();
  const float radius2 = search.GetRadius();
  const float height = search.GetHeight();
  CBlock< CPathFindSearch >* block = NEW CBlock< CPathFindSearch >(
      1, areas, owner, flags, CPathFindSearch::TObstructions(), CPathFindSearch::TObstructions(),
      radius, radius2, height, 2.f, 8.f, 0.5f, 3.5f, -3.5f, 5.f, 5.f, 100.f, 10.f,
      1u, kPFB_Unknown0, 0u, CPFRegion::kRP_Unknown0, 0.f, CPFArea::kNG_Unknown0, 0.f);
  const rstl::rc_ptr< CPathFindSearch > modern(block->get_object(), block);
  modern->SetArea(area->GetIndex());
  search.SetModernSearch(modern);
  search.UsePathFindSearchImplementation(CPathFindSearchAdapterMP1::kSI_Modern);
}

EWeaponCollisionResponseTypes
CPatternedMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                        const CVector3f& dir, const CWeaponModeMP1& mode,
                                        int attributes) const {
  if (GetBodyCtrl()->IsFrozen() && mode.GetType() == kWT_Ice) {
    return kWCR_None;
  }
  return CAiMP1::GetCollisionResponseType(mgr, pos, dir, mode, attributes);
}

void CPatternedMP1::PreThink(float dt, CStateManager& mgr) {
  mPreThinkDt = dt;
  CPhysicsActorMP1::PreThink(dt, mgr);
}

void CPatternedMP1::EnableDualRenderMode() {
  mKeepThermalVisorState = true;
  SetThermalFlags(EThermalFlags(kTF_Cold | kTF_Hot));
}

void CPatternedMP1::CollisionActorDamaged(CStateManager&, uchar, CCollisionActorMP1&,
                                          EScriptObjectMessage, TUniqueId, float,
                                          const CDamageInfoMP1&, bool) {}

void CPatternedMP1::CollisionActorCollided(CStateManager&, uchar, CCollisionActorMP1&,
                                           EScriptObjectMessage, TUniqueId) {}

void CPatternedMP1::CollisionActorResistedOrReflectedDamage(CStateManager&, uchar,
                                                            CCollisionActorMP1&,
                                                            EScriptObjectMessage, TUniqueId) {}

void CPatternedMP1::AcceptCollisionActorDamage(CStateManager& mgr, CCollisionActorMP1& actor,
                                               float magnitude, const CDamageInfoMP1& info) const {
  const TUniqueId damager = actor.GetLastTouchedObject();
  GameLogicMP1(mgr).ApplyDamageDirectly(mgr, damager, GetUniqueId(), actor.Get_x480(), info,
                                        magnitude);
}

// The header's small ones.
bool CPatternedMP1::IsFrozen() const { return GetBodyCtrl()->GetPercentageFrozen() > 0.f; }
rstl::optional_object< CAABox > CPatternedMP1::GetTouchBounds() const { return GetBoundingBox(); }
void CPatternedMP1::TakeDamage(const CVector3f&, float) { mDamageCooldownTimer = skDamageHitTime; }
bool CPatternedMP1::ShouldStep() const { return true; }
CTransform4f CPatternedMP1::GetIceXDamageParticlesTransform() const {
  return GetXDamageParticlesTransform();
}
CPathFindSearchAdapterMP1* CPatternedMP1::GetSearchPath() { return nullptr; }
uchar CPatternedMP1::GetModelAlphau8(const CStateManager&) const {
  return uchar(int(mColor.GetAlpha() * 255.f));
}
bool CPatternedMP1::IsOnGround() const { return mOnGround; }
float CPatternedMP1::GetGravityConstant() const { return kGravityAccel; }
CProjectileInfoMP1* CPatternedMP1::ProjectileInfo() { return nullptr; }
const rstl::optional_object< TCachedToken< CGenDescription > >&
CPatternedMP1::GetGibParticles() const {
  return mXDamageParticles;
}

bool CPatternedMP1::Default(CStateManager& mgr, float arg) { return true; }
