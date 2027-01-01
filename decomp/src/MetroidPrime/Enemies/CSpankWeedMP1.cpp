#include "MetroidPrime/Enemies/CSpankWeedMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

const CSpankWeedMP1::SSphereJointInfo CSpankWeedMP1::skSphereJointInfoList[] = {
    {"Arm_4", 1.5f}, {"Arm_6", 1.f},        {"Arm_7", 1.f},  {"Arm_8", 1.f},
    {"Arm_9", 1.f},  {"swoosh_LCTR", 1.5f}, {"Eye", 1.414f},
};

CSpankWeedMP1::CSpankWeedMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                             const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                             const CPatternedInfoMP1& pInfo, float maxDetectionRange,
                             float maxHearingRange, float maxSightRange, float hideTime)
: CPatternedMP1(kPA_SpankWeed, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParms, CKnockBackMgrMP1::kCS_Medium)
, mMaxDetectionRange(maxDetectionRange)
, mDetectionHeightRange(pInfo.GetDetectionHeightRange())
, mMaxHearingRange(maxHearingRange)
, mMaxSightRange(maxSightRange)
, mHideTime(hideTime)
, mCanKnockBack(false)
, x808_(0.f)
, mRetreatOrigin(xf.GetTranslation())
, x818_(kInvalidUniqueId)
, mIsHiding(true)
, mLockonOffset(CVector3f::skZeroVector)
, mLockonTarget(CVector3f::skZeroVector)
, mState(-1)
, mPreviousState(-1)
, mAnimPhase(-1) {
  SetCallTouch(false);
  SetDrawShadow(false);

  const CVector3f modelScale = GetModelData()->GetScale();
  if (!CScale3f(modelScale.GetX(), modelScale.GetY(), modelScale.GetZ()).IsUniform()) {
    const float scale = modelScale.Magnitude() / CMath::SqrtF(3.f);
    ModelData()->SetScale(CVector3f(scale, scale, scale));
  }

  const CSegId targetSegId =
      GetAnimationData()->GetLocatorSegId(rstl::string_l("lockon_target_LCTR"));
  mRootSegId = GetAnimationData()->GetLocatorSegId(rstl::string_l("Skeleton_Root"));

  CVector3f root = CVector3f::skZeroVector;
  if (mRootSegId.IsValid()) {
    const CTransform4f locatorXf = GetAnimationData()->GetLocatorTransform(mRootSegId);
    root = (GetTransform() * (CTransform4f::Scale(GetModelData()->GetScale()) * locatorXf))
               .GetTranslation();
  }
  if (targetSegId.IsValid()) {
    const CTransform4f locatorXf = GetAnimationData()->GetLocatorTransform(targetSegId);
    const CTransform4f scaledXf =
        GetTransform() * (CTransform4f::Scale(GetModelData()->GetScale()) * locatorXf);
    mLockonTarget = scaledXf.GetTranslation();
    mLockonOffset = scaledXf.GetTranslation() - root;
  }

  KnockBackCtrl().EnableKnockBackPhysics(false);
}

void* CSpankWeedMP1::TypesMatch(int type) const {
  if (type == kTI_CSpankWeedMP1) {
    return const_cast< CSpankWeedMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CSpankWeedMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  const bool oldActive = GetActive();
  switch (msg) {
  case kSM_Decrement:
    if (mState != 0 && mState != 4 && mState != 5 && mState != 6) {
      SetWasHit(true);
      mDamageCooldownTimer = mDamageWaitTime;
    }
    break;
  case kSM_Touched:
    if (!GetBodyCtrl()->IsFrozen()) {
      if (const CCollisionActorMP1* colAct =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        if (const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(
                GameLogicMP1(mgr).ObjectById(colAct->GetLastTouchedObject()))) {
          if (mCurDamageRemTime <= 0.f && mState != 4 && mState != 6) {
            GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                          GetContactDamage(),
                                          NStateManagerLogicDefaults::default_damage_filter(),
                                          NStateManagerLogicDefaults::default_knockback_dir(),
                                          rstl::optional_object< CVector3f >(), true);
            mCurDamageRemTime = mDamageWaitTime;
          }
        }
      }
    }
    break;
  case kSM_Registered: {
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(
        CMaterialListMP1(kMT_Player, kMT_Character, kMT_NoStaticCollision, kMT_CollisionActor));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));

    if (!GetBodyCtrl()->GetIsActive()) {
      BodyCtrl()->Activate(mgr);
      const CAABox box = GetBoundingBox();
      const CVector3f half = 0.5f * (box.GetMaxPoint() - box.GetMinPoint());
      SetBoundingBox(mgr, CAABox(-half, half));
    }

    rstl::vector< SJointCollisionDescriptionMP1 > joints;
    joints.reserve(int(sizeof(skSphereJointInfoList) / sizeof(skSphereJointInfoList[0])));
    for (int i = 0; i < int(sizeof(skSphereJointInfoList) / sizeof(skSphereJointInfoList[0]));
         ++i) {
      const SSphereJointInfo& joint = skSphereJointInfoList[i];
      const CSegId id = GetAnimationData()->GetLocatorSegId(rstl::string_l(joint.name));
      if (id.IsValid()) {
        joints.push_back(SJointCollisionDescriptionMP1::SphereCollision(
            id, joint.radius, rstl::string_l(joint.name), 0.001f));
      }
    }
    mCollisionMgr.reset(
        NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
    mCollisionMgr->AddMaterialList(mgr, CMaterialListMP1(kMT_CameraPassthrough, kMT_Immovable));

    if (CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).ObjectById(mCollisionMgr->GetCollisionDescFromIndex(5).mActorId))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
    const SJointCollisionDescriptionMP1& head = mCollisionMgr->GetCollisionDescFromIndex(6);
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(head.mActorId))) {
      x818_ = head.mActorId;
      actor->SetDamageVulnerability(*GetDamageVulnerability());
    }
    break;
  }
  case kSM_Deleted:
    mCollisionMgr->Destroy(mgr);
    x818_ = kInvalidUniqueId;
    break;
  case kSM_Damage:
    // only a hit on its head hurts it, or any while it is frozen
    if (x818_ != kInvalidUniqueId && (x818_ == uid || BodyCtrl()->IsFrozen())) {
      if (const CCollisionActorMP1* colAct =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        const TUniqueId touched = colAct->GetLastTouchedObject();
        if (const CGameProjectileMP1* projectile =
                TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(touched))) {
          bool done = false;
          if (x818_ == uid) {
            CPatternedMP1::AcceptScriptMsg(msg, touched, mgr);
            if (GetWasHit()) {
              mDamageCooldownTimer = mDamageWaitTime;
            }
            done = true;
          }
          KnockBack(projectile->GetTransform().GetColumn(2), mgr,
                    projectile->GetCurrentDamageInfo(),
                    projectile->GetCurrentDamageInfo().GetKnockBackPower(), true, false);
          if (done) {
            goto active;
          }
        }
      }
    }
    break;
  case kSM_SuspendedMove:
    if (mCollisionMgr.get() != nullptr) {
      mCollisionMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
active:
  if (oldActive != GetActive() && mCollisionMgr.get() != nullptr) {
    mCollisionMgr->SetActive(mgr, GetActive());
  }
}

void CSpankWeedMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  HealthInfo(mgr)->SetHP(1000000.f);
  if (!mIsHiding) {
    mCollisionMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
    SetNotInSortedLists(true);
  }
  CPatternedMP1::Think(dt, mgr);
  if (mState == 3) {
    x808_ = rstl::min_val(1.f, x808_ + dt);
  } else {
    x808_ = rstl::max_val(0.f, x808_ - dt);
  }
}

void CSpankWeedMP1::KnockBack(const CVector3f& backVec, CStateManager& mgr,
                              const CDamageInfoMP1& info, float magnitude, bool direct,
                              bool inDeferred) {
  if (mState >= 1 && mState <= 3) {
    if (GetBodyCtrl()->IsFrozen() && info.GetWeaponMode().GetType() == kWT_Missile) {
      KnockBackCtrl().ApplyKnockBack(backVec, mgr, *this, info, magnitude, direct);
      BodyCtrl()->BeginUnFreeze();
    } else {
      CPatternedMP1::KnockBack(backVec, mgr, info, magnitude, direct, inDeferred);
    }
    if (CBodyStateCmdMP1* cmd = BodyCtrl()->CommandMgr().Cmd(kBSC_KnockBack)) {
      cmd->Set_xc(false);
    }
    SetWasHit(true);
    mDamageCooldownTimer = mDamageWaitTime;
  }
}

bool CSpankWeedMP1::CanBeKnockedBack() const { return mState >= 1 && mState <= 3; }

void CSpankWeedMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    KnockBackCtrl().SetEnableFreeze(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    RemoveMaterial(kMT_Solid, kMT_Scannable, mgr);
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    mCollisionMgr->SetActive(mgr, false);
    mIsHiding = true;
    mState = 0;
    break;
  case kStateMsg_Deactivate:
    AddMaterial(kMT_Orbit, kMT_Target, kMT_Scannable, mgr);
    SetTranslation(mRetreatOrigin);
    mCollisionMgr->SetActive(mgr, true);
    mIsHiding = false;
    KnockBackCtrl().SetEnableFreeze(true);
    mPreviousState = 0;
    break;
  }
}

void CSpankWeedMP1::FadeIn(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimPhase = 0;
    mState = 5;
    break;
  case kStateMsg_Update:
    switch (mAnimPhase) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step)
        mAnimPhase = 2;
      else
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_Normal, false));
      break;
    case 2:
      if (BodyCtrl()->GetCurrentStateId() != pas::kAS_Step || BodyCtrl()->IsAnimationOver())
        mAnimPhase = 3;
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 5;
    BodyCtrl()->BodyStateInfo().GetCurrentState()->SetAllowTransitionToLocomotion(true);
    break;
  }
}

void CSpankWeedMP1::FadeOut(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimPhase = 0;
    mState = 6;
    break;
  case kStateMsg_Update:
    switch (mAnimPhase) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step)
        mAnimPhase = 2;
      else
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal, false));
      break;
    case 2:
      if (BodyCtrl()->GetCurrentStateId() != pas::kAS_Step || BodyCtrl()->IsAnimationOver())
        mAnimPhase = 3;
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 6;
    BodyCtrl()->BodyStateInfo().GetCurrentState()->SetAllowTransitionToLocomotion(true);
    break;
  }
}

void CSpankWeedMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    KnockBackCtrl().SetEnableFreeze(true);
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    RemoveMaterial(kMT_Solid, mgr);
    mState = 1;
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 1;
    break;
  }
}

void CSpankWeedMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    RemoveMaterial(kMT_Solid, mgr);
    mState = 2;
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 2;
    break;
  }
}

void CSpankWeedMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Zero));
    mState = 3;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack)
      BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Zero));
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 3;
    break;
  }
}

bool CSpankWeedMP1::InDetectionRange(CStateManager& mgr, float arg) {
  float playerDist = GetDistanceToPlayerSquared(mgr);
  if (mDetectionHeightRange > 0.f) {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    return __builtin_fabsf(playerPos.GetY() - GetTranslation().GetY()) < mDetectionHeightRange &&
           playerDist < mMaxDetectionRange * mMaxDetectionRange;
  }
  return playerDist < mMaxDetectionRange * mMaxDetectionRange;
}

bool CSpankWeedMP1::HearPlayer(CStateManager& mgr, float arg) {
  float playerDist = GetDistanceToPlayerSquared(mgr);
  if (mDetectionHeightRange > 0.f) {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    return __builtin_fabsf(playerPos.GetY() - GetTranslation().GetY()) < mDetectionHeightRange &&
           playerDist < mMaxHearingRange * mMaxHearingRange;
  }
  return playerDist < mMaxHearingRange * mMaxHearingRange;
}

bool CSpankWeedMP1::InRange(CStateManager& mgr, float arg) {
  float playerDist = GetDistanceToPlayerSquared(mgr);
  if (mDetectionHeightRange > 0.f) {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    return __builtin_fabsf(playerPos.GetY() - GetTranslation().GetY()) < mDetectionHeightRange &&
           playerDist < mMaxSightRange * mMaxSightRange;
  }
  return playerDist < mMaxSightRange * mMaxSightRange;
}

bool CSpankWeedMP1::Delay(CStateManager& mgr, float arg) {
  if (GetWasHit()) {
    if (mStateMachineState.GetTime() > mHideTime) {
      SetWasHit(false);
      return true;
    }
    return false;
  }
  return true;
}

void CSpankWeedMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimPhase = 0;
    mState = 4;
    RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
    break;
  case kStateMsg_Update:
    switch (mAnimPhase) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_KnockBack)
        mAnimPhase = 2;
      else
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockBackCmdMP1(CVector3f::skZeroVector, pas::kS_Zero, false, false));
      break;
    case 2:
      if (BodyCtrl()->GetCurrentStateId() != pas::kAS_KnockBack || BodyCtrl()->IsAnimationOver())
        mAnimPhase = 3;
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mPreviousState = 4;
    break;
  }
}

CVector3f CSpankWeedMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  CVector3f pos = CVector3f::skZeroVector;
  if (dt > 0.f)
    pos = PredictMotion(mgr, dt).GetTranslation();
  const CAnimDataMP1& animData = *GetModelData()->GetAnimationData();
  const CSegId id = animData.GetLocatorSegId(rstl::string_l("lockon_target_LCTR"));
  if (id.IsValid()) {
    const CTransform4f locatorXf = animData.GetLocatorTransform(id);
    const CVector3f scaledOrigin = GetModelData()->GetScale().GetX() * locatorXf.GetTranslation();
    pos += GetTransform() * scaledOrigin;
  } else {
    pos += GetBoundingBox().GetCenterPoint();
  }
  return pos;
}

CVector3f CSpankWeedMP1::GetOrbitPosition(const CStateManager& mgr) const {
  const CVector3f orbit = CPatternedMP1::GetOrbitPosition(mgr);
  CVector3f root = GetTranslation();
  if (mRootSegId.IsValid()) {
    const CTransform4f locatorXf = GetAnimationData()->GetLocatorTransform(mRootSegId);
    root = (GetTransform() * (CTransform4f::Scale(GetModelData()->GetScale()) * locatorXf))
               .GetTranslation();
  }
  return (1.f - x808_) * orbit + x808_ * (root + mLockonOffset);
}

float CSpankWeedMP1::GetDistanceToPlayerSquared(const CStateManager& mgr) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - mLockonTarget).MagSquared();
}

bool CSpankWeedMP1::AnimOver(CStateManager& mgr, float arg) { return mAnimPhase == 3; }

bool CSpankWeedMP1::Attacked(CStateManager& mgr, float arg) {
  return CPatternedMP1::Attacked(mgr, arg);
}

void CSpankWeedMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

void CSpankWeedMP1::Death(CStateManager& mgr, const CVector3f& direction,
                          EScriptObjectState state) {
  CPatternedMP1::Death(mgr, direction, state);
  SetVerticalMovement(true);
  RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
  AddMaterial(kMT_ProjectilePassthrough, mgr);
}

EWeaponCollisionResponseTypes CSpankWeedMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                      const CVector3f& position,
                                                                      const CVector3f& direction,
                                                                      const CWeaponModeMP1& mode,
                                                                      int attrib) const {
  return kWCR_Unknown50;
}

bool CSpankWeedMP1::ShouldUseCollisionActorOwnerForResponseType() const { return true; }

CSpankWeedMP1::~CSpankWeedMP1() {}
