#include "MetroidPrime/Enemies/CMetareeMP1.hpp"

#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"

CMetareeMP1::CMetareeMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor,
                         const CTransform4f& xf, const CModelDataMP1& mData,
                         const CPatternedInfoMP1& pInfo, const CDamageInfoMP1& dInfo, float f1,
                         const CVector3f& v1, float f2, CBodyStateInfoMP1::EBodyType bodyType,
                         float f3, float f4, const CActorParametersMP1& aParms)
: CPatternedMP1(kPA_Metaree, flavor, info, xf, mData, pInfo, kMT_Flyer, kCT_Zero, bodyType, aParms,
                CKnockBackMgrMP1::kCS_Small)
, mDelay(f3)
, mHaltDelay(f4)
, mDropHeight(f1)
, mOffset(v1)
, mAttackSpeed(f2)
, mLookPos(CVector3f::skZeroVector)
, mProjectileDelta(0.f, 0.f, 0.f)
, mVelocity(CVector3f::skZeroVector)
, mFleeState(0)
, mDamageInfo(dInfo)
, mAttackSfx(NMP1AudioSounds::SFXmtr_a_scream_01_oneshot)
, x874_0_(true)
, mStarted(false)
, mDeactivated(false) {}

void* CMetareeMP1::TypesMatch(int type) const {
  if (type == kTI_CMetareeMP1) {
    return const_cast< CMetareeMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CMetareeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);

  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    break;
  case kSM_Start:
    mStarted = true;
    break;
  case kSM_Activate:
  default:
    break;
  }
}

void CMetareeMP1::ThinkAboutMove(CStateManager& mgr, float p2) {}

void CMetareeMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& colList,
                               CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (TCastToConstPtr< CPlayerMP1 >(logic.GetObjectById(id)) || mDeactivated) {
    const bool touches = colList.GetCount() > 0;
    if (!TCastToConstPtr< CMetareeMP1 >(logic.GetObjectById(id)) && touches) {
      logic.ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mDamageInfo,
                               CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player)));
      SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
      MassiveDeath(mgr, kPS_Yes);
    }
  }
}

void CMetareeMP1::Touch(CActorMP1& act, CStateManager& mgr) {
  if (!IsAlive()) {
    return;
  }

  if (CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(act)) {
    if (projectile->GetOwnerId() != GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      return;
    }

    SetWasHit(true);
    mProjectileDelta = projectile->GetVelocity();
  }
}

bool CMetareeMP1::ShouldAttack(CStateManager& mgr, float p2) {
  return GetTranslation().GetY() < mLookPos.GetY();
}

bool CMetareeMP1::InRange(CStateManager& mgr, float arg) {
  return mStarted || CPatternedMP1::InRange(mgr, arg);
}

void CMetareeMP1::InActive(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    if (!mDeactivated) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    } else {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    }
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mDeactivated = true;
    break;
  }
}

void CMetareeMP1::Active(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    SetWasHit(false);
    const CVector3f dropVector(-0.f, mDropHeight, 0.f);
    mLookPos = GetTranslation() - dropVector;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCGenerateCmdMP1(pas::kGType_Zero, mLookPos, true));
    SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    break;
  }
  case kStateMsg_Update:
    BodyCtrl()->CommandMgr().DeliverTargetVector(
        (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized());
    break;
  case kStateMsg_Deactivate:
    if (IsAlive()) {
      SetConstantForceWR(mgr, CVector3f::skZeroVector);
    }
    break;
  }
}

void CMetareeMP1::Halt(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    Stop(mgr);
    SetVelocityWR(mgr, CVector3f::skZeroVector);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mLookPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation() + mOffset;
    SetTransform(
        CTransform4f::LookAt(GetTranslation(), mLookPos, CVector3f::skUpVector, 1.9073486e-06f));
    StateMachineState().SetDelay(mHaltDelay);
    break;
  }
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetareeMP1::Attack(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    mFleeState = 0;
    CVector3f dir = (mLookPos - GetTranslation()).AsNormalized();
    SetVelocityWR(mgr, mAttackSpeed * dir);
    NMP1AudioUtils::CSfxManager::AddEmitter(mAttackSfx, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                            CVector3f::skZeroVector, true, false, 0x7f, 0);
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mVelocity = mAttackSpeed * dir;
    break;
  }
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
      SetVelocityWR(mgr, mVelocity);
    } else {
      Stop(mgr);
      SetVelocityWR(mgr, CVector3f::skZeroVector);
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetareeMP1::Dead(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    GameLogicMP1(mgr).ApplyDamageToWorld(
        mgr, GetUniqueId(), *this, GetTranslation(), mDamageInfo,
        CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Player), CMaterialListMP1()));
    DeathDelete(mgr);
    break;
  default:
    break;
  }
}

void CMetareeMP1::Flee(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f ang =
        GetMass(mgr) * CVector3f(-mProjectileDelta.GetX(), 0.f, mProjectileDelta.GetZ()) * 5.f;
    ApplyImpulseWR(mgr, ang, CAxisAngle::ZeroRotation());

    SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    SetTransform(CTransform4f::Translate(GetTranslation()));
    mFleeState = 0;
    break;
  }
  case kStateMsg_Update: {
    switch (mFleeState) {
    case 0:
      if (GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_LieOnGround) {
        mFleeState = 1;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCKnockDownCmdMP1(CVector3f(-0.f, 0.f, 1.f), pas::kS_Zero));
      }
      break;
    default:
      break;
    }

    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CMetareeMP1::Explode(CStateManager& mgr, EStateMsg msg, float p3) {
  switch (msg) {
  case kStateMsg_Activate:
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(),
                                  GetUniqueId(), mDamageInfo,
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
    MassiveDeath(mgr, kPS_Yes);
    break;
  default:
    break;
  }
}

void CMetareeMP1::Think(float dt, CStateManager& mgr) {
  SetTargetable(
      (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal ||
       GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) ||
      mDeactivated);
  CPatternedMP1::Think(dt, mgr);
}

bool CMetareeMP1::Delay(CStateManager& mgr, float p2) {
  return GetStateMachineState().GetTime() > mDelay;
}
