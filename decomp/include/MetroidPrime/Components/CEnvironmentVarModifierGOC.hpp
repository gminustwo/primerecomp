#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CEnvironmentVarModifierGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnvironmentVarModifierGOC);

  CEnvironmentVarModifierGOC(SGOComponentInfo& info);
  ~CEnvironmentVarModifierGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SubtractValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_SubtractValueUsingPropertyDEPRECATED(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddValueUsingPropertyDEPRECATED(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetValueUsingPropertyDEPRECATED(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  bool SetValue(CStateManager& mgr, int value);
  rstl::optional_object< int > GetValue(const CStateManager& mgr) const;

};
CHECK_SIZEOF(CEnvironmentVarModifierGOC, 0x40);
