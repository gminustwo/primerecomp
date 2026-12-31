#include "MetroidPrime/Components/CHUDBillboardFreezeEffectTestMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHUDBillboardFreezeEffectTestMP1.hpp"

COMPONENT_CASTS_SOURCE(CHUDBillboardFreezeEffectTestMP1GOC, 0x63b6ecdc)

CHUDBillboardFreezeEffectTestMP1GOC::CHUDBillboardFreezeEffectTestMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CHUDBillboardFreezeEffectTestMP1GOC::~CHUDBillboardFreezeEffectTestMP1GOC() {}

COMPONENT_TYPE_SOURCE(CHUDBillboardFreezeEffectTestMP1GOC, 0x63b6ecdc)

COMPONENT_INTERFACE_SOURCE(CHUDBillboardFreezeEffectTestMP1GOC, 0x63b6ecdc)

void CHUDBillboardFreezeEffectTestMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CHUDBillboardFreezeEffectTestMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x83595da1:
    OnAction_Start(mgr, msg);
    break;
  case 0xd07b9c54:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CHUDBillboardFreezeEffectTestMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CHUDBillboardFreezeEffectTestMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CHUDBillboardFreezeEffectTestMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  CPlayerMP1* const player = static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetPlayer();
  const SLdrHUDBillboardFreezeEffectTestMP1& data = Properties< SLdrHUDBillboardFreezeEffectTestMP1 >();
  player->SetFrozenState(mgr, SPlayerFrozenStateDataShip1(data.x18_, data.x38_, data.x28_, data.x8_),
                         EntityGOC()->GetAreaAssetId());
}

void CHUDBillboardFreezeEffectTestMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetPlayer()->BreakFrozenState(mgr);
}

COMPONENT_CONSTRUCT(CHUDBillboardFreezeEffectTestMP1GOC)
COMPONENT_SIZE(CHUDBillboardFreezeEffectTestMP1GOC)
