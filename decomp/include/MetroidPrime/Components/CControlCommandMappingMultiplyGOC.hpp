#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IControlCommandMappingGOC.hpp"
#include "types.h"

class CControlCommandMappingMultiplyGOC : public IControlCommandMappingGOC {
public:
  COMPONENT_CASTS(CControlCommandMappingMultiplyGOC);

  CControlCommandMappingMultiplyGOC(SGOComponentInfo& info);
  ~CControlCommandMappingMultiplyGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  rstl::rc_ptr< IDynamicControl > ConstructDynamicControl(CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CControlCommandMappingMultiplyGOC, 0x40);
