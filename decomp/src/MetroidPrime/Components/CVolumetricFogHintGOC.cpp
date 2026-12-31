#include "MetroidPrime/Components/CVolumetricFogHintGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CVolumetricFogManager.hpp"

static const NScriptMsg::EScriptEvent kActive = {0x86d72639}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x4ebc937e};
static const NScriptMsg::EScriptEvent kAdded = {0xd7fe91c0};
static const NScriptMsg::EScriptEvent kRemoved = {0x37182bd7};

COMPONENT_CASTS_SOURCE(CVolumetricFogHintGOC, 0x84fb5798)

CVolumetricFogHintGOC::CVolumetricFogHintGOC(SGOComponentInfo& info) : IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CVolumetricFogHintGOC, 0x84fb5798)

void CVolumetricFogHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1c67758f:
    OnAction_Remove(mgr, msg);
    break;
  case 0x20c4c0f9:
    OnAction_QueryHintState(mgr, msg);
    break;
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
  case 0xb1766945:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0xd8d934c6:
    OnAction_OffRequest(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CVolumetricFogHintGOC, mgr.GameData()->VolumetricFogManager(), AddHintRequest, RemoveHintRequest, ReallyRemoveHint, GetCurrentHintId)

void CVolumetricFogHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetData().x30_ && IsReallyActive()) {
    (mgr.GameData()->VolumetricFogManager()).AddHintRequest(mgr, *this, GetUniqueId());
  }
}

void CVolumetricFogHintGOC::AddHint(CStateManager& mgr, TUniqueId sender) {
  mgr.GameData()->VolumetricFogManager().AddHintRequest(mgr, *this, sender);
}

void CVolumetricFogHintGOC::RemoveHint(CStateManager& mgr, TUniqueId sender) {
  mgr.GameData()->VolumetricFogManager().ReallyRemoveHint(mgr, *this, sender);
}

COMPONENT_CONSTRUCT(CVolumetricFogHintGOC)
COMPONENT_SIZE(CVolumetricFogHintGOC)
