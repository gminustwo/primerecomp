#include "MetroidPrime/Components/CHealthPhasesGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealthPhases.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_PhaseAdvanced = {0xa77f35c6};
static const NScriptMsg::EScriptEvent skSE_PhaseReached = {0x5bbfe7c1};
static const ETypedefInterfaceType skPhaseCriteria = ETypedefInterfaceType(0x0ceae520);
static const EGOComponentType skCreatureHealth = EGOComponentType(-0x7eae668a);
static const EGOComponentType skAnimationController = EGOComponentType(-0x435f8709);
static const EGOComponentType skFSMController = EGOComponentType(-0x7093b897);
static const EGOComponentType skResetObject = EGOComponentType(0x7db10f4c);
static const int skAdvancePhases = 0x4e41; // an event in animations

COMPONENT_CASTS_SOURCE(CHealthPhasesGOC, 0xe7c5ba34)

CHealthPhasesGOC::CHealthPhasesGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mCreatureHealthId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mCurrentPhase(1)
, mTotalHealth(1.f) {}

COMPONENT_TYPE_SOURCE(CHealthPhasesGOC, 0xe7c5ba34)

COMPONENT_INTERFACE_SOURCE(CHealthPhasesGOC, 0xe7c5ba34)

void CHealthPhasesGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CHealthPhasesGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CHealthPhasesGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CHealthPhasesGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CHealthPhasesGOC::~CHealthPhasesGOC() {}

void CHealthPhasesGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
  InitializeHealth(mgr);
}

bool CHealthPhasesGOC::CacheRequiredComponents() {
  mCreatureHealthId = EntityGOC()->GetFirstComponentByComponentType(skCreatureHealth);
  const bool found = mCreatureHealthId != kInvalidUniqueId;
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(skAnimationController);
  return found;
}

void CHealthPhasesGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const_cast< CCreatureHealthGOC* >(GetCreatureHealthComponent(mgr))
      ->ConnectAdjustDamageResult({this, &CHealthPhasesGOC::AdjustDamageResult}, CCreatureHealthGOC::kADRP_Unknown0);
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), skFSMController)) {
    controller->ConnectConnectFSM({this, &CHealthPhasesGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), skResetObject)) {
    reset->ConnectReset({this, &CHealthPhasesGOC::Reset});
  }
}

void CHealthPhasesGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))) {
    controller->UserEventRouter().AddHandler(skAdvancePhases, {this, &CHealthPhasesGOC::HandleSetHealthPhaseToDesired});
  }
}

void CHealthPhasesGOC::InitializeHealth(CStateManager& mgr) {
  mTotalHealth = 0.f;
  for (const SLdrHealthPhase& phase : Properties< SLdrHealthPhases >().x8_) {
    mTotalHealth += phase.x0_;
  }
  const_cast< CCreatureHealthGOC* >(GetCreatureHealthComponent(mgr))->SetHealth(mgr, mTotalHealth, false);
}

void CHealthPhasesGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mCurrentPhase = 1;
  InitializeHealth(mgr);
}

const NCommonFunctors::EChainResult CHealthPhasesGOC::AdjustDamageResult(const CStateManager& mgr,
                                                                         CDamageResult& result) {
  if (Properties< SLdrHealthPhases >().x30_) {
    // Never more than what is left of this phase.
    const CCreatureHealthGOC* const health = GetCreatureHealthComponent(mgr);
    const float damage = CMath::FastMin(GetHealthRemainingInCurrentPhase(mgr), result.mDamage);
    CDamageResult::EResult kind = result.mResult;
    if (kind == CDamageResult::kR_Killed && damage < health->GetHealth()) {
      kind = damage > 0.f ? CDamageResult::kR_Damaged : CDamageResult::kR_None;
    }
    result.mResult = kind;
    result.mDamage = damage;
  }
  return NCommonFunctors::EChainResult(0);
}

void CHealthPhasesGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HealthPhases_ShouldAdvancePhase"), {this, &CHealthPhasesGOC::ShouldAdvancePhase}},
  };
  machine.ConnectTriggers(triggers, 1);
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("HealthPhases_AdvancePhase"), {this, &CHealthPhasesGOC::AdvancePhase}},
  };
  machine.ConnectFunctions(functions, 1);
}

bool CHealthPhasesGOC::ShouldAdvancePhase(CStateManager& mgr, const CFSMProperties& properties) const {
  return ShouldAdvancePhase(mgr);
}

bool CHealthPhasesGOC::ShouldAdvancePhase(const CStateManager& mgr) const {
  const float remaining = GetHealthRemainingInCurrentPhase(mgr);
  return mCurrentPhase < Properties< SLdrHealthPhases >().x8_.size() && remaining <= 1e-05f;
}

void CHealthPhasesGOC::AdvancePhase(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  AdvanceHealthPhase(mgr);
}

void CHealthPhasesGOC::AdvanceHealthPhase(CStateManager& mgr) {
  const int count = Properties< SLdrHealthPhases >().x8_.size();
  if (mCurrentPhase >= count) {
    return;
  }
  mCurrentPhase = mCurrentPhase + 1 < count ? mCurrentPhase + 1 : count;
  for (const TPhaseAdvancedCallback& callback : mPhaseAdvancedCallbacks) {
    callback(mgr, mCurrentPhase);
  }
  QueueScriptMsgs(skSE_PhaseAdvanced, mgr);
  const SConnectionRange connections = GetConnectionRange(skSE_PhaseReached, skPhaseCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_ == mCurrentPhase) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
    }
  }
}

void CHealthPhasesGOC::ConnectPhaseAdvanced(const TPhaseAdvancedCallback& callback) {
  rstl::reserve_more(mPhaseAdvancedCallbacks, 1);
  mPhaseAdvancedCallbacks.push_back(callback);
}

const CCreatureHealthGOC* CHealthPhasesGOC::GetCreatureHealthComponent(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureHealthId));
}

const CAnimationControllerGOC* CHealthPhasesGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

float CHealthPhasesGOC::GetHealthRemainingInCurrentPhase(const CStateManager& mgr) const {
  const CCreatureHealthGOC* const health = GetCreatureHealthComponent(mgr);
  const TSLdrVector< SLdrHealthPhase >& phases = Properties< SLdrHealthPhases >().x8_;
  float later = 0.f;
  for (int i = mCurrentPhase; i < phases.size(); ++i) {
    later += phases[i].x0_;
  }
  return CMath::FastMax(health->GetHealth() - later, 0.f);
}

void CHealthPhasesGOC::HandleSetHealthPhaseToDesired(CStateManager& mgr, const CAnimUserNotify& notify) {
  while (ShouldAdvancePhase(mgr)) {
    AdvanceHealthPhase(mgr);
  }
}

COMPONENT_CONSTRUCT(CHealthPhasesGOC)
COMPONENT_SIZE(CHealthPhasesGOC)
