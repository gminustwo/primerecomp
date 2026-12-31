#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IControlCommandMappingGOC.hpp"
#include "types.h"

class CControlCommandMappingScriptedRealGOC : public IControlCommandMappingGOC {
public:
  COMPONENT_CASTS(CControlCommandMappingScriptedRealGOC);

  CControlCommandMappingScriptedRealGOC(SGOComponentInfo& info);
  ~CControlCommandMappingScriptedRealGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  rstl::rc_ptr< IDynamicControl > ConstructDynamicControl(CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CControlCommandMappingScriptedRealGOC, 0x40);
