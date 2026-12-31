#include "MetroidPrime/Components/CCreatureDespawnBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetableGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CRespawnGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureDespawnBehavior.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skSE_DespawnStarted = {0xe9b13e95}; // guess

const NScriptMsg::EScriptEvent CCreatureDespawnBehaviorGOC::skSE_DespawnEnded = {0x2b913997};

COMPONENT_CASTS_SOURCE(CCreatureDespawnBehaviorGOC, 0x52bfd9ad)

CCreatureDespawnBehaviorGOC::CCreatureDespawnBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mRespawnId(kInvalidUniqueId)
, x58_(0)
, mVariation(NCreaturePasDefs::EDespawnVariation(1))
, mShouldDespawn(false)
, mDespawning(false)
, mDespawned(false)
, mHasComponents(false) {}

COMPONENT_TYPE_SOURCE(CCreatureDespawnBehaviorGOC, 0x52bfd9ad)

void CCreatureDespawnBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x94457d4c:
    OnAction_Despawn(mgr, msg);
    break;
  }
}

void CCreatureDespawnBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureDespawnBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureDespawnBehaviorGOC::OnAction_Despawn(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mShouldDespawn = 1;
  }
}

void CCreatureDespawnBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  CacheComponentIds();
  if (!mHasComponents) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureDespawnBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureTargetableGOC* const targetable =
          FindComponent< CCreatureTargetableGOC >(mgr, entity, kGOC_CreatureTargetable)) {
    targetable->ConnectIsTargetable({this, &CCreatureDespawnBehaviorGOC::IsTargetable});
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureDespawnBehaviorGOC::Reset});
  }
}

void CCreatureDespawnBehaviorGOC::CacheComponentIds() {
  const CEntityGOC* const entity = EntityGOC();
  mHasComponents = true;
  mAnimationControllerId = entity->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    mHasComponents = false;
  }
  mRespawnId = entity->GetFirstComponentByComponentType(EGOComponentType(kGOC_Respawn));
}

void CCreatureDespawnBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ShouldStartDespawn"), {this, &CCreatureDespawnBehaviorGOC::ShouldStartDespawn}},
      {FSM_NAME("ShouldPlayDespawnAnimation"), {this, &CCreatureDespawnBehaviorGOC::ShouldPlayDespawnAnimation}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DespawnStarted"), {this, &CCreatureDespawnBehaviorGOC::DespawnStarted}},
      {FSM_NAME("DespawnEnded"), {this, &CCreatureDespawnBehaviorGOC::DespawnEnded}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Despawn"), {this, &CCreatureDespawnBehaviorGOC::Despawn}},
      {FSM_NAME("Despawned"), {this, &CCreatureDespawnBehaviorGOC::Despawned}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

const bool CCreatureDespawnBehaviorGOC::IsTargetable() const {
  return !mDespawning && !mDespawned;
}

void CCreatureDespawnBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Clear();
}

bool CCreatureDespawnBehaviorGOC::ShouldStartDespawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldDespawn;
}

bool CCreatureDespawnBehaviorGOC::ShouldPlayDespawnAnimation(CStateManager& mgr,
                                                             const CFSMProperties& properties) const {
  return Properties< SLdrCreatureDespawnBehavior >().x8_;
}

void CCreatureDespawnBehaviorGOC::DespawnStarted(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  QueueScriptMsgs(skSE_DespawnStarted, mgr);
}

void CCreatureDespawnBehaviorGOC::DespawnEnded(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  QueueScriptMsgs(skSE_DespawnEnded, mgr);
  FinalizeDespawn(mgr);
  if (Properties< SLdrCreatureDespawnBehavior >().x9_) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CCreatureDespawnBehaviorGOC::Despawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                          float dt) {
  if (msg == kFSM_Deactivate) {
    mDespawning = false;
  } else if (msg == kFSM_Activate) {
    mDespawning = true;
    if (CRespawnGOC* const respawn = RespawnGOC(mgr)) {
      respawn->RequestTimeAtDespawn(mgr, GetUniqueId());
    }
  }
  AnimController(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureDespawnBehaviorGOC::Despawned(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                            float dt) {
  if (msg == kFSM_Activate) {
    mDespawned = true;
  } else if (msg == kFSM_Deactivate) {
    mDespawned = false;
  }
}

NGeneration::EResetResult
CCreatureDespawnBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  CacheComponentIds();
  if (!mHasComponents) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    Clear();
  }
  return NGeneration::EResetResult(0);
}

CAnimationControllerGOC* CCreatureDespawnBehaviorGOC::AnimController(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAnimationControllerId));
}

CRespawnGOC* CCreatureDespawnBehaviorGOC::RespawnGOC(CStateManager& mgr) const {
  return CRespawnGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRespawnId));
}

const CRespawnGOC* CCreatureDespawnBehaviorGOC::GetRespawnGOC(CStateManager& mgr) const {
  return RespawnGOC(mgr);
}

void CCreatureDespawnBehaviorGOC::FinalizeDespawn(CStateManager& mgr) {
  for (const TFinalizeDespawnCallback& callback : mFinalizeDespawn) {
    callback(mgr);
  }
  if (CRespawnGOC* const respawn = RespawnGOC(mgr)) {
    respawn->DoneWithRespawn(GetUniqueId());
  }
}

void CCreatureDespawnBehaviorGOC::ConnectFinalizeDespawn(const TFinalizeDespawnCallback& callback) {
  rstl::reserve_more(mFinalizeDespawn, 1);
  mFinalizeDespawn.push_back(callback);
}

void CCreatureDespawnBehaviorGOC::SetDespawnVariation(NCreaturePasDefs::EDespawnVariation variation) {
  mVariation = variation;
}

CCreatureDespawnBehaviorGOC::~CCreatureDespawnBehaviorGOC() {}

inline void CCreatureDespawnBehaviorGOC::Clear() {
  x58_ = 0;
  mVariation = NCreaturePasDefs::EDespawnVariation(1);
  mShouldDespawn = false;
  mDespawning = false;
  mDespawned = false;
}

COMPONENT_CONSTRUCT(CCreatureDespawnBehaviorGOC)
COMPONENT_SIZE(CCreatureDespawnBehaviorGOC)
