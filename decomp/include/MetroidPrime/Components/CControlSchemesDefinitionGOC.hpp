#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrGameControlsContainer;

class CControlSchemesDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlSchemesDefinitionGOC);

  CControlSchemesDefinitionGOC(SGOComponentInfo& info);
  ~CControlSchemesDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyThatChildMappingDefinitionsWasConstructed(CStateManager& mgr);
  void ConnectWithControlCommandMappingDefinitions(CStateManager& mgr);
  void InitializeControlSchemes(CStateManager& mgr);
  void DestroyControlSchemes(CStateManager& mgr);

private:
  const SLdrGameControlsContainer* mControls; // while they are in use
  int mWaitingMappingCount;
};
CHECK_SIZEOF(CControlSchemesDefinitionGOC, 0x80);
