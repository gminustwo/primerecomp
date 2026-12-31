#include "MetroidPrime/Enemies/CBloodFlowerMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CTargetableProjectileMP1GOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CTargetableProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

static const char* const kMouthLctrName = "LCTR_FLOFLOWER";
static const char* sFireEffects[3] = {"Fire1", "Fire2", "Fire3"};

inline rstl::string GetMouthLocatorName() { return rstl::string_l(kMouthLctrName); }
CBloodFlowerMP1::CBloodFlowerMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                 const CTransform4f& xf, const CModelDataMP1& mData,
                                 const CPatternedInfoMP1& pInfo, CObjectId podEffectDescId,
                                 CObjectId projectileDescId, const CActorParametersMP1& actParams,
                                 CObjectId wpscId2, const CDamageInfoMP1& dInfo1,
                                 const CDamageInfoMP1& projectileDamage,
                                 const CDamageInfoMP1& podDamage, CObjectId partId2,
                                 CObjectId partId3, CObjectId partId4, float f1,
                                 CObjectId visorParticle, CObjectId visorSfx)
: CPatternedMP1(kPA_BloodFlower, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParams, CKnockBackMgrMP1::kCS_Medium)
, mParticleData(mgr)
, mPodEffectDescription(NParticleUtilsMP1::build_gen_description(
      podEffectDescId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mPodEffect(NParticleUtilsMP1::elementgen_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), mPodEffectDescription,
      NParticleUtilsMP1::build_params(mgr, *Area(), &info, mParticleData.mData)))
, mProjectileDesc(NParticleUtilsMP1::build_weapon_description(
      projectileDescId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mCurAttackTime(0.f)
, mProjectileOffset(0.f)
, mProjectileState(0)
, mProjectileInfo(wpscId2, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), dInfo1)
, x880_(0.f)
, mProjectileDelay(0.f)
, mLeashTime(0.f)
, mVisorSfx(visorSfx)
, mEffectState(0)
, mProjectileDamage(projectileDamage)
, mPodDamage(podDamage)
, x91c_(f1)
, x920_(partId2)
, x930_(partId3)
, x940_(partId4) {
  const CTransform4f locatorTransform = GetLocatorTransform(rstl::string_l(kMouthLctrName));
  const CVector3f modelScale = GetModelData()->GetScale();
  mProjectileOffset = modelScale.GetX() * locatorTransform.GetTranslation().GetY();
  mPodEffect->SetParticleEmission(false, CParticleGen::kR_Yes);
  NParticleUtilsMP1::elementgen_set_orientation(*mPodEffect, xf.GetRotation());
  NParticleUtilsMP1::elementgen_set_global_translation(*mPodEffect, xf.GetTranslation());
  NParticleUtilsMP1::elementgen_set_global_scale(*mPodEffect, modelScale);
  mProjectileDesc.Lock();
  mProjectileInfo.Token().Lock();
  KnockBackCtrl().EnableKnockBackPhysics(false);
  if (visorParticle != gkInvalidAssetId) {
    mVisorParticle = NParticleUtilsMP1::build_gen_description(
        visorParticle, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  }
}

CBloodFlowerMP1::~CBloodFlowerMP1() {}

void* CBloodFlowerMP1::TypesMatch(int type) const {
  if (type == kTI_CBloodFlowerMP1) {
    return const_cast< CBloodFlowerMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CBloodFlowerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    BodyCtrl()->Activate(mgr);
    x880_ = GetHealthInfo(mgr)->GetHP();
  } break;
  case kSM_Damage: {
    if (GetBodyCtrl()->IsFrozen()) {
      BodyCtrl()->BeginUnFreeze();
    }
    ResetShotTimer(mgr);
    UpdateFire(mgr);
  } break;
  }
}

CProjectileInfoMP1* CBloodFlowerMP1::ProjectileInfo() { return &mProjectileInfo; }

void CBloodFlowerMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    SetWasHit(false);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    mLeashTime = 0.f;
    break;
  }
}

void CBloodFlowerMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    break;
  case kStateMsg_Update:
    // the nearer the player, the sooner it goes
    if (mFadeToDeath) {
      static float sMaxDistSq = 100.f;
      static float sInvMaxDist = 1.f / 10.f;
      const float distSq =
          (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared();
      if (distSq < sMaxDistSq) {
        const float alpha = CMath::SqrtF(distSq) * sInvMaxDist * 9.666667f - 10.f;
        if (alpha < mAlphaDelta) {
          mAlphaDelta = alpha;
        }
      }
    }
    break;
  }
}

void CBloodFlowerMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetAnimationState(kAS_Ready);
    ResetShotTimer(mgr);
    break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_LoopReaction, &CPatternedMP1::TryLoopedReaction, 0);
    if (BodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveAimCmdMP1());
    }
    mCurAttackTime += arg;
    CVector3f diff = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    rstl::swap(diff[1], diff[2]);
    const CVector3f target = GetTransform().TransposeRotate(diff);
    BodyCtrl()->CommandMgr().DeliverAdditiveTargetVector(target);
  } break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

void CBloodFlowerMP1::BulbAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCProjectileAttackCmdMP1(
        pas::kS_Zero, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), true));
    mProjectileState = 1;
  } break;
  case kStateMsg_Update:
    if (BodyCtrl()->GetCurrentStateId() == pas::kAS_ProjectileAttack) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CBloodFlowerMP1::TriggerPodSteam(CStateManager& mgr, bool activate) const {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const EScriptObjectMessage msg = activate ? kSM_Activate : kSM_Deactivate;
  for (rstl::vector< SConnection >::const_iterator conn = GetConnectionList().begin();
       conn != GetConnectionList().end(); ++conn) {
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(conn->mTarget);
    if (ids.HasNext()) {
      if (CScriptTriggerMP1* trigger =
              TCastToPtr< CScriptTriggerMP1 >(gameLogic.ObjectById(ids.GetNext()))) {
        gameLogic.DeliverScriptMsg(trigger, GetUniqueId(), msg);
      }
    }
  }
}

void CBloodFlowerMP1::PodAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    BodyCtrl()->CommandMgr().DeliverCmd(CBCMeleeAttackCmdMP1(pas::kS_Zero));
    mProjectileState = 2;
    mPodEffect->SetParticleEmission(true, CParticleGen::kR_Yes);
    TriggerPodSteam(mgr, true);
    break;
  case kStateMsg_Update:
    if (TooClose(mgr, 0.f)) {
      GameLogicMP1(mgr).ApplyDamage(
          mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
          mPodDamage.MakeScaledForTime(arg), NStateManagerLogicDefaults::default_damage_filter(),
          NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
          true);
    }
    break;
  case kStateMsg_Deactivate:
    mPodEffect->SetParticleEmission(false, CParticleGen::kR_Yes);
    TriggerPodSteam(mgr, false);
    BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(CVector3f::skZeroVector, pas::kS_One));
    break;
  }
}

bool CBloodFlowerMP1::Leash(CStateManager& mgr, float p2) {
  return mLeashTime > GetPlayerLeashTime();
}

bool CBloodFlowerMP1::ShouldTurn(CStateManager& mgr, float arg) {
  if (TooClose(mgr, 0.f)) {
    return false;
  }

  CVector3f frontVec = GetTransform().GetColumn(2);
  CVector3f diff = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  frontVec.SetY(0.f);
  frontVec.Normalize();
  diff.SetY(0.f);
  diff.Normalize();

  return CVector3f::Dot(frontVec, diff) < 0.996f;
}

bool CBloodFlowerMP1::ShouldAttack(CStateManager& mgr, float p2) {
  if (TooClose(mgr, 0.f)) {
    return false;
  }

  if (mCurAttackTime > GetAverageAttackTime()) {
    float height = GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY();
    height += GameLogicMP1(mgr).GetPlayer()->GetEyeHeight();

    const float projectileOffset = GetTranslation().GetY() + x91c_ + mProjectileOffset;
    ResetShotTimer(mgr);
    if (height < projectileOffset) {
      return true;
    }
  }
  return false;
}

void CBloodFlowerMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  bool skipCall = false;
  switch (type) {
  case kUE_Delete: {
    if (mEffectState > 0) {
      TurnEffectsOff(mEffectState <= 3 ? mEffectState - 1 : 2, mgr);
    }
    break;
  }
  case kUE_Projectile: {
    switch (mProjectileState) {
    case 1: {
      if (mProjectileDelay <= 0.f) {
        LaunchPollenProjectile(GetLctrTransform(node), mgr, x91c_, 5);
        mProjectileState = 0;
        mProjectileDelay = 0.5f;
      }
    } break;
    case 2: {
    } break;
    default:
      break;
    }
    skipCall = true;
    break;
  }
  default:
    break;
  }

  if (!skipCall) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CBloodFlowerMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  CPatternedMP1::Think(dt, mgr);
  mPodEffect->Update(dt, NParticle::TUpdateFlags(1));
  if (mProjectileDelay > 0.f) {
    mProjectileDelay -= dt;
  }
  mLeashTime += dt;
}

void CBloodFlowerMP1::Render(const CStateManager& mgr) const {
  CPatternedMP1::Render(mgr);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mPodEffect,
                                     1.f);
}

void CBloodFlowerMP1::ResetShotTimer(CStateManager& mgr) {
  const float rnd = -Area()->Random().Float();
  mCurAttackTime = mAttackTimeVariation * rnd;
}

EWeaponCollisionResponseTypes CBloodFlowerMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                        const CVector3f& position,
                                                                        const CVector3f& direction,
                                                                        const CWeaponModeMP1& mode,
                                                                        int attrib) const {
  return GetDamageVulnerability()->WeaponHurts(mode, CDamageVulnerabilityMP1::kRD_No)
             ? kWCR_Unknown29
             : kWCR_Unknown93;
}

CTargetableProjectileMP1*
CBloodFlowerMP1::CreateArcProjectile(CStateManager& mgr, const TToken< CWeaponDescription >& desc,
                                     const CTransform4f& xf, const CDamageInfoMP1& damage,
                                     TUniqueId uid) {
  if (mProjectileDesc.TryToCache()) {
    const TUniqueId projId = CTargetableProjectileMP1GOC::CreateTargetableProjectileGameObject(
        true, mgr, GetAreaId(), desc, kWT_AI, xf, kMT_Character, damage, mProjectileDamage,
        GetUniqueId(), mProjectileDesc, uid, CWeaponMP1::kPA_None, mVisorParticle, mVisorSfx,
        false);
    CTargetableProjectileMP1* proj =
        TCastToPtr< CTargetableProjectileMP1 >(GameLogicMP1(mgr).ObjectById(projId));

    if (proj && GameLogicMP1(mgr).GetPlayer()->GetOrbitTargetId() == GetUniqueId()) {
      GameLogicMP1(mgr).GetPlayer()->SetAimTargetId(projId);
      GameLogicMP1(mgr).GetPlayer()->SetOrbitTargetId(projId, mgr);
    }

    return proj;
  }
  return nullptr;
}

void CBloodFlowerMP1::UpdateFire(CStateManager& mgr) {
  switch (mEffectState) {
  case 0:
    TurnEffectsOn(0, mgr);
    break;
  case 1:
    TurnEffectsOff(0, mgr);
    TurnEffectsOn(1, mgr);
    break;
  case 2:
    TurnEffectsOff(1, mgr);
    TurnEffectsOn(2, mgr);
    break;
  }

  mEffectState++;
}

void CBloodFlowerMP1::TurnEffectsOn(int effectIndex, CStateManager& mgr) const {
  AnimationData()->SetEffectState(rstl::string_l(sFireEffects[effectIndex]), true, mgr);
}

void CBloodFlowerMP1::TurnEffectsOff(int effectIndex, CStateManager& mgr) const {
  AnimationData()->SetEffectState(rstl::string_l(sFireEffects[effectIndex]), false, mgr);
}

void CBloodFlowerMP1::Touch(CActorMP1& p1, CStateManager& mgr) {}
void CBloodFlowerMP1::LaunchPollenProjectile(const CTransform4f& xf, CStateManager& mgr,
                                             float height, int maxProjectiles) {
  static float sProjectileTickPeriod = CProjectileWeapon::GetTickTime();
  CProjectileInfoMP1* projInfo = ProjectileInfo();

  if (!projInfo->Token().TryToCache()) {
    return;
  }
  if (!GameLogicMP1(mgr).CanCreateProjectile(GetUniqueId(), kWT_AI, maxProjectiles)) {
    return;
  }

  const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  const CVector3f& xfTranslation = xf.GetTranslation();
  const float zDiff = xfTranslation.GetY() - aimPos.GetY();
  const float rise = zDiff > 0.f ? height : -zDiff + height;
  if (zDiff > 0.f) {
    height = zDiff + height;
  }
  const float riseTime = CMath::SqrtF(2.f * rise / 4.905f);
  const float flightTime = riseTime + CMath::SqrtF(2.f * height / 4.905f);
  const float invTime = 1.f / flightTime;
  const CVector3f& position = xf.GetTranslation();
  const CVector3f velocity(invTime * (aimPos.GetX() - position.GetX()),
                           2.4525f * flightTime + (-zDiff / flightTime),
                           invTime * (aimPos.GetZ() - position.GetZ()));
  const CTransform4f projXf = CTransform4f::Translate(position);

  CTargetableProjectileMP1* proj = CreateArcProjectile(
      mgr, ProjectileInfo()->Token(), projXf, ProjectileInfo()->GetDamage(), kInvalidUniqueId);

  if (!proj) {
    return;
  }
  CProjectileWeaponMP1& wp = proj->Projectile();
  wp.SetVelocity(sProjectileTickPeriod * velocity);
  wp.SetGravity(sProjectileTickPeriod * CVector3f(-0.f, -4.905f, 0.f));
}
