#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayProbabilityGameMode.hpp"
#include "types.h"

// Passes a message on as one of several events, by chance.
class CRelayProbabilityGameModeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayProbabilityGameModeGOC);

  CRelayProbabilityGameModeGOC(SGOComponentInfo& info);
  ~CRelayProbabilityGameModeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  NScriptMsg::EScriptEvent GetOutgoingScriptEvent(CStateManager& mgr);

private:
  // From here on each of them includes the ones before it.
  void NormalizeProbabilities(SLdrRelayProbabilityGameModeData& data);

  SLdrRelayProbabilityGameMode mProbabilities;
};
CHECK_SIZEOF(CRelayProbabilityGameModeGOC, 0x80);
