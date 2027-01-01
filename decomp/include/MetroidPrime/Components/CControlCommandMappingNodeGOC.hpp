#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IControlCommandMappingGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNode.hpp"
#include "types.h"

class CControlCommandMappingNodeGOC : public IControlCommandMappingGOC {
public:
  COMPONENT_CASTS(CControlCommandMappingNodeGOC);

  CControlCommandMappingNodeGOC(SGOComponentInfo& info);
  ~CControlCommandMappingNodeGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  rstl::rc_ptr< IDynamicControl > ConstructDynamicControl(CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  rstl::rc_ptr< IDynamicControl > ConstructControlCommandMapping(CStateManager& mgr);
  bool SetParentControlCommandMappingsDefinitionId(const TUniqueId& id); // false: it has one already
  inline const CDataEnumValue& GetCommand() const { return Properties< SLdrControlCommandMappingNode >().x8_; }
  inline bool IsConstructed() const { return mConstructed; }

private:
  rstl::rc_ptr< IDynamicControl > mControl;
  TUniqueId mDefinitionId; // until the control is made
  bool mConstructed;
};
CHECK_SIZEOF(CControlCommandMappingNodeGOC, 0x80);
