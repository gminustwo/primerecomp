#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CControlSplineMappingsDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlSplineMappingsDefinitionGOC);

  CControlSplineMappingsDefinitionGOC(SGOComponentInfo& info);
  ~CControlSplineMappingsDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void UpdateControlSplines(CStateManager& mgr);

};
CHECK_SIZEOF(CControlSplineMappingsDefinitionGOC, 0x40);
