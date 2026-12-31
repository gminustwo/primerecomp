#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// The options the game has.
class CGameOptionsDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameOptionsDefinitionGOC);

  CGameOptionsDefinitionGOC(SGOComponentInfo& info);
  ~CGameOptionsDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CGameOptionsDefinitionGOC, 0x40);
