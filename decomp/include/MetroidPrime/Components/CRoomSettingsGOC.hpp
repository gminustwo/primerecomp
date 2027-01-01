#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CColor4f;

class CRoomSettingsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRoomSettingsGOC);

  CRoomSettingsGOC(SGOComponentInfo& info);
  ~CRoomSettingsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BindSettings(CStateManager& mgr);
  void UpdateRenderState(const CStateManager& mgr);
  void SetBakedLightingModulationColor(const CColor4f& color);
};
CHECK_SIZEOF(CRoomSettingsGOC, 0x40);
