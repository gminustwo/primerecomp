#include "MetroidPrime/Enemies/CFlaahgraTentacleMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

const CFlaahgraTentacleMP1::SSphereJointInfo CFlaahgraTentacleMP1::skJointList[] = {
    {"Arm_8", 2.f},
    {"Arm_10", 1.2f},
    {"Arm_12", 1.2f},
};
const char* const CFlaahgraTentacleMP1::skpTentacleTip = "Arm_12";

CFlaahgraTentacleMP1::CFlaahgraTentacleMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                           const CModelDataMP1& mData,
                                           const CPatternedInfoMP1& pInfo,
                                           const CActorParametersMP1& actParms)
: CPatternedMP1(kPA_FlaahgraTentacle, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParms, CKnockBackMgrMP1::kCS_Large)
, mAttackPhase(-1)
, mPlayerInsideTime(0.f)
, mAttackDelay(0.f)
, mForcedAttackTime(0.f)
, mTentacleTipAct(kInvalidUniqueId)
, mForceVector(CVector3f::skZeroVector)
, mTriggerId(kInvalidUniqueId)
, mExtracting(false) {
  KnockBackCtrl().EnableKnockBackPhysics(false);
  SetDrawShadow(false);
}

CFlaahgraTentacleMP1::~CFlaahgraTentacleMP1() {}

void CFlaahgraTentacleMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    CPatternedMP1::Think(dt, mgr);
    mCollisionActorMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
    if (mAttackDelay > 0.f) {
      mAttackDelay -= dt;
    }
    if (mForcedAttackTime > 0.f) {
      mForcedAttackTime -= dt;
    }
  }
}

void* CFlaahgraTentacleMP1::TypesMatch(int type) const {
  if (type == kTI_CFlaahgraTentacleMP1) {
    return const_cast< CFlaahgraTentacleMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CFlaahgraTentacleMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                           CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    SetupCollisionManager(mgr);
    break;
  case kSM_Deleted:
    mCollisionActorMgr->Destroy(mgr);
    if (CScriptTriggerMP1* trigger =
            TCastToPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).ObjectById(mTriggerId))) {
      trigger->SetForceField(mForceVector);
    }
    break;
  case kSM_Touched:
    if (const CCollisionActorMP1* colActor =
            TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      TUniqueId touched = colActor->GetLastTouchedObject();
      if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() && mCurDamageRemTime <= 0.f) {
        GameLogicMP1(mgr).ApplyDamage(
            mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
            GetContactDamage(), NStateManagerLogicDefaults::default_damage_filter(),
            NStateManagerLogicDefaults::default_knockback_dir(),
            rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
    break;
  case kSM_Play:
    mForcedAttackTime = 0.04f;
    break;
  case kSM_Deactivate:
    DeathDelete(mgr);
    break;
  case kSM_Open:
    ExtractTentacle(mgr);
    break;
  case kSM_Close:
    RetractTentacle(mgr);
    break;
  case kSM_InitializedInArea:
    SaveBombSlotInfo(mgr);
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgr.get() != nullptr) {
      mCollisionActorMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
}

CVector3f CFlaahgraTentacleMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (const CCollisionActorMP1* colActor =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTentacleTipAct))) {
    return colActor->GetTranslation();
  }
  return CPatternedMP1::GetAimPosition(mgr, dt);
}

void CFlaahgraTentacleMP1::Death(CStateManager& mgr, const CVector3f& direction,
                                 EScriptObjectState state) {
  if (IsAlive()) {
    StateMachineState().SetState(mgr, *this, GetStateMachine(), rstl::string_l("Dead"));
    if (GetBodyCtrl()->GetPercentageFrozen() > 0.f) {
      BodyCtrl()->UnFreeze(mgr);
    }
    mAlive = false;
  }
}

bool CFlaahgraTentacleMP1::Inside(CStateManager& mgr, float arg) {
  return GetBodyCtrl()->GetLocomotionType() == pas::kLT_Crouch;
}

bool CFlaahgraTentacleMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mForcedAttackTime > 0.f) {
    return true;
  }
  if (mAttackDelay <= 0.f && !GameLogicMP1(mgr).GetPlayer()->IsInsideFluid()) {
    if (const CCollisionActorMP1* colActor = TCastToConstPtr< CCollisionActorMP1 >(
            GameLogicMP1(mgr).GetObjectById(mTentacleTipAct))) {
      const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
      const CVector3f delta = playerPos - colActor->GetTranslation();
      const float x = delta.GetX();
      const float z = delta.GetZ();
      const float mag = x * x + z * z;
      float minRangeSq = mMinAttackRange * mMinAttackRange;
      float maxRangeSq = mMaxAttackRange * mMaxAttackRange;
      return mag >= minRangeSq && mag <= maxRangeSq;
    }
  }
  return false;
}

bool CFlaahgraTentacleMP1::AnimOver(CStateManager& mgr, float arg) { return mAttackPhase == 3; }

void CFlaahgraTentacleMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mPlayerInsideTime = 0.f;
    break;
  case kStateMsg_Update:
    if (!Inside(mgr, 0.f)) {
      if (const CScriptTriggerMP1* trigger =
              TCastToConstPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).GetObjectById(mTriggerId))) {
        if (trigger->GetPlayerInside()) {
          if (mPlayerInsideTime > 1.f) {
            RetractTentacle(mgr);
            ExtractTentacle(mgr);
          } else {
            mPlayerInsideTime += arg;
          }
        }
      }
    }
    break;
  }
}

void CFlaahgraTentacleMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Update:
    if (mExtracting && GetStateMachineTime() > 1.f) {
      if (const CScriptTriggerMP1* trigger =
              TCastToConstPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).GetObjectById(mTriggerId))) {
        if (!trigger->GetPlayerInside()) {
          BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
        }
      }
    }
    break;
  case kStateMsg_Deactivate:
    mExtracting = false;
    break;
  }
}

void CFlaahgraTentacleMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAttackPhase = 0;
    break;
  case kStateMsg_Update:
    switch (mAttackPhase) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_MeleeAttack) {
        mAttackPhase = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCMeleeAttackCmdMP1(mForcedAttackTime > 0.f ? pas::kS_Zero : pas::kS_One));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_MeleeAttack) {
        mAttackPhase = 3;
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    mAttackDelay = mAverageAttackTime + Area()->Random().Float() * mAttackTimeVariation;
    mForcedAttackTime = 0.f;
    break;
  }
}

void CFlaahgraTentacleMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
}

void CFlaahgraTentacleMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > jointList;
  jointList.reserve(3);
  AddSphereCollisionList(skJointList, 3, jointList);
  mCollisionActorMgr.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), jointList, true));
  for (uint i = 0; i < mCollisionActorMgr->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionActorMgr->GetCollisionDescFromIndex(i);
    TUniqueId uid = desc.mActorId;
    if (CCollisionActorMP1* const colActor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      colActor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeIncludeExclude(
                   CMaterialListMP1(kMT_Player),
                   CMaterialListMP1(kMT_Character, kMT_CollisionActor, kMT_NoStaticCollision,
                                    kMT_NoPlatformCollision)));
      colActor->AddMaterial(kMT_ScanPassthrough, mgr);
      colActor->SetDamageVulnerability(*GetDamageVulnerability());
      if (mTentacleTipAct == kInvalidUniqueId && desc.mName == rstl::string_l(skpTentacleTip)) {
        mTentacleTipAct = uid;
      }
    }
  }
  RemoveMaterial(kMT_Solid, kMT_Target, kMT_Orbit, mgr);
  AddMaterial(kMT_Scannable, mgr);
  SetPhysicsActive(mgr, false);
}

void CFlaahgraTentacleMP1::AddSphereCollisionList(
    const CFlaahgraTentacleMP1::SSphereJointInfo* sphereJoints, int jointCount,
    rstl::vector< SJointCollisionDescriptionMP1 >& outJoints) {
  const CAnimDataMP1& animData = *GetModelData()->GetAnimationData();
  for (int i = 0; i < jointCount; ++i) {
    CSegId segId = animData.GetLocatorSegId(rstl::string_l(sphereJoints[i].name));
    if (segId.IsValid()) {
      SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          segId, sphereJoints[i].radius, rstl::string_l(sphereJoints[i].name), 10.f);
      outJoints.push_back(desc);
    }
  }
}

void CFlaahgraTentacleMP1::ExtractTentacle(CStateManager& mgr) {
  if (Inside(mgr, 0.f)) {
    mExtracting = true;
    if (CScriptTriggerMP1* trigger =
            TCastToPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).ObjectById(mTriggerId))) {
      trigger->SetForceField(mForceVector);
    }
  }
}

void CFlaahgraTentacleMP1::RetractTentacle(CStateManager& mgr) {
  BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
  if (CScriptTriggerMP1* trigger =
          TCastToPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).ObjectById(mTriggerId))) {
    trigger->SetForceField(CVector3f::skZeroVector);
  }
}

void CFlaahgraTentacleMP1::SaveBombSlotInfo(CStateManager& mgr) {
  for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Modify, kSM_ToggleActive, true)) {
      TUniqueId uid = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
      if (const CScriptTriggerMP1* trigger =
              TCastToConstPtr< CScriptTriggerMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
        mTriggerId = uid;
        mForceVector = trigger->GetForceField();
        return;
      }
    }
  }
}
