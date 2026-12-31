#include "MetroidPrime/Components/CToneSelectorHintGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skToneSelectorLink = {0xcf19afcb};

COMPONENT_CASTS_SOURCE(CToneSelectorHintGOC, 0x4adc88b7)

CToneSelectorHintGOC::CToneSelectorHintGOC(SGOComponentInfo& info) : IToneSelectorGOC(info) {}

COMPONENT_TYPE_SOURCE(CToneSelectorHintGOC, 0x4adc88b7)

void CToneSelectorHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CToneSelectorHintGOC::~CToneSelectorHintGOC() {}

void CToneSelectorHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameData()->RemoveToneSelectorHint(*this);
}

void CToneSelectorHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    mgr.GameData()->AddToneSelectorHint(*this);
  }
}

void CToneSelectorHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameData()->AddToneSelectorHint(*this);
  } else {
    mgr.GameData()->RemoveToneSelectorHint(*this);
  }
}

SToneSelection CToneSelectorHintGOC::GetToneSelection(const CStateManager& mgr, int index) const {
  const TUniqueId id = FindLinkedComponent_if(mgr.GetObjectManager(), skToneSelectorLink,
                                              EComponentInterfaceType(0x85785ec1), NGOCUtils::CIsActiveGOCPredicate());
  if (const CGameObjectComponent* selector = mgr.GetObjectManager().GetComponentById(id)) {
    return static_cast< const IToneSelectorGOC* >(selector)->GetToneSelection(mgr, index);
  }
  return SToneSelection(index, 127, kInvalidUniqueId);
}

COMPONENT_CONSTRUCT(CToneSelectorHintGOC)
COMPONENT_SIZE(CToneSelectorHintGOC)
