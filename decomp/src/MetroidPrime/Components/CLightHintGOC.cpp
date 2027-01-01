#include "MetroidPrime/Components/CLightHintGOC.hpp"

#include "MetroidPrime/CLightHintManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightHint.hpp"

static const ELdrLightHintType kLHT_ExclusivePrimaryLightDirection = ELdrLightHintType(0); // the name is a guess

COMPONENT_CASTS_SOURCE(CLightHintGOC, 0x56cf02a6)

CLightHintGOC::CLightHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CLightHintGOC::~CLightHintGOC() {}

COMPONENT_TYPE_SOURCE(CLightHintGOC, 0x56cf02a6)

COMPONENT_INTERFACE_SOURCE(CLightHintGOC, 0x56cf02a6)

void CLightHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CLightHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  Unregister(mgr);
}

void CLightHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    Register(mgr);
  }
}

void CLightHintGOC::Register(CStateManager& mgr) {
  if (Properties< SLdrLightHint >().mLightHintType == kLHT_ExclusivePrimaryLightDirection) {
    if (CLightHintManager* manager = mgr.GameData()->GetLightHintManager()) {
      manager->RegisterExclusivePrimaryLightDirectionOwner(mgr, *this);
    }
  }
}

void CLightHintGOC::Unregister(CStateManager& mgr) {
  if (Properties< SLdrLightHint >().mLightHintType == kLHT_ExclusivePrimaryLightDirection) {
    if (CLightHintManager* manager = mgr.GameData()->GetLightHintManager()) {
      manager->UnregisterExclusivePrimaryLightDirectionOwner(*this);
    }
  }
}

void CLightHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Register(mgr);
  } else {
    Unregister(mgr);
  }
}

COMPONENT_CONSTRUCT(CLightHintGOC)
COMPONENT_SIZE(CLightHintGOC)
