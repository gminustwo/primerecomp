#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IControlCommandMappingGOC.hpp"
#include "types.h"

class CControlCommandMappingDebugMenuRealMultiplierGOC : public IControlCommandMappingGOC {
public:
  COMPONENT_CASTS(CControlCommandMappingDebugMenuRealMultiplierGOC);

  CControlCommandMappingDebugMenuRealMultiplierGOC(SGOComponentInfo& info);
  ~CControlCommandMappingDebugMenuRealMultiplierGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  rstl::rc_ptr< IDynamicControl > ConstructDynamicControl(CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CControlCommandMappingDebugMenuRealMultiplierGOC, 0x40);
