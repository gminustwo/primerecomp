#include "MetroidPrime/Enemies/CNewIntroBossMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

static const EComponentInterfaceType skMaterialVariableDriverInterface =
    EComponentInterfaceType(0xe1684060);

static const CGuid skBeamGuid(0x92483f79, 0xf008, 0x47d0, 0x8e, 0x34, 0x2d, 0x8d, 0x9e, 0xbd, 0x08, 0x64);
static const CDataEnumValue skBeamRumble(0x85455367);

static const CIncludeExcludeCollisionFilterMP1
    skGroundFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

struct SOBBJointInfo {
  const char* from;
  const char* to;
  float bX;
  float bY;
  float bZ;
};

struct SSphereJointInfo {
  const char* name;
  float radius;
};

static const SOBBJointInfo skOOBJoints[] = {
    {"Pelvis", "Spine_3", 4.f, 1.f, 4.f},
    {"Spine_3", "Tail_1", 2.f, 1.f, 2.f},
    {"Tail_1", "Tail_2", 1.f, 1.f, 1.f},
    {"Tail_2", "Tail_3", 1.f, 1.f, 1.f},
    {"Tail_3", "Tail_4", 1.f, 1.f, 1.f},
    {"R_shoulder_front", "R_elbow_front", .5f, .5f, .5f},
    {"R_elbow_front", "R_wrist_front", .5f, .5f, .5f},
    {"L_shoulder_front", "L_elbow_front", .5f, .5f, .5f},
    {"L_elbow_front", "L_wrist_front", .5f, .5f, .5f},
    {"R_shoulder_back", "R_elbow_back", .5f, .5f, .5f},
    {"R_elbow_back", "R_wrist_back", .5f, .5f, .5f},
    {"L_shoulder_back", "L_elbow_back", .5f, .5f, .5f},
    {"L_elbow_back", "L_wrist_back", .5f, .5f, .5f},
};

static const SSphereJointInfo skSphereJoints[] = {
    {"Head_1", 1.5f},
    {"Tail_5", 1.5f},
};

pas::ELocomotionType CNewIntroBossMP1::GetLocoForHealth(const CStateManager& mgr) const {
  const CHealthInfoMP1* hInfo = GetHealthInfo(mgr);

  if (hInfo->GetHP() > (.66f * mInitialHp)) {
    return pas::kLT_Relaxed;
  }

  if (hInfo->GetHP() > (.33f * mInitialHp)) {
    return pas::kLT_Lurk;
  }

  return pas::kLT_Combat;
}

pas::EGenerateType CNewIntroBossMP1::GetGenerateForHealth(const CStateManager& mgr) const {
  return GetHealthInfo(mgr)->GetHP() > 0.33f * mInitialHp ? pas::kGType_Three : pas::kGType_Four;
}

float CNewIntroBossMP1::GetNextAttackTime(CStateManager& mgr) const {
  const float hp = GetHealthInfo(mgr)->GetHP();
  if (hp > 400.f) {
    return 10.f;
  }
  if (hp >= 350.f) {
    return 7.f;
  }
  if (hp >= 250.f) {
    return 5.f;
  }
  if (hp >= 150.f) {
    return 3.f;
  }
  return 1.5f;
}

CNewIntroBossMP1::CNewIntroBossMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                   const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                                   const CActorParametersMP1& actParms, float minTurnAngle,
                                   CObjectId projectile, const CDamageInfoMP1& dInfo,
                                   CObjectId beamContactFxId, CObjectId beamPulseFxId,
                                   CObjectId beamTextureId, CObjectId beamGlowTextureId,
                                   CObjectId stage1ElectricBeamId, CObjectId stage2ElectricBeamId,
                                   CObjectId stage3ElectricBeamId)
: CPatternedMP1(kPA_NewIntroBoss, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParms, CKnockBackMgrMP1::kCS_Medium)
, mLocomotion(pas::kLT_Relaxed)
, mStateProg(0)
, mMinTurnAngle(minTurnAngle)
, mLookTracking(*this, 80.f, 80.f, string_hashed_case_l("HeadTrackGrid"),
                string_hashed_case_l("HeadTrackGrid.X"), string_hashed_case_l("HeadTrackGrid.Y"),
                string_hashed_case_l("neck_stabilizer_bind"), 1.f)
, mProjectileInfo(projectile, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), dInfo)
, mStage1Projectile(kInvalidUniqueId)
, mStage2Projectile(kInvalidUniqueId)
, mStage3Projectile(kInvalidUniqueId)
, mBeamContactFxId(beamContactFxId)
, mBeamPulseFxId(beamPulseFxId)
, mBeamTextureId(beamTextureId)
, mBeamGlowTextureId(beamGlowTextureId)
, mStage1ElectricBeamId(stage1ElectricBeamId)
, mStage2ElectricBeamId(stage2ElectricBeamId)
, mStage3ElectricBeamId(stage3ElectricBeamId)
, mHeadActor(kInvalidUniqueId)
, mPelvisActor(kInvalidUniqueId)
, mBeamEmissiveDriver(kInvalidUniqueId)
, mPredictedPlayerPos(CVector3f::skZeroVector)
, mLookPos(CVector3f::skZeroVector)
, mStartPlayerPos(CVector3f::skZeroVector)
, mFiringTime(0.f)
, mTargetPos(CVector3f::skZeroVector)
, x980_(0.2f)
, mAttackTime(8.f)
, mInitialHp(0.f)
, mInitialXf(xf)
, mRumbling(false)
, mCurProjectile(kInvalidUniqueId)
, x9c4_(false)
, mUseOtherAnims(false) {
  mProjectileInfo.Token().Lock();
  if (GetActive()) {
    mLookTracking.StartLookTracking(true);
  }
}

CProjectileInfoMP1* CNewIntroBossMP1::ProjectileInfo() { return &mProjectileInfo; }

CVector3f CNewIntroBossMP1::PlayerPos(const CStateManager& mgr) const {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f pos =
      player->GetTranslation() + CVector3f(0.f, player->GetEyeHeight() * 0.5f, 0.f);
  const CRayCastResultMP1 result =
      NCollisionMP1::RayStaticIntersection(mgr, pos, CVector3f::skDownVector, 30.f, skGroundFilter);
  if (!result.IsValid()) {
    return player->GetTranslation() + CVector3f(0.f, player->GetEyeHeight() * 0.5f + 0.2f, 0.f);
  }
  return result.GetPoint() + CVector3f(0.f, player->GetEyeHeight() * 0.5f + 0.2f, 0.f);
}

void CNewIntroBossMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                       EUserEventType event, float dt) {
  switch (event) {
  case kUE_DamageOn: {
    mDamageLocator = node.GetLocatorNameCopy().GetString();
    const CTransform4f xf = GetLctrTransform(mDamageLocator);
    const CVector3f playerPos = PlayerPos(mgr);
    mPredictedPlayerPos = playerPos;
    mLookPos = playerPos;
    mTargetPos = playerPos;
    mStartPlayerPos = playerPos;
    mFiringTime = 0.f;
    if (GetLocoForHealth(mgr) == pas::kLT_Combat) {
      mCurProjectile = mStage3Projectile;
    } else if (GetLocoForHealth(mgr) == pas::kLT_Lurk) {
      mCurProjectile = mStage2Projectile;
    } else {
      mCurProjectile = mStage1Projectile;
    }

    const CTransform4f projXf =
        CTransform4f::LookAt(xf.GetTranslation(), mLookPos, CVector3f::skUpVector, 1.9073486e-06f);
    if (CBeamProjectileMP1* projectile =
            static_cast< CBeamProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mCurProjectile))) {
      if (!projectile->GetActive()) {
        projectile->Fire(projXf, mgr, false);
        if (!mRumbling) {
          mRumbling = true;
          mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skBeamRumble,
                                                 1.f);
        }
      }
    }
    return;
  }
  case kUE_DamageOff:
    if (CBeamProjectileMP1* projectile =
            static_cast< CBeamProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mCurProjectile))) {
      projectile->ResetBeam(mgr, false);
    }
    StopRumble(mgr);
    mAttackTime = GetNextAttackTime(mgr);
    SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    return;
  case kUE_EventStart:
    mUseOtherAnims = true;
    return;
  case kUE_EventStop:
    mUseOtherAnims = false;
    return;
  default:
    break;
  }
  CPatternedMP1::DoUserAnimEvent(mgr, node, event, dt);
}

rstl::optional_object< CAABox > CNewIntroBossMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CNewIntroBossMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (x980_ < 0.2f) {
    x980_ += dt;
  }
  if (IsAlive()) {
    mLookTracking.SetLookTrackingUseTargetLocation(true);
    const float height =
        GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack ? 10.f : 20.f;
    mLookTracking.SetLookTrackingTargetLocation(mTargetPos + CVector3f(0.f, height, 0.f));
    mLookTracking.UpdateLookTracking(mgr, dt);
  }
  if (mAttackTime > 0.f) {
    mAttackTime -= dt;
  }

  AnimationData()->PreRender(mgr);
  mCollisionActorMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);

  CBeamProjectileMP1* projectile =
      static_cast< CBeamProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mCurProjectile));
  bool firing = false;
  float phase = 0.f;
  if (projectile && projectile->GetActive()) {
    mFiringTime += dt;
    const CTransform4f xf = GetLctrTransform(mDamageLocator);
    if (IsAlive()) {
      const float weight = rstl::min_val(1.f, mFiringTime / 1.5f);
      const CVector3f target =
          mLookPos + (mStartPlayerPos - mLookPos) * weight - xf.GetTranslation();
      const CQuaternion rotation = CQuaternion::ShortestRotationArcClamped(
          CUnitVector3f(xf.GetColumn(2)), CUnitVector3f(target), CRelAngle::FromDegrees(30.f));
      CTransform4f beamXf = rotation.BuildTransform4f() * xf.GetRotation();
      beamXf.SetTranslation(xf.GetTranslation());
      projectile->UpdateFx(beamXf, dt, mgr);
      firing = true;
      phase = mFiringTime / 1.5f;
    } else {
      projectile->UpdateFx(xf, dt, mgr);
    }
  }

  CGameObjectComponent* driver = mgr.GetObjectManager().GetComponentById(mBeamEmissiveDriver);
  if (driver && driver->GetInterfaceType() == skMaterialVariableDriverInterface) {
    if (firing) {
      static_cast< IMaterialVariableDriverGOC* >(driver)->SetPhase(mgr, phase);
    } else {
      static_cast< IMaterialVariableDriverGOC* >(driver)->ApplyFloat(mgr, 0.f);
    }
  }

  CCollisionActorMP1* head =
      TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadActor));
  CCollisionActorMP1* pelvis =
      TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisActor));
  if (head && pelvis) {
    if (head->HealthInfo(mgr)->GetHP() < pelvis->HealthInfo(mgr)->GetHP()) {
      const CHealthInfoMP1* info = head->HealthInfo(mgr);
      *HealthInfo(mgr) = *info;
      info = head->HealthInfo(mgr);
      *pelvis->HealthInfo(mgr) = *info;
    } else {
      const CHealthInfoMP1* info = pelvis->HealthInfo(mgr);
      *HealthInfo(mgr) = *info;
      info = pelvis->HealthInfo(mgr);
      *head->HealthInfo(mgr) = *info;
    }
  }

  if (HealthInfo(mgr)->GetHP() <= 0.f && IsAlive()) {
    if (projectile) {
      projectile->ResetBeam(mgr, true);
    }
    BodyCtrl()->SetPlaybackRate(1.f);
    StopRumble(mgr);
    Death(mgr, GetTransform().GetColumn(2), kSS_DeathRattle);
    SetVerticalMovement(true);
    mLookTracking.StopLookTrackingImmediately();
    RemoveMaterial(kMT_RadarObject, mgr);
  }
}

bool CNewIntroBossMP1::ShouldTurn(CStateManager& mgr, float arg) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f playerPos = PlayerPos(mgr);
  mPredictedPlayerPos = playerPos + player->GetVelocityWR(mgr);
  const CVector2f delta(mPredictedPlayerPos.GetX() - GetTranslation().GetX(),
                        mPredictedPlayerPos.GetZ() - GetTranslation().GetZ());
  const CVector2f forward(GetTransform().GetColumn(2).GetX(), GetTransform().GetColumn(2).GetZ());
  return CVector2f::GetAngleDiff(forward, delta) > mMinTurnAngle * 0.017453292f;
}

void CNewIntroBossMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
  case kStateMsg_Update:
    BodyCtrl()->SetLocomotionType(GetTranslatedLocomotionType(mLocomotion));
    if (x980_ > 0.2f) {
      mTargetPos = PlayerPos(mgr);
    } else {
      mTargetPos = mLookPos + (PlayerPos(mgr) - mLookPos) * (x980_ / 0.2f);
    }
    if (ShouldTurn(mgr, 0.f)) {
      mStateProg = 0;
      const CVector3f delta = mPredictedPlayerPos - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
    }
    break;
  }
}

void CNewIntroBossMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCProjectileAttackCmdMP1(
            pas::kS_One, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), false));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
        mStateProg = 3;
        x980_ = 0.f;
      }
      if (const CBeamProjectileMP1* projectile = static_cast< const CBeamProjectileMP1* >(
              GameLogicMP1(mgr).GetObjectById(mCurProjectile))) {
        if (!projectile->GetActive()) {
          mTargetPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
        }
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    if (GetLocoForHealth(mgr) == pas::kLT_Lurk || GetLocoForHealth(mgr) == pas::kLT_Combat) {
      x9c4_ = !x9c4_;
    } else {
      x9c4_ = false;
    }
    break;
  }
}

bool CNewIntroBossMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mAttackTime <= 0.f && BodyCtrl()->GetCurrentStateId() != pas::kAS_Turn &&
      !ShouldTurn(mgr, 0.f)) {
    return true;
  }
  return false;
}

bool CNewIntroBossMP1::InAttackPosition(CStateManager& mgr, float arg) {
  if (GetStateMachineTime() > 0.25f && x9c4_ && BodyCtrl()->GetCurrentStateId() != pas::kAS_Turn &&
      !ShouldTurn(mgr, 0.f)) {
    return true;
  }
  return false;
}

pas::ELocomotionType
CNewIntroBossMP1::GetTranslatedLocomotionType(pas::ELocomotionType type) const {
  if (mUseOtherAnims) {
    switch (type) {
    case pas::kLT_Relaxed:
      return pas::kLT_Crouch;
    case pas::kLT_Lurk:
      return pas::kLT_Internal5;
    case pas::kLT_Combat:
      return pas::kLT_Internal4;
    default:
      break;
    }
  }
  return type;
}

pas::EGenerateType CNewIntroBossMP1::GetTranslatedGenerateType(pas::EGenerateType type) const {
  if (mUseOtherAnims) {
    switch (type) {
    case pas::kGType_Three:
      return pas::kGType_Five;
    case pas::kGType_Four:
      return pas::kGType_Six;
    default:
      break;
    }
  }
  return type;
}

void CNewIntroBossMP1::SetBeamEmissiveMaterialVariableDriver(TUniqueId id) {
  mBeamEmissiveDriver = id;
}

bool CNewIntroBossMP1::AnimOver(CStateManager& mgr, float p2) { return mStateProg == 3; }

bool CNewIntroBossMP1::AIStage(CStateManager& mgr, float p2) {
  return mLocomotion != GetLocoForHealth(mgr);
}

void CNewIntroBossMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mStateProg = 0;
    mLocomotion = GetLocoForHealth(mgr);
    SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    break;
  case kStateMsg_Update:
    switch (mStateProg) {
    case 0:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Generate) {
        mStateProg = 2;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCGenerateCmdMP1(GetTranslatedGenerateType(GetGenerateForHealth(mgr)), -1));
      }
      break;
    case 2:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Generate) {
        mStateProg = 3;
        SendScriptMsgs(kSS_Exited, mgr, kSM_None);
      }
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  default:
    break;
  }
}

void CNewIntroBossMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                       CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered: {
    RemoveMaterial(kMT_Solid, mgr);
    RemoveMaterial(kMT_Target, mgr);
    RemoveMaterial(kMT_Orbit, mgr);
    AddMaterial(kMT_RadarObject, mgr);
    BodyCtrl()->Activate(mgr);

    if (mStage1Projectile == kInvalidUniqueId) {
      const CBeamInfoMP1 stage1Info(3, mBeamContactFxId, mBeamPulseFxId, mBeamTextureId,
                                    mBeamGlowTextureId, 50, 1.f, 1.f, 1.5f, 20.f, 1.f, 4.f, 8.f,
                                    150.f, CColor4f(1.f, 1.f, 0.f, 1.f),
                                    CColor4f(28.f / 255.f, 147.f / 255.f, 39.f / 255.f, 1.f));
      const CBeamInfoMP1 stage2Info(3, mBeamContactFxId, mBeamPulseFxId, mBeamTextureId,
                                    mBeamGlowTextureId, 50, 1.f, 1.f, 2.f, 20.f, 1.f, 4.f, 8.f,
                                    150.f, CColor4f(1.f, 1.f, 0.f, 1.f),
                                    CColor4f(28.f / 255.f, 147.f / 255.f, 39.f / 255.f, 1.f));
      const CBeamInfoMP1 stage3Info(3, mBeamContactFxId, mBeamPulseFxId, mBeamTextureId,
                                    mBeamGlowTextureId, 50, 1.f, 1.f, 2.f, 20.f, 1.f, 4.f, 8.f,
                                    150.f, CColor4f(1.f, 1.f, 0.f, 1.f),
                                    CColor4f(28.f / 255.f, 147.f / 255.f, 39.f / 255.f, 1.f));
      mStage1Projectile = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
          mgr, mProjectileInfo.Token(), rstl::string_l("IntroBoss_Beam"), kWT_AI, stage1Info,
          CTransform4f::skIdentity, kMT_Character, mProjectileInfo.GetDamage(), GetUniqueId(),
          GetOwnerGOC()->EntityGOC()->GetAreaId(),
          CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid()),
          mStage1ElectricBeamId, skBeamGuid, true, CWeaponMP1::kPA_KeepInCinematic,
          NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride(0));
      mStage2Projectile = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
          mgr, mProjectileInfo.Token(), rstl::string_l("IntroBoss_Beam_Stage2"), kWT_AI, stage2Info,
          CTransform4f::skIdentity, kMT_Character, mProjectileInfo.GetDamage(), GetUniqueId(),
          GetOwnerGOC()->EntityGOC()->GetAreaId(),
          CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid()),
          mStage2ElectricBeamId, skBeamGuid, true, CWeaponMP1::kPA_KeepInCinematic,
          NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride(0));
      CDamageInfoMP1 stage3Damage = mProjectileInfo.GetDamage();
      stage3Damage.SetDamage(1.25f * stage3Damage.GetDamage());
      mStage3Projectile = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
          mgr, mProjectileInfo.Token(), rstl::string_l("IntroBoss_Beam_Stage2"), kWT_AI, stage3Info,
          CTransform4f::skIdentity, kMT_Character, stage3Damage, GetUniqueId(),
          GetOwnerGOC()->EntityGOC()->GetAreaId(),
          CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                              CObjectId::Invalid(), CObjectId::Invalid()),
          mStage3ElectricBeamId, skBeamGuid, true, CWeaponMP1::kPA_KeepInCinematic,
          NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride(0));
      if (CPlasmaProjectileMP1* beam = static_cast< CPlasmaProjectileMP1* >(
              GameLogicMP1(mgr).ObjectById(mStage1Projectile))) {
        beam->SetInitialDamage(2.f);
      }
      if (CPlasmaProjectileMP1* beam = static_cast< CPlasmaProjectileMP1* >(
              GameLogicMP1(mgr).ObjectById(mStage2Projectile))) {
        beam->SetInitialDamage(2.f);
      }
      if (CPlasmaProjectileMP1* beam = static_cast< CPlasmaProjectileMP1* >(
              GameLogicMP1(mgr).ObjectById(mStage3Projectile))) {
        beam->SetInitialDamage(2.f);
      }
      mCurProjectile = mStage1Projectile;
    }

    {
      rstl::vector< SJointCollisionDescriptionMP1 > joints;
      joints.reserve(15);
      const CAnimDataMP1* animData = GetAnimationData();
      for (uint i = 0; i < 2; ++i) {
        const SJointCollisionDescriptionMP1 joint = SJointCollisionDescriptionMP1::SphereCollision(
            animData->GetLocatorSegId(rstl::string_l(skSphereJoints[i].name)),
            skSphereJoints[i].radius, rstl::string_l(skSphereJoints[i].name), 0.001f);
        joints.push_back(joint);
      }
      for (uint i = 0; i < 13; ++i) {
        const SJointCollisionDescriptionMP1 joint =
            SJointCollisionDescriptionMP1::OBBAutoSizeCollision(
                animData->GetLocatorSegId(rstl::string_l(skOOBJoints[i].from)),
                animData->GetLocatorSegId(rstl::string_l(skOOBJoints[i].to)),
                CVector3f(skOOBJoints[i].bX, skOOBJoints[i].bZ, skOOBJoints[i].bY),
                SJointCollisionDescriptionMP1::kOT_One, rstl::string_l(skOOBJoints[i].from),
                0.001f);
        joints.push_back(joint);
      }
      mCollisionActorMgr.reset(
          NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
    }

    mInitialHp = HealthInfo(mgr)->GetHP();
    for (uint i = 0; i < mCollisionActorMgr->GetNumCollisionActors(); ++i) {
      const SJointCollisionDescriptionMP1& desc = mCollisionActorMgr->GetCollisionDescFromIndex(i);
      CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(desc.mActorId));
      if (desc.mName == rstl::string_l(skSphereJoints[0].name)) {
        mHeadActor = desc.mActorId;
        if (actor) {
          *actor->HealthInfo(mgr) = *HealthInfo(mgr);
          actor->SetDamageVulnerability(*GetDamageVulnerability());
          actor->RemoveMaterial(kMT_Orbit, mgr);
        }
      } else if (desc.mName == rstl::string_l(skOOBJoints[0].from)) {
        mPelvisActor = desc.mActorId;
        if (actor) {
          *actor->HealthInfo(mgr) = *HealthInfo(mgr);
          actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sNormalVulnerability);
          actor->AddMaterial(kMT_Orbit, mgr);
          MoveScannableObjectInfoToActor(actor, mgr);
        }
      } else if (actor) {
        actor->RemoveMaterial(kMT_Orbit, mgr);
      }
    }
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(kMT_CollisionActor);
    SetMaterialFilter(mgr, filter);
  } break;

  case kSM_Deleted: {
    DeleteBeam(mgr);
    mCollisionActorMgr->Destroy(mgr);
    break;
  }
  case kSM_Activate:
    mLookTracking.StartLookTracking(true);
    break;
  case kSM_Action:
    SetTransform(mInitialXf);
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgr.get() != nullptr) {
      mCollisionActorMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  case kSM_Damage:
    if (uid == mHeadActor || uid == mPelvisActor) {
      TakeDamage(CVector3f::skZeroVector, 0.f);
    }
    break;
  default:
    break;
  }
  const bool active = GetActive();
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  if (active == GetActive()) {
    return;
  }

  if (mCollisionActorMgr.get() != nullptr) {
    mCollisionActorMgr->SetActive(mgr, GetActive());
  }
  mAttackTime = 8.f;
}

void CNewIntroBossMP1::OnScanStateChange(CActorMP1::EScanState state, CStateManager& mgr) {
  CActorMP1::OnScanStateChange(state, mgr);

  if (state != EScanState(2)) {
    return;
  }

  CCollisionActorMP1* headActor =
      TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadActor));
  CCollisionActorMP1* pelvisActor =
      TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mPelvisActor));

  if (headActor) {
    headActor->AddMaterial(kMT_Orbit, mgr);
  }
  if (pelvisActor) {
    pelvisActor->RemoveMaterial(kMT_Orbit, mgr);
  }
}

void CNewIntroBossMP1::AddToRenderer(const CFrustumPlanes& p1, const CStateManager& mgr) const {
  EnsureRendered(mgr);
}

CAABox CNewIntroBossMP1::GetSortingBounds(const CStateManager& mgr) const {
  const CAABox bounds = GetModelData()->GetBounds();
  const float minZ = bounds.GetMinPoint().GetY();
  const float maxZ = bounds.GetMaxPoint().GetY();
  return CAABox(CVector3f(-0.5f, minZ, -0.5f), CVector3f(0.5f, maxZ, 0.5f))
      .GetTransformedAABox(GetTransform());
}

void* CNewIntroBossMP1::TypesMatch(int type) const {
  if (type == kTI_CNewIntroBossMP1) {
    return const_cast< CNewIntroBossMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CNewIntroBossMP1::DeleteBeam(CStateManager& mgr) {
  if (mStage1Projectile != kInvalidUniqueId) {
    GameLogicMP1(mgr).DeleteObjectRequest(mStage1Projectile);
    mStage1Projectile = kInvalidUniqueId;
  }
  if (mStage2Projectile != kInvalidUniqueId) {
    GameLogicMP1(mgr).DeleteObjectRequest(mStage2Projectile);
    mStage2Projectile = kInvalidUniqueId;
  }
  if (mStage3Projectile != kInvalidUniqueId) {
    GameLogicMP1(mgr).DeleteObjectRequest(mStage3Projectile);
    mStage3Projectile = kInvalidUniqueId;
  }
  StopRumble(mgr);
}

void CNewIntroBossMP1::StopRumble(CStateManager& mgr) {
  if (mRumbling) {
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skBeamRumble, 1.f);
    mRumbling = false;
  }
}

CNewIntroBossMP1::~CNewIntroBossMP1() {}
