#pragma once

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Sends its message as soon as it is active, once, and then goes.
class CRelayAutoFireGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayAutoFireGOC);

  CRelayAutoFireGOC(SGOComponentInfo& info);
  ~CRelayAutoFireGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Relay(CStateManager& mgr);

private:
  NScriptMsg::SOriginator mOriginator;
  bool mSent;
};
CHECK_SIZEOF(CRelayAutoFireGOC, 0x80);
