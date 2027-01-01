#include "MetroidPrime/Components/CRoomSettingsGOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRoomSettings.hpp"

COMPONENT_CASTS_SOURCE(CRoomSettingsGOC, 0x160e9af9)

CRoomSettingsGOC::CRoomSettingsGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRoomSettingsGOC::~CRoomSettingsGOC() {}

COMPONENT_TYPE_SOURCE(CRoomSettingsGOC, 0x160e9af9)

COMPONENT_INTERFACE_SOURCE(CRoomSettingsGOC, 0x160e9af9)

void CRoomSettingsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CRoomSettingsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRoomSettingsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRoomSettingsGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  BindSettings(mgr);
}

void CRoomSettingsGOC::BindSettings(CStateManager& mgr) {
  mgr.GameLogic()->GameRenderer()->SetFxaaQuality(
      NFXAA::EQuality(Properties< SLdrRoomSettings >().mRoomRenderSettings.x0_));
}

void CRoomSettingsGOC::UpdateRenderState(const CStateManager& mgr) {}

void CRoomSettingsGOC::SetBakedLightingModulationColor(const CColor4f& color) {
  EntityGOC()->GetArea()->BakedLightingManager().SetPrimaryBakedLightingModulationColor(color);
}

COMPONENT_CONSTRUCT(CRoomSettingsGOC)
COMPONENT_SIZE(CRoomSettingsGOC)
