#include "MetroidPrime/Components/CActorInteractionGOC.hpp"

#include "MetroidPrime/CDamageInfo.hpp"

// Nothing uses it, but the game makes it at startup as well.
static const CDamageInfo skNoDamage;

COMPONENT_CASTS_SOURCE(CActorInteractionGOC, 0xc7b43da6)

COMPONENT_TYPE_SOURCE(CActorInteractionGOC, 0xc7b43da6)

COMPONENT_INTERFACE_SOURCE(CActorInteractionGOC, 0xc7b43da6)

void CActorInteractionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CActorInteractionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CActorInteractionGOC::CActorInteractionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mUpdateConditionsForSpecificGame() {}

CActorInteractionGOC::~CActorInteractionGOC() {}

void CActorInteractionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAdapter = rstl::ncrc_ptr< IActorInteractionAdapter >();
}

void CActorInteractionGOC::Configure(const rstl::ncrc_ptr< IActorInteractionAdapter >& adapter) { mAdapter = adapter; }

CContactResult CActorInteractionGOC::ProcessContact(CStateManager& mgr, const CContactResult& a,
                                                    const CContactResult& b) {
  if (mAdapter.get() != nullptr) {
    return mAdapter->ProcessContact(mgr, a, b);
  }
  return CContactResult::None();
}

void CActorInteractionGOC::UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity,
                                            IRulesConditions& conditions) const {
  if (mAdapter.get() != nullptr) {
    mAdapter->UpdateConditions(mgr, entity, conditions);
    if (mUpdateConditionsForSpecificGame) {
      mUpdateConditionsForSpecificGame(mgr, entity, conditions);
    }
  }
}

bool CActorInteractionGOC::IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const {
  return mAdapter.get() != nullptr && mAdapter->IsValidForCompositeBoundsCheck(mgr, bounds);
}

void CActorInteractionGOC::ConnectUpdateConditionsForSpecificGame(const TUpdateConditionsCallback& callback) {
  mUpdateConditionsForSpecificGame = callback;
}

NGeneration::EResetResult CActorInteractionGOC::ResetForGeneration(CStateManager& mgr,
                                                                   const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CActorInteractionGOC)
COMPONENT_SIZE(CActorInteractionGOC)
