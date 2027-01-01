#include "MetroidPrime/Enemies/CThardusRockProjectileMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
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
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CDestroyableRockMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Enemies/CDestroyableRockMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CThardusMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

static const CColor4f skEffectColor(1.f, 1.f, 1.f, 1.f);

// Prime 1 asks for walls only here; Remastered takes everything and lets IsTouchingWall() find the walls.
static const CIncludeExcludeCollisionFilterMP1 skAnyFilter(CMaterialFilterMP1::skPassEverything);
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

const float CThardusRockProjectileMP1::skGroundShakeAmount = 0.5f;
const float CThardusRockProjectileMP1::skGroundShakeDuration = 0.25f;
const float CThardusRockProjectileMP1::skMaxGroundShakeRadius = 50.f;
const float CThardusRockProjectileMP1::skMoveSpeedModifier = 0.65f;
const float CThardusRockProjectileMP1::skEnragedMoveSpeedModifier = 0.7f;
const float CThardusRockProjectileMP1::skThermalHeat = 1.f;
const float CThardusRockProjectileMP1::skGravityModifier = 2.f;
const float CThardusRockProjectileMP1::skThermalFlashFullTimeRockExplodes = 2.f;
const float CThardusRockProjectileMP1::skScreenShakeAmount = 0.75f;
const float CThardusRockProjectileMP1::skScreenShakeRadius = 125.f;
const float CThardusRockProjectileMP1::skScreenShakeDuration = 1.f;
const float CThardusRockProjectileMP1::skExplosionRadius = 10.f;

const CPatternedCollisionUtilsMP1::SSphereJointInfo CThardusRockProjectileMP1::skJointInfoList[1] =
    {
        {"Rock_01_Collision_LCTR", 1.5f},
};

CThardusRockProjectileMP1::CThardusRockProjectileMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& modelData,
    const CActorParametersMP1& aParms, const CPatternedInfoMP1& patternedInfo,
    const rstl::vector< CModelDataMP1 >& mDataVec, CObjectId stateMachine, float f1)
: CPatternedMP1(kPA_ThardusRockProjectile, kFT_Zero, info, xf, modelData, patternedInfo, kMT_Flyer,
                kCT_One, CBodyStateInfoMP1::kBT_Flyer, aParms, CKnockBackMgrMP1::kCS_Medium)
, x7f0_(1.f)
, mAiState(0)
, x7f8_(kInvalidUniqueId)
, x7fc_(false)
, mAnimState(kAS_Invalid)
, mRockModels(mDataVec)
, mStateMachineId(stateMachine)
, mRocksDestroyed(0)
, x844_(true)
, mDelayTime(0.f)
, mAttackTime(0.f)
, x850_(-0.f, 0.f, 1.f)
, x85c_(true)
, x860_(f1)
, x864_(CObjectId::Invalid())
, x874_(CObjectId::Invalid())
, x884_(CObjectId::Invalid())
, mThardusId(kInvalidUniqueId)
, x898_(CObjectId::Invalid())
, x8a8_(CObjectId::Invalid())
, x8b8_(false)
, x8b9_(false)
, mCameraShakerId(-1) {
  SetBaseDamageMag(skThermalHeat);
}

CThardusRockProjectileMP1::~CThardusRockProjectileMP1() {}

void* CThardusRockProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CThardusRockProjectileMP1) {
    return const_cast< CThardusRockProjectileMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CThardusRockProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                                CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    RemoveMaterial(kMT_Solid, mgr);
    const uint count = mRockModels.size();
    mDestroyableRocks.reserve(count);
    for (uint i = 0; i < count; ++i) {
      const CActorParametersMP1 params(
          CLightParametersMP1(), CScannableParametersMP1(CObjectId::Invalid()),
          CActorParametersMP1::TModelIds(CObjectId::Invalid(), CObjectId::Invalid()),
          CActorParametersMP1::TModelIds(CObjectId::Invalid(), CObjectId::Invalid()),
          CObjectId::Invalid(), CVisorParametersMP1::None(), true, 0.f, 0.f, false, true, false,
          false, false, false, false, 1.f, 1.f, 0.f, NGameWater::EWaterSortType(0));
      const TUniqueId rockId = CDestroyableRockMP1RuntimeGOC::CreateDestroyableRockGameObject(
          true, mgr, rstl::string_l(skJointInfoList[i].name),
          GetOwnerGOC()->EntityGOC()->GetAreaId(), CTransform4f::skIdentity, mRockModels[i], 0.f,
          *HealthInfo(mgr), CDamageVulnerabilityMP1::sNormalVulnerability, GetMaterialList(),
          mStateMachineId, params, mRockModels[i], CDestroyableRockMP1::kOT_No);
      if (CDestroyableRockMP1* rock =
              static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(rockId))) {
        rock->Set_x538(false);
        rock->SetRockThermalHeat(mBaseDamageMag);
      }
      mDestroyableRocks.push_back(rockId);
    }
    AddMaterial(kMT_ScanPassthrough, mgr);
    InitializeCollisionManager(mgr);
    BodyCtrl()->Activate(mgr);
    SetActive(false);
    SetChildrenActive(mgr, false);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_Player, kMT_Character, kMT_CollisionActor,
                                 kMT_NoPlatformCollision, kMT_NoStaticCollision));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    break;
  }
  case kSM_Deleted: {
    mCollisionActorMgr->Destroy(mgr);
    const uint count = mDestroyableRocks.size();
    for (uint i = 0; i < count; ++i) {
      GameLogicMP1(mgr).DeleteObjectRequest(mDestroyableRocks[i]);
    }
    mRockModels.clear();
    break;
  }
  case kSM_Damage:
    if (CCollisionActorMP1* col =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const uint count = mCollisionActorMgr->GetNumCollisionActors();
      TUniqueId rockId = kInvalidUniqueId;
      for (uint i = 0; i < count; ++i) {
        if (mCollisionActorMgr->GetCollisionDescFromIndex(i).mActorId == uid) {
          rockId = mDestroyableRocks[i];
          break;
        }
      }
      if (CDestroyableRockMP1* rock =
              static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(rockId))) {
        rock->TakeDamage(CVector3f::skZeroVector, 0.f);
        const TUniqueId touchedId = col->GetLastTouchedObject();
        const CGameProjectileMP1* projectile =
            TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(touchedId));
        if (projectile != nullptr && mThardusId != kInvalidUniqueId) {
          const CThardusMP1* thardus =
              static_cast< const CThardusMP1* >(GameLogicMP1(mgr).ObjectById(mThardusId));
          if (thardus != nullptr) {
            if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() !=
                    CPlayerStateMP1::kPV_Thermal ||
                (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() ==
                     CPlayerStateMP1::kPV_Thermal &&
                 thardus->GetThermalFlashState() != 3)) {
              AddParticleEffect(mgr, x864_, projectile->GetTranslation(),
                                GetModelData()->GetScale(), 0);
            }
            ProcessSoundEvent(x898_, 0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector,
                              projectile->GetAudioEmitterTransform().GetTranslation(),
                              GetAreaId().Value(), mgr, kTU_No);
          }
        }
      }
    }
    break;
  case kSM_Touched:
    if (CCollisionActorMP1* col =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      const TUniqueId touchedId = col->GetLastTouchedObject();
      if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(GameLogicMP1(mgr).ObjectById(touchedId))) {
        if (mCurDamageRemTime <= 0.f) {
          GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                        GetContactDamage(),
                                        NStateManagerLogicDefaults::default_damage_filter(),
                                        NStateManagerLogicDefaults::default_knockback_dir(),
                                        rstl::optional_object< CVector3f >(), true);
          mCurDamageRemTime = mDamageWaitTime;
          if (GameLogicMP1(mgr).GetPlayer()->GetFrozenState()) {
            GameLogicMP1(mgr).GetPlayer()->BreakFrozenState(mgr);
          }
        }

        const uint count = mCollisionActorMgr->GetNumCollisionActors();
        TUniqueId rockId = kInvalidUniqueId;
        for (uint i = 0; i < count; ++i) {
          if (mCollisionActorMgr->GetCollisionDescFromIndex(i).mActorId == uid) {
            rockId = mDestroyableRocks[i];
            break;
          }
        }
        if (rockId != kInvalidUniqueId) {
          CEntityMP1* rock = GameLogicMP1(mgr).ObjectById(rockId);
          if (rock != nullptr && rock->GetActive()) {
            rock->SetActive(false);
            col->SetActive(false);
            ++mRocksDestroyed;
          }
        }
      }
    }
    break;
  case kSM_Activate:
    SetChildrenActive(mgr, true);
    break;
  case kSM_Deactivate:
    SetChildrenActive(mgr, false);
    break;
  case kSM_SuspendedMove:
    if (mCollisionActorMgr.get() != nullptr) {
      mCollisionActorMgr->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
}

void CThardusRockProjectileMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  if (CThardusMP1* thardus =
          static_cast< CThardusMP1* >(GameLogicMP1(mgr).ObjectById(mThardusId))) {
    if (!thardus->CanLockOnToRockProjectiles(mgr)) {
      RemoveMaterial(kMT_Orbit, mgr);
      RemoveMaterial(kMT_Target, mgr);
      ModifyChildrenMaterial(mgr, kMM_Remove, kMT_Orbit);
      ModifyChildrenMaterial(mgr, kMM_Remove, kMT_Target);
    } else {
      AddMaterial(kMT_Orbit, mgr);
      AddMaterial(kMT_Target, mgr);
      ModifyChildrenMaterial(mgr, kMM_Add, kMT_Orbit);
      ModifyChildrenMaterial(mgr, kMM_Add, kMT_Target);
    }
  }

  CPatternedMP1::Think(dt, mgr);
  mSpeed = mEnraged ? skEnragedMoveSpeedModifier : skMoveSpeedModifier;
  SetThermalFlags(kTF_Hot);
  mCollisionActorMgr->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  UpdateDestroyableRockPositions(mgr);
  UpdateDestroyableRockCollisionActors(mgr);
  if (mRocksDestroyed >= mDestroyableRocks.size()) {
    AddDeathEffects(mgr, GetTranslation());
    DeathDelete(mgr);
  }
}

void CThardusRockProjectileMP1::GetUp(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_NotReady;
    break;
  case kStateMsg_Update: {
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        GetTranslation(), CVector3f::skDownVector, 2.f, skSolidFilter);
    if (!result.IsValid()) {
      if (GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraId() ==
          GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetUniqueId()) {
        if (CCameraShakeDataMP1* shaker =
                GameLogicMP1(mgr).GetCameraManager()->CameraShaker(mCameraShakerId)) {
          shaker->ResetTime();
          shaker->SetTranslation(GetTranslation());
        } else {
          mCameraShakerId = GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
              mgr,
              CCameraShakeDataMP1::HardVertShakeDistance(skGroundShakeDuration, skGroundShakeAmount,
                                                         skMaxGroundShakeRadius, GetTranslation()),
              true, true);
        }
      }
    } else {
      const CEntityMP1* thardus = GameLogicMP1(mgr).ObjectById(mThardusId);
      if (thardus != nullptr && !x8b8_) {
        x8b8_ = true;
        const CVector3f position = result.GetPoint();
        AddParticleEffect(mgr, x884_, position, GetModelData()->GetScale(), 0);
        ProcessSoundEvent(NMP1AudioSounds::SFXtha_a_stoneup_00_oneshot, 0, 1.f, 0, 0.1f, 1000.f, 20,
                          127, CVector3f::skZeroVector, GetAudioEmitterTransform().GetTranslation(),
                          GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);
      }
    }

    switch (mAnimState) {
    case kAS_NotReady:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Getup) {
        mAnimState = kAS_Repeat;
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      }
      break;
    case kAS_Repeat:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
        mAnimState = kAS_Over;
      }
      break;
    }
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusRockProjectileMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update: {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusRockProjectileMP1::LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    x844_ = true;
    break;
  case kStateMsg_Update: {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f delta = aimPos - GetTranslation();
    if (x85c_ && delta.MagSquared() > x860_ * x860_) {
      x850_ = mSteeringBehaviors.Arrival(*this, aimPos, 0.f);
      x85c_ = true;
    } else {
      x85c_ = false;
    }

    CVector3f move = x850_;
    const float radius = skJointInfoList[0].radius;
    const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
        GetTranslation(), CVector3f::skDownVector, 100.f, skSolidFilter);
    if (result.IsValid()) {
      const CVector3f& separation =
          mSteeringBehaviors.Separation(*this, result.GetPoint(), 2.f * radius);
      move = CVector3f(separation + x850_).AsNormalized();
    }
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, CVector3f::skZeroVector, 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusRockProjectileMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    SendScriptMsgs(kSS_MassiveDeath, mgr, kSM_None);
    CreateXDamageParticles(mgr);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CThardusRockProjectileMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update: {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(CVector3f::skZeroVector, delta.AsNormalized(), 1.f));
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

bool CThardusRockProjectileMP1::ShouldMove(CStateManager& mgr, float arg) { return mAiState >= 1; }

bool CThardusRockProjectileMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (GetStateMachineTime() > mAttackTime && mAiState != 3) {
    mAiState = 2;
    return true;
  }

  return false;
}

bool CThardusRockProjectileMP1::HitSomething(CStateManager& mgr, float arg) { return x7fc_; }

bool CThardusRockProjectileMP1::AnimOver(CStateManager& mgr, float arg) { return mAnimState == 3; }

bool CThardusRockProjectileMP1::Delay(CStateManager& mgr, float arg) {
  return GetStateMachineTime() > mDelayTime;
}

void CThardusRockProjectileMP1::InitializeCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(1);
  AddSphereCollisionList(skJointInfoList, 1, joints);
  mCollisionActorMgr.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, true));
  SetMaterialProperties(mCollisionActorMgr, mgr);

  const uint count = mCollisionActorMgr->GetNumCollisionActors();
  for (uint i = 0; i < count; ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionActorMgr->GetCollisionDescFromIndex(i);
    const TUniqueId colId = desc.mActorId;
    const TUniqueId rockId = mDestroyableRocks[i];
    const CDestroyableRockMP1* rock =
        static_cast< const CDestroyableRockMP1* >(GameLogicMP1(mgr).GetObjectById(rockId));
    if (rock != nullptr) {
      if (CCollisionActorMP1* col =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(colId))) {
        col->SetDamageVulnerability(*rock->GetDamageVulnerability());
        *col->HealthInfo(mgr) = *rock->GetHealthInfo(mgr);
      }
    }
  }
}

void CThardusRockProjectileMP1::SetMaterialProperties(
    rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >& colMgr,
    CStateManager& mgr) {
  for (uint i = 0; i < colMgr->GetNumCollisionActors(); ++i) {
    const TUniqueId id = colMgr->GetCollisionDescFromIndex(i).mActorId;
    CActorMP1* actor = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(id));
    if (actor != nullptr) {
      actor->AddMaterial(kMT_ScanPassthrough, mgr);
      CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
      CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
      include.Add(actor->GetMaterialFilter().GetIncludeList());
      exclude.Add(actor->GetMaterialFilter().GetExcludeList());
      actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    }
  }
}

void CThardusRockProjectileMP1::AddSphereCollisionList(
    const CPatternedCollisionUtilsMP1::SSphereJointInfo* info, int count,
    rstl::vector< SJointCollisionDescriptionMP1 >& list) {
  const CAnimDataMP1* animData = GetModelData()->GetAnimationData();
  for (int i = 0; i < count; ++i) {
    const CSegId seg = animData->GetLocatorSegId(rstl::string_l(info[i].name));
    if (seg != CSegId()) {
      const SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
          seg, info[i].radius, rstl::string_l(info[i].name), 0.001f);
      list.push_back(desc);
    }
  }
}

void CThardusRockProjectileMP1::UpdateDestroyableRockPositions(CStateManager& mgr) {
  const uint count = mDestroyableRocks.size();
  const CTransform4f& transform = GetTransform();
  const CVector3f& scale = GetModelData()->GetScale();
  for (uint i = 0; i < count; ++i) {
    const CTransform4f localXf = GetModelData()->GetAnimationData()->GetLocatorTransform(
        rstl::string_l(skJointInfoList[i].name));
    const TUniqueId id = mDestroyableRocks[i];
    if (CActorMP1* rock = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      rock->SetTransform(transform * (CTransform4f::Scale(scale) * localXf));
    }
  }
}
static bool IsTouchingWall(const CCollisionInfoList& list, TPhysicsObjectId id) {
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    if (impact.GetOtherContact(id).GetMaterial().GetOrientation() == NCollisionMaterial::kCO_Wall) {
      return true;
    }
  }
  return false;
}

void CThardusRockProjectileMP1::UpdateDestroyableRockCollisionActors(CStateManager& mgr) {
  const uint count = mCollisionActorMgr->GetNumCollisionActors();
  for (uint i = 0; i < count; ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionActorMgr->GetCollisionDescFromIndex(i);
    CCollisionActorMP1* col =
        TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(desc.mActorId));
    if (col != nullptr && col->GetActive()) {
      CDestroyableRockMP1* rock =
          static_cast< CDestroyableRockMP1* >(GameLogicMP1(mgr).ObjectById(mDestroyableRocks[i]));
      if (rock != nullptr) {
        col->SetDamageVulnerability(
            *static_cast< const CDestroyableRockMP1* >(rock)->GetDamageVulnerability());
        const CHealthInfoMP1* health = col->HealthInfo(mgr);
        *rock->HealthInfo(mgr) = *health;
        const bool wallsOnly = x85c_ && mAiState != kPS_Three;
        CCollisionInfoList list;
        bool collided = NCollisionMP1::DetectStaticCollision(
            mgr, col->GetCollisionPrimitive(), col->GetTransform(),
            wallsOnly ? skAnyFilter : skSolidFilter, list);
        if (wallsOnly) {
          collided = list.GetCount() != 0 &&
                     IsTouchingWall(list, col->GetCollisionPrimitive()->GetPhysicsObjectId());
        }
        if (health->GetHP() <= 0.f || (collided && x844_)) {
          rock->SetActive(false);
          col->SetActive(false);
          ++mRocksDestroyed;
          if (health->GetHP() <= 0.f) {
            x8b9_ = true;
          }
        }
      }
    }
  }
}

void CThardusRockProjectileMP1::SetChildrenActive(CStateManager& mgr, bool active) {
  const int rockCount = mDestroyableRocks.size();
  for (uint i = 0; i < rockCount; i++) {
    const TUniqueId rockId = mDestroyableRocks[i];
    const TUniqueId colId = mCollisionActorMgr->GetCollisionDescFromIndex(i).mActorId;
    CEntityMP1* rockAct = GameLogicMP1(mgr).ObjectById(rockId);
    if (!rockAct) {
      continue;
    }
    CEntityMP1* colAct = GameLogicMP1(mgr).ObjectById(colId);
    if (!colAct) {
      continue;
    }

    rockAct->SetActive(active);
    colAct->SetActive(active);
  }
}

void CThardusRockProjectileMP1::ModifyChildrenMaterial(
    CStateManager& mgr, CThardusRockProjectileMP1::EModifyMaterial modify,
    EMaterialTypesMP1 material) {
  const int rockCount = mDestroyableRocks.size();
  for (uint i = 0; i < rockCount; i++) {
    TUniqueId rockId = mDestroyableRocks[i];
    TUniqueId colId = mCollisionActorMgr->GetCollisionDescFromIndex(i).mActorId;

    CActorMP1* rockAct = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(rockId));

    if (!rockAct) {
      continue;
    }
    CActorMP1* colAct = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(colId));
    if (!colAct) {
      continue;
    }
    switch (modify) {
    case kMM_Add:
      rockAct->AddMaterial(material, mgr);
      colAct->AddMaterial(material, mgr);
      break;
    case kMM_Remove:
      rockAct->RemoveMaterial(material, mgr);
      colAct->RemoveMaterial(material, mgr);
      break;
    }
  }
}

void CThardusRockProjectileMP1::Render(const CStateManager& mgr) const {
  CPatternedMP1::Render(mgr);
}

void CThardusRockProjectileMP1::AddGravity(CStateManager& mgr) {
  SetVerticalMovement(false);
  Stop(mgr);
  SetConstantForceWR(mgr, CVector3f(0.f, -GetWeight(mgr) * skGravityModifier, 0.f));
  mAiState = 3;
}

void CThardusRockProjectileMP1::AddDeathEffects(CStateManager& mgr, const CVector3f& position) {
  if (mThardusId == kInvalidUniqueId) {
    return;
  }

  CThardusMP1* thardus = static_cast< CThardusMP1* >(GameLogicMP1(mgr).ObjectById(mThardusId));
  if (!thardus) {
    return;
  }

  AddParticleEffect(mgr, x874_, position, GetModelData()->GetScale(), 0);
  thardus->ShakeScreen(mgr, position, skScreenShakeAmount, skScreenShakeRadius,
                       skScreenShakeDuration);
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f diff = player->GetTranslation() - GetTranslation();
  const float radius = GetModelData()->GetScale().GetX() * skExplosionRadius;

  if (diff.MagSquared() < radius * radius) {
    GameLogicMP1(mgr).ApplyDamage(
        mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
        CDamageInfoMP1(CWeaponModeMP1(kWT_AI), GetContactDamage().GetDamage() * 0.5f, radius,
                       GetContactDamage().GetKnockBackPower() * 0.5f, CObjectId::Invalid(), 1.f,
                       CDataEnumValue::Invalid(), false),
        CMaterialFilterMP1::skPassEverything, diff.AsNormalized(),
        rstl::optional_object< CVector3f >(), true);
  }

  ProcessSoundEvent(x8a8_, 0, 1.f, 0, 0.1f, 1000.f, 20, 127, CVector3f::skZeroVector,
                    GetAudioEmitterTransform().GetTranslation(),
                    GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_No);

  if (x8b9_) {
    thardus->StartTimedThermalFlash(mgr, skThermalFlashFullTimeRockExplodes, *this);
    SendScriptMsgs(kSS_Zero, mgr, kSM_None);
  }
}

void CThardusRockProjectileMP1::AddParticleEffect(CStateManager& mgr, CObjectId particle,
                                                  const CVector3f& position, const CVector3f& scale,
                                                  int unk) {
  const rstl::string name = rstl::string_l("ROCK_PROJECTILE_EFFECT");
  CExplosionMP1GOC::CreateExplosionGameObject(
      mgr,
      NParticleUtilsMP1::build_gen_description(particle,
                                               GetOwnerGOC()->EntityGOC()->GetAreaAssetId()),
      *GetOwnerGOC()->EntityGOC()->GetArea(), name, CTransform4f(CMatrix3f::skIdentity, position),
      unk, scale, skEffectColor);
}
