#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CNavigationPathPointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationPathPointGOC);

  CNavigationPathPointGOC(SGOComponentInfo& info);
  ~CNavigationPathPointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CNavigationPathPointGOC, 0x40);
