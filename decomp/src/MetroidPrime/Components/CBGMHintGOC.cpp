#include "MetroidPrime/Components/CBGMHintGOC.hpp"

#include "MetroidPrime/CBGMManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"

static const NScriptMsg::EScriptEvent kActive = {0xe973223f}; // the names are guesses
static const NScriptMsg::EScriptEvent kInactive = {0x819df44b};
static const NScriptMsg::EScriptEvent kAdded = {0xb4237d64};
static const NScriptMsg::EScriptEvent kRemoved = {0xec17673f};

COMPONENT_CASTS_SOURCE(CBGMHintGOC, 0x5cb0de9c)

CBGMHintGOC::CBGMHintGOC(SGOComponentInfo& info) : IGameHintGOC(info) {}

COMPONENT_TYPE_SOURCE(CBGMHintGOC, 0x5cb0de9c)

void CBGMHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x338cc622:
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
  case 0x932baac2:
    OnAction_Remove(mgr, msg);
    break;
  case 0xa0bbdb1b:
    OnAction_OffRequest(mgr, msg);
    break;
  case 0xdc5e199f:
    OnAction_OnRequest(mgr, msg);
    break;
  }
}

HINT_COMPONENT_SOURCE(CBGMHintGOC, *mgr.GameData()->GetBGMManager(), AddBGMHintRequest, RemoveBGMHintRequest, ReallyRemoveBGMHint, GetCurrentBGMHintId)

void CBGMHintGOC::RemoveHint(CStateManager& mgr, TUniqueId source) {
  mgr.GameData()->GetBGMManager()->ReallyRemoveBGMHint(mgr, *this, source);
}

COMPONENT_CONSTRUCT(CBGMHintGOC)
COMPONENT_SIZE(CBGMHintGOC)
