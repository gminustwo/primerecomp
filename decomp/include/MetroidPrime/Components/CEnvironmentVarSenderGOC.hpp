#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CEnvironmentVarSenderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnvironmentVarSenderGOC);

  CEnvironmentVarSenderGOC(SGOComponentInfo& info);
  ~CEnvironmentVarSenderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CEnvironmentVarSenderGOC, 0x40);
