// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CLightGroupProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLightGroupProxyGOC);

  CLightGroupProxyGOC(SGOComponentInfo& info);
  ~CLightGroupProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CLightGroupProxyGOC, 0x40);
