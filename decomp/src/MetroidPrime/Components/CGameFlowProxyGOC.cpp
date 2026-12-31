#include "MetroidPrime/Components/CGameFlowProxyGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameFlowProxy.hpp"

COMPONENT_CASTS_SOURCE(CGameFlowProxyGOC, 0x10be69f9)

CGameFlowProxyGOC::CGameFlowProxyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CGameFlowProxyGOC, 0x10be69f9)

COMPONENT_INTERFACE_SOURCE(CGameFlowProxyGOC, 0x10be69f9)

void CGameFlowProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CGameFlowProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CGameFlowProxyGOC::~CGameFlowProxyGOC() {}

void CGameFlowProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mGameFlowSlot.reset();
}

void CGameFlowProxyGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mGameFlowSlot =
      mgr.Signals().mGameFlowEvent.Connect(TFunctorR< void, CStateManager&, const NGameFlow::EGameFlowEvents >(
          this, &CGameFlowProxyGOC::GameFlowEventCallback));
}

void CGameFlowProxyGOC::GameFlowEventCallback(CStateManager& mgr, NGameFlow::EGameFlowEvents event) {
  static const NScriptMsg::EScriptEvent skEvents[] = {
      {0x5fd56d7d}, {0x4ea2c62f}, {0xc46abefc}, {0xc1edf606}, {0x43a49a67}, {0x41a1d406}, {0x89e283e7},
      {0x92410d8e}, {0x72bdc70f}, {0x35f1edaa}, {0x1dc947bf}, {0xe657575b}, {0x3a9ff4d5}, {0x9c8eabca},
      {0x828c3a27}, {0x1665ad35}, {0x9d69c9b4}, {0x7dc89267}, {0x302ec04d}, {0x9bc33fe6}, {0xb558fca9},
      {0x77b97247}, {0x504c484a}, {0x9921cdd7}, {0x6c3b2241}};
  if (!IsReallyActive()) {
    return;
  }
  if (Properties< SLdrGameFlowProxy >().x8_ && EntityGOC()->GetAreaId() != mgr.AreaManager()->GetCurrentAreaId()) {
    return;
  }
  QueueScriptMsgs(skEvents[event], mgr);
}

COMPONENT_CONSTRUCT(CGameFlowProxyGOC)
COMPONENT_SIZE(CGameFlowProxyGOC)
