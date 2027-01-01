#include "MetroidPrime/ScriptObjects/CScriptContraptionMP1.hpp"

#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"
#include "MetroidPrime/Components/CFlameThrowerMP1GOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"

CScriptContraptionMP1::CScriptContraptionMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                             const CModelDataMP1& model, const CAABox& box,
                                             const CMaterialListMP1& materials, float mass, float zMomentum,
                                             const CHealthInfoMP1& health,
                                             const CDamageVulnerabilityMP1& vulnerability,
                                             const CActorParametersMP1& actor, CObjectId flameFxId,
                                             CObjectId flameFx2Id, CDamageInfoMP1 damage)
: CScriptActorMP1(info, xf, model, box, materials, mass, zMomentum, health, vulnerability, actor, false, 0, 1.f, false,
                  false, false, false, NActorMP1::kRSD_No, NActorMP1::kRD_No, false, false, false, 1.f, true)
, mFlameThrowerDesc(NParticleUtilsMP1::build_weapon_description_by_name("FlameThrower"))
, mFlameFxId(flameFxId)
, mFlameFx2Id(flameFx2Id)
, mDamage(damage)
, mReticleActor(kInvalidUniqueId)
, mReticleTimer(0.f) {}

CScriptContraptionMP1::~CScriptContraptionMP1() {}

CFlameThrowerMP1* CScriptContraptionMP1::CreateFlameThrower(const rstl::string& name, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = mFlames.begin(); it != mFlames.end(); ++it) {
    if (it->mName == name) {
      return static_cast< CFlameThrowerMP1* >(logic.ObjectById(it->mId));
    }
  }
  const CFlameInfoMP1 flame(6, 6, mFlameFxId, CObjectId::Invalid(), mFlameFx2Id, 20, 0.5f, 1.f, 1.f);
  const TUniqueId id = CFlameThrowerMP1GOC::CreateFlameThrowerGameObject(
      mgr, mFlameThrowerDesc, rstl::string_l("Contraption_Flame"), kWT_Plasma, flame, CTransform4f::skIdentity,
      kMT_CollisionActor, mDamage, GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(), CWeaponMP1::kPA_None,
      SPlayerFrozenStateDataShip1(), 0.f);
  mFlames.push_back(SFlameThrower(id, name));
  return static_cast< CFlameThrowerMP1* >(logic.ObjectById(id));
}

void CScriptContraptionMP1::SetupReticleCollision(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mReticleActor = CCollisionActorMP1GOC::CreateCollisionActorGameObject(true, mgr, GetTransform(), GetAreaId(),
                                                                        GetUniqueId(), CVector3f::skOneVector, 100000.f);
  if (CCollisionActorMP1* const actor = static_cast< CCollisionActorMP1* >(logic.ObjectById(mReticleActor))) {
    actor->SetDamageVulnerability(CDamageVulnerabilityMP1::sPassThruVulnerability);
    CMaterialFilterMP1 filter = actor->GetMaterialFilter();
    filter.ExcludeList().Add(kMT_Player);
    actor->SetMaterialFilter(mgr, filter);
    actor->MaterialList().Add(kMT_ProjectilePassthrough);
    actor->MaterialList().Add(kMT_Immovable);
    actor->SetTranslation(GetTransform().GetTranslation() + CVector3f(0.f, 7.4f, 0.f));
  }
}

void CScriptContraptionMP1::UpdateReticleCollision(float dt, CStateManager& mgr) {
  CCollisionActorMP1* const actor = TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mReticleActor));
  if (actor != nullptr && mReticleTimer > 0.f) {
    mReticleTimer -= dt;
    if (mReticleTimer <= 0.f) {
      actor->MaterialList().Add(kMT_ProjectilePassthrough);
    } else if (actor->MaterialList().HasMaterial(kMT_ProjectilePassthrough)) {
      actor->MaterialList().Remove(kMT_ProjectilePassthrough);
    }
  }
}

void CScriptContraptionMP1::Think(float dt, CStateManager& mgr) {
  CScriptActorMP1::Think(dt, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = mFlames.begin(); it != mFlames.end(); ++it) {
    CFlameThrowerMP1* const flame = static_cast< CFlameThrowerMP1* >(logic.ObjectById(it->mId));
    if (flame != nullptr && flame->GetActive()) {
      flame->UpdateFx(GetTransform() * GetScaledLocatorTransform(it->mName), dt, mgr);
    }
  }
  if (GetActive()) {
    UpdateReticleCollision(dt, mgr);
  }
}

inline void CScriptContraptionMP1::ResetFlames(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = mFlames.begin(); it != mFlames.end(); ++it) {
    CFlameThrowerMP1* const flame = static_cast< CFlameThrowerMP1* >(logic.ObjectById(it->mId));
    if (flame != nullptr && flame->GetParticlesActive()) {
      flame->Reset(mgr, false);
    }
  }
}

void CScriptContraptionMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  const bool wasActive = GetActive();
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Activate:
    if (CCollisionActorMP1* const actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(mReticleActor))) {
      actor->SetActive(true);
    }
    break;
  case kSM_Deactivate:
    if (CCollisionActorMP1* const actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(mReticleActor))) {
      actor->SetActive(false);
    }
    break;
  case kSM_Registered:
    AddMaterial(kMT_ScanPassthrough, mgr);
    break;
  case kSM_InitializedInArea:
    SetupReticleCollision(mgr);
    break;
  case kSM_Deleted:
    for (auto it = mFlames.begin(); it != mFlames.end();) {
      logic.DeleteObjectRequest(it->mId);
      it = mFlames.erase(it);
    }
    logic.DeleteObjectRequest(mReticleActor);
    break;
  case kSM_SetToZero:
    ResetFlames(mgr);
    break;
  case kSM_Touched:
    mReticleTimer = 0.1f;
    break;
  default:
    break;
  }
  CScriptActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (wasActive && !GetActive()) {
    ResetFlames(mgr);
    StopLoopedSounds();
  }
}

void CScriptContraptionMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                                            float dt) {
  switch (type) {
  case kUE_DamageOn: {
    CFlameThrowerMP1* const flame = CreateFlameThrower(node.GetLocatorNameCopy().GetString(), mgr);
    if (flame != nullptr && !flame->GetParticlesActive()) {
      flame->Fire(GetTransform(), mgr, false);
    }
    break;
  }
  case kUE_DamageOff: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = mFlames.begin(); it != mFlames.end(); ++it) {
      if (it->mName == rstl::string_l(node.GetLocatorName_cstr())) {
        CFlameThrowerMP1* const flame = static_cast< CFlameThrowerMP1* >(logic.ObjectById(it->mId));
        if (flame != nullptr && flame->GetParticlesActive()) {
          flame->Reset(mgr, false);
        }
      }
    }
    break;
  }
  default:
    CActorMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}
