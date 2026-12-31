#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrAttackTypePayload;

// Passes a message on when it tells of a certain kind of attack.
class CRelayAttackTypePayloadGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayAttackTypePayloadGOC);

  CRelayAttackTypePayloadGOC(SGOComponentInfo& info);
  ~CRelayAttackTypePayloadGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg, const SLdrAttackTypePayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CRelayAttackTypePayloadGOC, 0x40);
