#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CDebugMenuItemsDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDebugMenuItemsDefinitionGOC);

  CDebugMenuItemsDefinitionGOC(SGOComponentInfo& info);
  ~CDebugMenuItemsDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void InitializeDebugMenuItems();
  void AddDebugMenuItems();
  void RemoveDebugMenuItems();

private:
  bool mAdded;
};
CHECK_SIZEOF(CDebugMenuItemsDefinitionGOC, 0x80);
