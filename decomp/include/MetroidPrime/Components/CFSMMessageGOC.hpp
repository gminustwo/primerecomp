#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFSMProperties;
class CFiniteStateMachineInstance;
struct SLdrDataEnumValueActionPayload;

// Tells a state machine which of the messages with a data enum have come, and sends some for it.
class CFSMMessageGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFSMMessageGOC);

  CFSMMessageGOC(SGOComponentInfo& info);
  ~CFSMMessageGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_PushActionDE(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  void SetupStateMachine(CFiniteStateMachineInstance& machine);
  void OnFSMControllerPostThink(CStateManager& mgr, float dt);
  bool OnActionDE(CStateManager& mgr, const CFSMProperties& properties) const;
  void DoEventDE(CStateManager& mgr, const CFSMProperties& properties, float dt);

  rstl::vector< CDataEnumValue > mActions; // since the machine's last update; the name is a guess
};
CHECK_SIZEOF(CFSMMessageGOC, 0x80);
