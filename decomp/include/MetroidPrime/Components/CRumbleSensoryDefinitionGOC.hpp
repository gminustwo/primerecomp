#pragma once

#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// Changes how strong rumble feels while it is active.
class CRumbleSensoryDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRumbleSensoryDefinitionGOC);

  CRumbleSensoryDefinitionGOC(SGOComponentInfo& info);
  ~CRumbleSensoryDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ConstructRumbleSensoryDefinition(CStateManager& mgr);
  void DestroyRumbleSensoryDefinition(CStateManager& mgr);

private:
  rstl::rc_ptr< CRumbleManager::SSensoryDefinition > mDefinition;
};
CHECK_SIZEOF(CRumbleSensoryDefinitionGOC, 0x80);
