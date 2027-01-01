#pragma once

#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CControlCommandMappingsDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlCommandMappingsDefinitionGOC);

  CControlCommandMappingsDefinitionGOC(SGOComponentInfo& info);
  ~CControlCommandMappingsDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void ConstructControlCommandMappings(CStateManager& mgr);
  void DestroyControlCommandMappings();
  void InsertControlCommandMappings(CStateManager& mgr);
  void NotifyThatChildNodeWasConstructed(CStateManager& mgr);
  // True when the caller is told once all nodes have their controls.
  bool ShouldWaitForNotify(const TUniqueId& id);

private:
  rstl::rc_ptr< CPlayerControls::TCommandMappings > mMappings;
  TUniqueId mSchemesDefinitionId; // who waits for this
  int mWaitingNodeCount;
  bool mNodesReady;
  bool mConstructed;
  bool mInserted;
};
CHECK_SIZEOF(CControlCommandMappingsDefinitionGOC, 0x80);
