#include "MetroidPrime/Enemies/CBurrowerMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

const CDamageVulnerabilityMP1 CBurrowerMP1::skBombVulnerability = CDamageVulnerabilityMP1(
    kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Normal, kVN_Normal, kVN_Deflect,
    kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect, kVN_Deflect,
    kVN_Deflect, kDT_None);

CBurrowerMP1::CBurrowerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                           const CActorParametersMP1& actParms, const CObjectId& jumpParticle,
                           const CObjectId& trailParticle, const CObjectId& projectile,
                           const CDamageInfoMP1& projectileDamage, const CObjectId& visorParticle,
                           CObjectId visorSfx, CObjectId deathExplosionParticle)
: CPatternedMP1(kPA_Burrower, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Small)
, mParticleData(mgr)
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mProjectileInfo(projectile, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), projectileDamage)
, mAttackTime(0.f)
, mLurkTimer(0.f)
, mInvulnDamageTime(0.f)
, mLastDestObj(kInvalidUniqueId)
, mVisorSfx(visorSfx)
, mDoFacePlayer(false)
, mInAir(false) {
  SetDrawShadow(false);
  EnableDualRenderMode();
  mProjectileInfo.Token().Lock();

  CEntityGOC* entity = info.GetOwner()->EntityGOC();
  const CObjectId& assets = entity->GetAreaAssetId();
  const rstl::ncrc_ptr< CSceneProxy >& scene = entity->GetArea()->GetSceneProxy();

  if (jumpParticle != gkInvalidAssetId) {
    const TLockedToken< CGenDescription > desc =
        NParticleUtilsMP1::build_gen_description(jumpParticle, assets);
    mJumpParticle.reset(
        NParticleUtilsMP1::build_elementgen_use_system_orientation_at_time_of_particle_creation(
            desc, scene,
            NParticleUtilsMP1::build_params(mgr, *Area(), &info, mParticleData.mData)));
    if (mJumpParticle.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_scale(*mJumpParticle, GetModelData()->GetScale());
      mJumpParticle->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }

  if (trailParticle != gkInvalidAssetId) {
    const TLockedToken< CGenDescription > desc =
        NParticleUtilsMP1::build_gen_description(trailParticle, assets);
    mTrailParticle.reset(NParticleUtilsMP1::elementgen_build(
        scene, desc, NParticleUtilsMP1::build_params(mgr, *Area(), &info, mParticleData.mData)));
    if (mTrailParticle.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_scale(*mTrailParticle, GetModelData()->GetScale());
      mTrailParticle->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }

  if (visorParticle != gkInvalidAssetId) {
    mVisorParticle.assign(rstl::move(*rstl::optional_object< TLockedToken< CGenDescription > >(
        NParticleUtilsMP1::build_gen_description(visorParticle, assets))));
  }

  if (deathExplosionParticle != gkInvalidAssetId) {
    mDeathExplosionParticle.assign(TCachedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(deathExplosionParticle, assets)));
    mDeathExplosionParticle->Lock();
  }
}

CBurrowerMP1::~CBurrowerMP1() {}

void* CBurrowerMP1::TypesMatch(int type) const {
  if (type == kTI_CBurrowerMP1) {
    return const_cast< CBurrowerMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CBurrowerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    BodyCtrl()->Activate(mgr);
    break;
  case kSM_InitializedInArea: {
    const auto logic = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
    mPathFindSearch.SetArea(logic->GetPathArea());
    TrySetupModernPathFindSearch(mgr);
    if (!CPatternedMP1::HasPatrolPath(mgr, 0.f)) {
      mTrailParticle.reset();
    }
    break;
  }
  case kSM_InvulnDamage:
    mInvulnDamageTime = 1.f;
    break;
  }
}

void CBurrowerMP1::Render(const CStateManager& mgr) const {
  if (mJumpParticle.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mJumpParticle,
                                       1.f);
  }
  if (mTrailParticle.get() != nullptr && GetParticleThermalHeat() != 1.f &&
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(),
                                       *mTrailParticle, GetParticleThermalHeat());
  }
  CPatternedMP1::Render(mgr);
}

void CBurrowerMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CPatternedMP1::Think(dt, mgr);
  if (mInvulnDamageTime > 0.f) {
    mInvulnDamageTime -= dt;
  }
  if (mDoFacePlayer) {
    CVector3f forward = GetTransform().GetColumn(2);
    CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    forward.SetY(0.f);
    forward.Normalize();
    toPlayer.SetY(0.f);
    toPlayer.Normalize();
    if (CVector3f::Dot(forward, toPlayer) < 0.9993f) {
      const CQuaternion rotation =
          CQuaternion::LookAt(CUnitVector3f(forward.GetX(), forward.GetY(), forward.GetZ()),
                              CUnitVector3f(toPlayer.GetX(), toPlayer.GetY(), toPlayer.GetZ()),
                              CRelAngle::FromDegrees(360.f * dt));
      RotateToOR(
          mgr,
          CQuaternion(rotation.GetScalar(), GetTransform().TransposeRotate(rotation.GetVector())),
          dt);
    }
  } else if (mAttackTime > 0.f) {
    mAttackTime -= dt;
  }
  if (mJumpParticle.get()) {
    mLurkTimer -= dt;
    if (!mInAir && mLurkTimer <= 0.f) {
      if (IsAlive()) {
        mJumpParticle->SetParticleEmission(true, CParticleGen::kR_Yes);
        NParticleUtilsMP1::elementgen_set_orientation(*mJumpParticle, GetTransform().GetRotation());
        NParticleUtilsMP1::elementgen_set_translation(*mJumpParticle, GetTranslation());
        NParticleUtilsMP1::
            elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(
                *mJumpParticle);
        NParticleUtilsMP1::elementgen_set_orientation(*mJumpParticle, CTransform4f::skIdentity);
        mJumpParticle->SetParticleEmission(false, CParticleGen::kR_Yes);
      }
      mLurkTimer = 0.1875f;
    }
    mJumpParticle->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mTrailParticle.get()) {
    if (IsAlive() && !mInAir) {
      NParticleUtilsMP1::elementgen_set_translation(*mTrailParticle, GetTranslation());
    }
    mTrailParticle->Update(dt, NParticle::TUpdateFlags(1));
  }
}

void CBurrowerMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mInAir = false;
    if (mTrailParticle.get()) {
      mTrailParticle->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mLastDestObj = mDestObj;
    break;
  }
  CPatternedMP1::Patrol(mgr, msg, arg);
}

void CBurrowerMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mDoFacePlayer = true;
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerate, 0);
    break;
  case kStateMsg_Deactivate:
    mDoFacePlayer = false;
    mInAir = true;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CBurrowerMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mDoFacePlayer = true;
    mInAir = true;
    if (mTrailParticle.get()) {
      mTrailParticle->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mAttackTime = Area()->Random().Float() * mAttackTimeVariation + mAverageAttackTime;
    mDoFacePlayer = false;
    mVerticalMovement = false;
    AddMaterial(kMT_GroundCollider, mgr);
    mMoveScale = CVector3f(1.f, 1.f, 1.f);
    break;
  }
}

void CBurrowerMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerate, 1);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    if (mTrailParticle.get()) {
      mInAir = false;
      mTrailParticle->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    break;
  }
}

void CBurrowerMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const TUniqueId dest = mLastDestObj != kInvalidUniqueId
                               ? mLastDestObj
                               : GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    mDestObj = dest;
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(dest))) {
      mDestPos = actor->GetTranslation();
      mInPosition = false;
      mReflectedDestPos = GetTranslation();
    }
    break;
  }
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CBurrowerMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mInAir = false;
    mLurkTimer = 0.1875f;
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

CProjectileInfoMP1* CBurrowerMP1::ProjectileInfo() { return &mProjectileInfo; }

void CBurrowerMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                   EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    const CVector3f aimPos = player.GetAimPosition(mgr, 0.f);
    const CVector3f gunPos = GetLctrTransform(node).GetTranslation();
    const CVector3f target =
        ProjectileInfo()->PredictInterceptPos(mgr, gunPos, aimPos, player, true, dt);
    LaunchProjectile(CTransform4f::LookAt(gunPos, target, CVector3f::skUpVector, 1.9073486e-06f),
                     mgr, 1, CWeaponMP1::kPA_None, false, mVisorParticle, mVisorSfx, false,
                     GetModelData()->GetScale(), true);
    handled = true;
    break;
  }
  case kUE_TakeOff:
    RemoveMaterial(kMT_GroundCollider, mgr);
    mVerticalMovement = true;
    SetMovementType(mgr, CPhysicsActorMP1::kMT_OffGround);
    mMoveScale = GetModelData()->GetScale();
    handled = true;
    break;
  case kUE_Landing:
    mVerticalMovement = false;
    AddMaterial(kMT_GroundCollider, mgr);
    mMoveScale = CVector3f(1.f, 1.f, 1.f);
    handled = true;
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

bool CBurrowerMP1::PathShagged(CStateManager& mgr, float arg) {
  switch (mPathFindSearch.OnPath(GetTranslation())) {
  case CPathFindSearchAdapterMP1::kR_InvalidArea:
    return true;
  default:
    return false;
  }
}

bool CBurrowerMP1::ShouldAttack(CStateManager& mgr, float arg) {
  if (mInvulnDamageTime <= 0.f) {
    return mAttackTime <= 0.f && GameLogicMP1(mgr).CanCreateProjectile(GetUniqueId(), kWT_AI, 1);
  }
  return false;
}

const CDamageVulnerabilityMP1* CBurrowerMP1::GetDamageVulnerability() const {
  if (mInAir != true) {
    return &skBombVulnerability;
  }
  return CAiMP1::GetDamageVulnerability();
}

const CDamageVulnerabilityMP1*
CBurrowerMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2, const CVector3f& p3,
                                     const CDamageInfoMP1& p4) const {
  if (mInAir != true) {
    return &skBombVulnerability;
  }
  return CAiMP1::GetDamageVulnerability();
}

void CBurrowerMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (GetActive() && mTrailParticle.get() != nullptr) {
    if (GetParticleThermalHeat() == 1.f ||
        GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_Thermal) {
      GameLogicMP1(mgr).AddParticleGen(*mTrailParticle, 0.f);
    }
  }
  CPatternedMP1::AddToRenderer(frustum, mgr);
}

void CBurrowerMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  if (IsAlive()) {
    CPatternedMP1::Death(mgr, direction, state);
    if (mTrailParticle.get()) {
      mTrailParticle->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
}

void CBurrowerMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    const CVector3f forward = GetTransform().GetColumn(2);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(-forward, forward, 1.f));
    break;
  }
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

const rstl::optional_object< TCachedToken< CGenDescription > >&
CBurrowerMP1::GetGibParticles() const {
  return mInAir ? mDeathExplosionParticle : CPatternedMP1::GetGibParticles();
}

CPathFindSearchAdapterMP1* CBurrowerMP1::GetSearchPath() { return &mPathFindSearch; }
